#pragma once
#include <string>
#include <vector>

enum class ProcessState { READY, RUNNING, WAITING, DONE };

struct Process {
    int pid; 
    int arrival_time; // Tempo de chegada
    int burst_time; // Tempo de CPU
    int priority;
    int memory_mb;

    // Campos de controle (preenchidos pelo engine)
    int remaining_time; // Tempo que falta da CPU
    int start_time    = -1;
    int finish_time   = -1;
    int wait_time     = 0;
    int response_time = -1; 

    // Memória virtual
    int pages_needed  = 0; // Quantas páginas de memória ele ocupa

    ProcessState state = ProcessState::READY;
};

// Lê o CSV e retorna a lista de processos.
// Formato esperado: arrival,burst,priority,memory_mb
std::vector<Process> parseCSV(const std::string& path);