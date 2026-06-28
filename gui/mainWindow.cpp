#include "mainWindow.h"
#include <QApplication>
#include <QScrollArea>
#include <QSplitter>
#include <QPainter>
#include <QFont>
#include <cmath>
#include <sstream>
#include <iomanip>

// ─── Cores para processos no Gantt ───────────────────────────────────────────
static const QColor PROC_COLORS[] = {
    QColor("#4FC3F7"), QColor("#81C784"), QColor("#FFB74D"),
    QColor("#F06292"), QColor("#CE93D8"), QColor("#80DEEA"),
    QColor("#FFCC02"), QColor("#FF8A65")
};
static const int NUM_COLORS = 8;

// ─── Widget customizado para o Gantt ─────────────────────────────────────────
class GanttWidget : public QWidget {
public:
    explicit GanttWidget(QWidget* parent = nullptr) : QWidget(parent) {}

    void setData(const std::vector<GanttEntry>& gantt) {
        gantt_ = gantt;
        if (!gantt_.empty())
            total_time_ = gantt_.back().end;
        update();
        setMinimumWidth(std::max(600, total_time_ * 28));
    }

protected:
    void paintEvent(QPaintEvent*) override {
        if (gantt_.empty()) return;
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        const int ROW_H   = 44;
        const int LABEL_W = 50;
        const int TOP     = 20;
        const int TICK_W  = std::max(24, (width() - LABEL_W) / std::max(1, total_time_));

        // Eixo de tempo
        p.setPen(QColor("#555"));
        p.setFont(QFont("Monospace", 8));
        for (int t = 0; t <= total_time_; t++) {
            int x = LABEL_W + t * TICK_W;
            p.drawLine(x, TOP + ROW_H + 2, x, TOP + ROW_H + 8);
            p.drawText(x - 6, TOP + ROW_H + 20, QString::number(t));
        }

        // Blocos do Gantt
        for (auto& e : gantt_) {
            int x = LABEL_W + e.start * TICK_W;
            int w = (e.end - e.start) * TICK_W;
            QColor col = (e.pid == -1)
                ? QColor("#555")
                : PROC_COLORS[(e.pid - 1) % NUM_COLORS];

            // Fundo do bloco
            p.setBrush(col);
            p.setPen(Qt::NoPen);
            p.drawRoundedRect(x + 1, TOP + 2, w - 2, ROW_H - 4, 6, 6);

            // Texto dentro do bloco
            p.setPen(Qt::black);
            p.setFont(QFont("Monospace", 9, QFont::Bold));
            QString label = (e.pid == -1) ? "IDLE" : QString("P%1").arg(e.pid);
            p.drawText(x + 1, TOP + 2, w - 2, ROW_H - 4,
                       Qt::AlignCenter, label);
        }

        setMinimumHeight(TOP + ROW_H + 35);
    }

private:
    std::vector<GanttEntry> gantt_;
    int total_time_ = 0;
};

// ─── MainWindow ──────────────────────────────────────────────────────────────
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Simulador de SO — Gerência de Processos e Memória");
    setMinimumSize(900, 680);
    setupUI();
    setupStyles();
}

void MainWindow::setupStyles() {
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #1a1a2e;
            color: #e0e0e0;
            font-family: 'Ubuntu', 'Segoe UI', sans-serif;
            font-size: 13px;
        }
        QGroupBox {
            border: 1px solid #2d2d5e;
            border-radius: 8px;
            margin-top: 12px;
            padding: 10px;
            font-weight: bold;
            color: #90CAF9;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            top: -1px;
            padding: 0 6px;
        }
        QLabel { color: #ccc; }
        QLineEdit, QSpinBox, QComboBox {
            background-color: #16213e;
            border: 1px solid #2d2d5e;
            border-radius: 5px;
            padding: 5px 8px;
            color: #e0e0e0;
        }
        QLineEdit:focus, QSpinBox:focus, QComboBox:focus {
            border: 1px solid #4FC3F7;
        }
        QComboBox::drop-down { border: none; }
        QComboBox::down-arrow { image: none; width: 0; }
        QPushButton {
            background-color: #1565C0;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 8px 18px;
            font-weight: bold;
        }
        QPushButton:hover  { background-color: #1976D2; }
        QPushButton:pressed { background-color: #0D47A1; }
        QPushButton#runBtn {
            background-color: #2E7D32;
            font-size: 14px;
            padding: 10px 30px;
        }
        QPushButton#runBtn:hover  { background-color: #388E3C; }
        QTextEdit {
            background-color: #0d0d1a;
            border: 1px solid #2d2d5e;
            border-radius: 6px;
            color: #a5d6a7;
            font-family: 'Monospace', 'Courier New';
            font-size: 12px;
            padding: 8px;
        }
        QScrollArea { border: none; }
        QLabel#statusLabel {
            color: #4FC3F7;
            font-weight: bold;
            font-size: 12px;
        }
    )");
}

