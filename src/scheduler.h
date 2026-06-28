#pragma once
#include "process.h"
#include <vector>
#include <string>

// INTERFACE DO ESCALONADOR

enum class SchedulingPolicy { ROUND_ROBIN, SJF_PREEMPTIVE, PRIORITY_PREEMPTIVE };

// Evento gerado pelo scheduler para montar o Gantt
struct GanttEntry {
    int pid;
    int start;
    int end;
};

class Scheduler {
public:
    Scheduler(SchedulingPolicy policy, int quantum = 2);

    // Chama a cada tick do clock com a lista global de processos e o tempo atual.
    // Retorna o PID do processo em execução neste tick (-1 = CPU ociosa).
    int tick(std::vector<Process>& procs, int current_time);

    const std::vector<GanttEntry>& getGantt() const { return gantt_; }
    std::string policyName() const;

private:
    SchedulingPolicy policy_;
    int quantum_;
    int quantum_counter_ = 0;
    int running_pid_     = -1;

    std::vector<GanttEntry> gantt_;
    int gantt_start_ = 0;

    // Seleciona o próximo processo de acordo com a política
    int selectNext(std::vector<Process>& procs, int current_time);

    void recordGantt(int pid, int end_time);
};