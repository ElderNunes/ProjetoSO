# Simulador de Sistemas Operacionais

Simulador integrado de **Escalonamento de Processos** e **Gerência de Memória Virtual**, desenvolvido em C++ com interface gráfica em Qt6.

Projeto da disciplina de Sistemas Operacionais — UTFPR Campus Apucarana.

---

## 📋 Funcionalidades

### Escalonamento de Processos
- **Round-Robin** (com quantum configurável)
- **SJF Preemptivo** (Shortest Job First)
- **Prioridade Preemptiva**

### Gerência de Memória
- Simulação de paginação com memória física e virtual configuráveis
- **FIFO** (First In First Out)
- **LRU** (Least Recently Used)
- **Ótimo** (algoritmo de Belady — benchmark teórico)

### Interface Gráfica
- Seleção de arquivo CSV com os processos
- Configuração de quantum, memória física/virtual e tamanho de página
- Visualização do diagrama de Gantt colorido por processo
- Relatório com tempo médio de espera, tempo médio de resposta e total de page faults

---

## 🗂 Estrutura do Projeto

```
ProjetoSO/
├── src/
│   ├── main.cpp          # Ponto de entrada (inicia a GUI)
│   ├── process.h/.cpp    # PCB (Process Control Block) e parser do CSV
│   ├── scheduler.h/.cpp  # Algoritmos de escalonamento
│   ├── memory.h/.cpp     # Paginação e políticas de substituição
│   ├── engine.h/.cpp     # Loop principal da simulação
│   └── reporter.h/.cpp   # Geração do relatório (modo terminal)
├── gui/
│   ├── mainWindow.h      # Interface gráfica Qt
│   └── mainWindow.cpp
├── assets/
│   └── ex.csv            # Exemplo de arquivo de entrada
├── Makefile
└── README.md
```

---

## 📦 Pré-requisitos

- **Compilador C++** com suporte a C++17 (g++ recomendado)
- **Qt6** (módulo Widgets)
- **make**

### Instalando as dependências (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install build-essential qt6-base-dev pkgconf -y
```

Verifique se tudo foi instalado corretamente:

```bash
g++ --version
pkg-config --modversion Qt6Widgets
```

---

## ⚙️ Compilando o Projeto

Na raiz do projeto, execute:

```bash
make run
```

Esse comando faz três coisas automaticamente:
1. Gera o código MOC do Qt (necessário para sinais/slots da `MainWindow`)
2. Compila todos os arquivos `.cpp`
3. Executa o simulador

Se quiser apenas compilar sem executar:

```bash
make
./simulator
```

Para limpar os arquivos gerados pela compilação:

```bash
make clean
```

> **Importante:** se estiver usando o VS Code, execute o programa em um **terminal externo do sistema** (não no terminal integrado), pois o ambiente Snap do VS Code pode causar conflito com as bibliotecas do Qt.

---

## ▶️ Como Usar

1. Abra o programa com `./simulator`
2. Clique em **Abrir CSV** e selecione o arquivo de processos (ex: `assets/ex.csv`)
3. Escolha o algoritmo de **Escalonamento** e, se for Round-Robin, defina o quantum
4. Configure a **Memória**: tamanho físico, virtual, tamanho da página e política de substituição
5. Clique em **Executar Simulação**
6. Veja o diagrama de **Gantt** e as **métricas de performance** geradas

---

## 📄 Formato do Arquivo CSV de Entrada

```csv
arrival,burst,priority,memory_mb
0,8,2,20
1,4,1,12
2,9,3,32
3,5,2,8
4,3,1,16
```

| Campo | Descrição |
|---|---|
| `arrival` | Tempo de chegada do processo |
| `burst` | Tempo total de CPU necessário (CPU Burst) |
| `priority` | Prioridade do processo (menor número = maior prioridade) |
| `memory_mb` | Memória necessária em megabytes |

---

## 📊 Métricas Geradas

- **Linha do Tempo (Gantt)** — visualização de qual processo executou em cada instante
- **Tempo Médio de Espera** — tempo médio que os processos passaram na fila
- **Tempo Médio de Resposta** — tempo médio entre a chegada e a primeira execução
- **Total de Page Faults** — quantidade de vezes que uma página precisou ser carregada na memória física

---

## 🧠 Conceitos Implementados

| Conceito | Onde está no código |
|---|---|
| PCB (Process Control Block) | `struct Process` em `process.h` |
| Preempção por quantum | `Scheduler::tick()` em `scheduler.cpp` |
| Preempção por menor burst (SJF) | `Scheduler::selectNext()` em `scheduler.cpp` |
| Preempção por prioridade | `Scheduler::selectNext()` em `scheduler.cpp` |
| Tabela de páginas | `page_table_` em `memory.h` |
| Page fault | `MemoryManager::accessPages()` em `memory.cpp` |
| Substituição FIFO | `MemoryManager::evictFIFO()` em `memory.cpp` |
| Substituição LRU | `MemoryManager::evictLRU()` em `memory.cpp` |
| Substituição Ótima (Belady) | `MemoryManager::evictOptimal()` em `memory.cpp` |

---

## 🛠 Tecnologias

- **C++17**
- **Qt6** (Widgets) — interface gráfica
- **STL** (vector, deque, unordered_map) — estruturas de dados

---

## 👥 Equipe

- Elder Nunes

---

## 📚 Disciplina

Sistemas Operacionais — UTFPR Campus Apucarana — 2026