void MainWindow::setupUI() {
    auto* central = new QWidget(this);
    setCentralWidget(central);

    auto* mainLayout = new QVBoxLayout(central);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(14, 14, 14, 14);

    // ── Título ────────────────────────────────────────────────────────────────
    auto* title = new QLabel("⚙  Simulador de Sistemas Operacionais");
    title->setStyleSheet("font-size: 18px; font-weight: bold; color: #4FC3F7; padding: 4px 0;");
    mainLayout->addWidget(title);

    // ── Painel de configurações (topo) ─────────────────────────────────────
    auto* configRow = new QHBoxLayout();
    configRow->addWidget(createInputGroup());
    configRow->addWidget(createSchedulerGroup());
    configRow->addWidget(createMemoryGroup());
    mainLayout->addLayout(configRow);

    // ── Botão Executar ────────────────────────────────────────────────────
    auto* btnRow = new QHBoxLayout();
    runBtn_ = new QPushButton("▶  Executar Simulação");
    runBtn_->setObjectName("runBtn");
    runBtn_->setFixedHeight(42);
    btnRow->addStretch();
    btnRow->addWidget(runBtn_);
    btnRow->addStretch();
    mainLayout->addLayout(btnRow);

    connect(runBtn_, &QPushButton::clicked, this, &MainWindow::onRunSimulation);

    // ── Status ────────────────────────────────────────────────────────────
    statusLabel_ = new QLabel("Aguardando execução...");
    statusLabel_->setObjectName("statusLabel");
    statusLabel_->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel_);

    // ── Painel de resultados ───────────────────────────────────────────────
    mainLayout->addWidget(createResultsPanel(), 1);
}

QGroupBox* MainWindow::createInputGroup() {
    auto* group = new QGroupBox("📂  Entrada");
    auto* layout = new QVBoxLayout(group);

    csvPathEdit_ = new QLineEdit();
    csvPathEdit_->setPlaceholderText("Selecione o arquivo CSV...");
    csvPathEdit_->setReadOnly(true);

    csvBtn_ = new QPushButton("Abrir CSV");
    connect(csvBtn_, &QPushButton::clicked, this, &MainWindow::onSelectCSV);

    layout->addWidget(new QLabel("Arquivo de processos:"));
    layout->addWidget(csvPathEdit_);
    layout->addWidget(csvBtn_);
    layout->addStretch();
    return group;
}

QGroupBox* MainWindow::createSchedulerGroup() {
    auto* group = new QGroupBox("🔄  Escalonamento");
    auto* layout = new QGridLayout(group);

    schedCombo_ = new QComboBox();
    schedCombo_->addItem("Round-Robin",          0);
    schedCombo_->addItem("SJF Preemptivo",       1);
    schedCombo_->addItem("Prioridade Preemptiva",2);
    connect(schedCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onPolicyChanged);

    quantumLabel_ = new QLabel("Quantum:");
    quantumSpin_  = new QSpinBox();
    quantumSpin_->setRange(1, 20);
    quantumSpin_->setValue(2);
    quantumSpin_->setSuffix(" ticks");

    layout->addWidget(new QLabel("Política:"), 0, 0);
    layout->addWidget(schedCombo_,             0, 1);
    layout->addWidget(quantumLabel_,           1, 0);
    layout->addWidget(quantumSpin_,            1, 1);
    layout->setRowStretch(2, 1);
    return group;
}

