#pragma once
#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include <QSpinBox>
#include <QLineEdit>
#include <QTextEdit>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QScrollArea>
#include <QFrame>
#include <QProgressBar>
#include <QString>

#include "../src/engine.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() = default;

private slots:
    void onSelectCSV();
    void onRunSimulation();
    void onPolicyChanged(int index);

private:
    void setupUI();
    void setupStyles();
    QGroupBox* createInputGroup();
    QGroupBox* createMemoryGroup();
    QGroupBox* createSchedulerGroup();
    QWidget*   createResultsPanel();

    void displayResults(const std::vector<Process>& procs,
                        const std::vector<GanttEntry>& gantt,
                        const std::string& sched_name,
                        int page_faults,
                        const std::string& page_name);

    void drawGantt(const std::vector<GanttEntry>& gantt);
    void showMetrics(const std::vector<Process>& procs, int page_faults);

    // Widgets de entrada
    QLineEdit*  csvPathEdit_;
    QPushButton* csvBtn_;
    QComboBox*  schedCombo_;
    QSpinBox*   quantumSpin_;
    QLabel*     quantumLabel_;
    QComboBox*  pageCombo_;
    QSpinBox*   physMemSpin_;
    QSpinBox*   virtMemSpin_;
    QSpinBox*   pageSizeSpin_;
    QPushButton* runBtn_;

    // Widgets de saída
    QWidget*    ganttContainer_;
    QTextEdit*  metricsText_;
    QLabel*     statusLabel_;
};