QGroupBox* MainWindow::createMemoryGroup() {
    auto* group = new QGroupBox("💾  Memória");
    auto* layout = new QGridLayout(group);

    physMemSpin_ = new QSpinBox();
    physMemSpin_->setRange(16, 2048);
    physMemSpin_->setValue(64);
    physMemSpin_->setSuffix(" MB");

    virtMemSpin_ = new QSpinBox();
    virtMemSpin_->setRange(64, 8192);
    virtMemSpin_->setValue(256);
    virtMemSpin_->setSuffix(" MB");

    pageSizeSpin_ = new QSpinBox();
    pageSizeSpin_->setRange(1, 64);
    pageSizeSpin_->setValue(4);
    pageSizeSpin_->setSuffix(" MB");

    pageCombo_ = new QComboBox();
    pageCombo_->addItem("FIFO",   0);
    pageCombo_->addItem("LRU",    1);
    pageCombo_->addItem("Ótimo",  2);

    layout->addWidget(new QLabel("Memória Física:"),  0, 0);
    layout->addWidget(physMemSpin_,                   0, 1);
    layout->addWidget(new QLabel("Memória Virtual:"), 1, 0);
    layout->addWidget(virtMemSpin_,                   1, 1);
    layout->addWidget(new QLabel("Tamanho da Página:"),2,0);
    layout->addWidget(pageSizeSpin_,                  2, 1);
    layout->addWidget(new QLabel("Substituição:"),    3, 0);
    layout->addWidget(pageCombo_,                     3, 1);
    return group;
}

QWidget* MainWindow::createResultsPanel() {
    auto* splitter = new QSplitter(Qt::Vertical);
    splitter->setStyleSheet("QSplitter::handle { background: #2d2d5e; height: 2px; }");

    // ── Gantt ──────────────────────────────────────────────────────────────
    auto* ganttBox = new QGroupBox("📊  Linha do Tempo (Gantt)");
    auto* ganttLayout = new QVBoxLayout(ganttBox);

    auto* scroll = new QScrollArea();
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setWidgetResizable(true);

    ganttContainer_ = new QWidget();
    ganttContainer_->setMinimumHeight(90);
    auto* ganttInner = new QVBoxLayout(ganttContainer_);
    ganttInner->setContentsMargins(4, 4, 4, 4);

    scroll->setWidget(ganttContainer_);
    ganttLayout->addWidget(scroll);
    splitter->addWidget(ganttBox);

    // ── Métricas ───────────────────────────────────────────────────────────
    auto* metricsBox = new QGroupBox("📋  Métricas de Performance");
    auto* metricsLayout = new QVBoxLayout(metricsBox);
    metricsText_ = new QTextEdit();
    metricsText_->setReadOnly(true);
    metricsText_->setPlaceholderText("Os resultados aparecerão aqui após a simulação...");
    metricsLayout->addWidget(metricsText_);
    splitter->addWidget(metricsBox);

    splitter->setSizes({180, 280});
    return splitter;
}

// ─── Slots ────────────────────────────────────────────────────────────────────
void MainWindow::onSelectCSV() {
    QString path = QFileDialog::getOpenFileName(
        this, "Selecionar CSV de Processos", "",
        "CSV Files (*.csv);;All Files (*)");
    if (!path.isEmpty())
        csvPathEdit_->setText(path);
}

void MainWindow::onPolicyChanged(int index) {
    bool is_rr = (index == 0);
    quantumLabel_->setVisible(is_rr);
    quantumSpin_->setVisible(is_rr);
}

void MainWindow::onRunSimulation() {
    if (csvPathEdit_->text().isEmpty()) {
        QMessageBox::warning(this, "Atenção", "Selecione um arquivo CSV antes de executar.");
        return;
    }

    // Valida memória
    if (physMemSpin_->value() >= virtMemSpin_->value()) {
        QMessageBox::warning(this, "Atenção",
            "A memória virtual deve ser maior que a memória física.");
        return;
    }

    // Monta configuração
    SimConfig cfg;
    cfg.csv_path    = csvPathEdit_->text().toStdString();
    cfg.quantum     = quantumSpin_->value();
    cfg.physical_mb = physMemSpin_->value();
    cfg.virtual_mb  = virtMemSpin_->value();
    cfg.page_size_mb= pageSizeSpin_->value();

    switch (schedCombo_->currentIndex()) {
        case 0: cfg.sched_policy = SchedulingPolicy::ROUND_ROBIN;         break;
        case 1: cfg.sched_policy = SchedulingPolicy::SJF_PREEMPTIVE;      break;
        case 2: cfg.sched_policy = SchedulingPolicy::PRIORITY_PREEMPTIVE; break;
    }
    switch (pageCombo_->currentIndex()) {
        case 0: cfg.page_policy = PagePolicy::FIFO;    break;
        case 1: cfg.page_policy = PagePolicy::LRU;     break;
        case 2: cfg.page_policy = PagePolicy::OPTIMAL; break;
    }

    // Executa simulação
    runBtn_->setEnabled(false);
    statusLabel_->setText("⏳ Simulando...");
    QApplication::processEvents();

    try {
        // Captura resultados para exibir
        Scheduler scheduler(cfg.sched_policy, cfg.quantum);
        MemoryManager memory(cfg.physical_mb, cfg.virtual_mb,
                             cfg.page_size_mb, cfg.page_policy);

        std::vector<Process> procs = parseCSV(cfg.csv_path);
        for (auto& p : procs)
            p.pages_needed = (int)std::ceil((double)p.memory_mb / cfg.page_size_mb);

        int clock = 0;
        auto all_done = [&]() {
            for (auto& p : procs)
                if (p.state != ProcessState::DONE) return false;
            return true;
        };

        while (!all_done() && clock < 10000) {
            int running_pid = scheduler.tick(procs, clock);
            if (running_pid != -1) {
                for (auto& p : procs) {
                    if (p.pid == running_pid) {
                        memory.accessPages(p.pid, p.pages_needed);
                        break;
                    }
                }
            }
            for (auto& p : procs)
                if (p.state == ProcessState::DONE && p.finish_time == clock + 1)
                    memory.releaseProcess(p.pid);
            clock++;
        }

        displayResults(procs, scheduler.getGantt(),
                       scheduler.policyName(),
                       memory.totalPageFaults(),
                       memory.policyName());

        statusLabel_->setText(QString("✅ Simulação concluída em %1 ticks.").arg(clock));

    } catch (std::exception& e) {
        QMessageBox::critical(this, "Erro", QString::fromStdString(e.what()));
        statusLabel_->setText("❌ Erro na simulação.");
    }

    runBtn_->setEnabled(true);
}

// ─── Exibição dos resultados ──────────────────────────────────────────────────
void MainWindow::displayResults(const std::vector<Process>& procs,
                                 const std::vector<GanttEntry>& gantt,
                                 const std::string& sched_name,
                                 int page_faults,
                                 const std::string& page_name) {
    drawGantt(gantt);
    showMetrics(procs, page_faults);
    (void)sched_name; (void)page_name;
}

void MainWindow::drawGantt(const std::vector<GanttEntry>& gantt) {
    // Remove widgets antigos
    QLayout* old = ganttContainer_->layout();
    if (old) {
        QLayoutItem* item;
        while ((item = old->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
    }

    auto* gw = new GanttWidget(ganttContainer_);
    gw->setData(gantt);
    ganttContainer_->layout()->addWidget(gw);
    ganttContainer_->setMinimumHeight(100);
}

void MainWindow::showMetrics(const std::vector<Process>& procs, int page_faults) {
    std::ostringstream ss;

    ss << "╔══════════════════════════════════════════════════════════════╗\n";
    ss << "║                    MÉTRICAS DE PERFORMANCE                  ║\n";
    ss << "╠══════╦══════════╦═════════╦══════════╦══════════╦═══════════╣\n";
    ss << "║ PID  ║ Chegada  ║  Burst  ║   Fim    ║  Espera  ║ Resposta  ║\n";
    ss << "╠══════╬══════════╬═════════╬══════════╬══════════╬═══════════╣\n";

    double sum_wait = 0, sum_resp = 0;
    for (auto& p : procs) {
        ss << "║ " << std::setw(4) << std::left << p.pid
           << " ║ " << std::setw(8)  << p.arrival_time
           << " ║ " << std::setw(7)  << p.burst_time
           << " ║ " << std::setw(8)  << p.finish_time
           << " ║ " << std::setw(8)  << p.wait_time
           << " ║ " << std::setw(9)  << p.response_time
           << " ║\n";
        sum_wait += p.wait_time;
        sum_resp += p.response_time;
    }

    int n = (int)procs.size();
    ss << "╠══════╩══════════╩═════════╩══════════╩══════════╩═══════════╣\n";
    ss << "║  Tempo Médio de Espera   : " << std::fixed << std::setprecision(2)
       << std::setw(8) << (sum_wait / n) << " ticks" << std::setw(22) << "║\n";
    ss << "║  Tempo Médio de Resposta : " << std::fixed << std::setprecision(2)
       << std::setw(8) << (sum_resp / n) << " ticks" << std::setw(22) << "║\n";
    ss << "║  Total de Page Faults    : " << std::setw(8) << page_faults
       << std::setw(28) << "║\n";
    ss << "╚══════════════════════════════════════════════════════════════╝\n";

    metricsText_->setText(QString::fromStdString(ss.str()));
}