#include "scheduler.h"
#include <algorithm>
#include <limits>

// Implementação dos 3 algoritmos

Scheduler::Scheduler(SchedulingPolicy policy, int quantum)
    : policy_(policy), quantum_(quantum) {}

std::string Scheduler::policyName() const {
    switch (policy_) {
        case SchedulingPolicy::ROUND_ROBIN:          return "Round-Robin (q=" + std::to_string(quantum_) + ")";
        case SchedulingPolicy::SJF_PREEMPTIVE:       return "SJF Preemptivo";
        case SchedulingPolicy::PRIORITY_PREEMPTIVE:  return "Prioridade Preemptiva";
    }
    return "Desconhecido";
}

void Scheduler::recordGantt(int pid, int end_time) {
    if (!gantt_.empty() && gantt_.back().pid == pid) {
        gantt_.back().end = end_time;
    } else {
        gantt_.push_back({pid, gantt_start_, end_time});
    }
}

int Scheduler::selectNext(std::vector<Process>& procs, int current_time) {
    // Filtra processos prontos (chegaram e ainda não terminaram)
    auto ready = [&](const Process& p) {
        return p.arrival_time <= current_time &&
               p.state != ProcessState::DONE &&
               p.state != ProcessState::RUNNING;
    };

    int best_pid = -1;

    // Percorre todos e escolhe o que tem menos tempo 
    if (policy_ == SchedulingPolicy::SJF_PREEMPTIVE) {
        int min_rem = std::numeric_limits<int>::max();
        for (auto& p : procs) {
            if (ready(p) && p.remaining_time < min_rem) {
                min_rem  = p.remaining_time;
                best_pid = p.pid;
            }
        }
        // Verifica se o processo atual ainda é o menor
        if (running_pid_ != -1) {
            Process* cur = nullptr;
            for (auto& p : procs)
                if (p.pid == running_pid_) { cur = &p; break; }
            if (cur && cur->state == ProcessState::RUNNING &&
                cur->remaining_time <= min_rem)
                return running_pid_; // sem preempção
        }
        return best_pid;
    }

    if (policy_ == SchedulingPolicy::PRIORITY_PREEMPTIVE) {
        // Menor número = maior prioridade
        int best_prio = std::numeric_limits<int>::max();
        for (auto& p : procs) {
            if (ready(p) && p.priority < best_prio) {
                best_prio = p.priority;
                best_pid  = p.pid;
            }
        }
        if (running_pid_ != -1) {
            Process* cur = nullptr;
            for (auto& p : procs)
                if (p.pid == running_pid_) { cur = &p; break; }
            if (cur && cur->state == ProcessState::RUNNING &&
                cur->priority <= best_prio)
                return running_pid_;
        }
        return best_pid;
    }

    // Round-Robin: pega o primeiro pronto por ordem de chegada / pid
    for (auto& p : procs) {
        if (ready(p)) { best_pid = p.pid; break; }
    }
    return best_pid;
}

int Scheduler::tick(std::vector<Process>& procs, int current_time) {

    // ── Marca novos chegantes como READY ──────────────────────────────
    for (auto& p : procs)
        if (p.arrival_time == current_time && p.state == ProcessState::READY)
            p.state = ProcessState::READY; // já está; só garante

    // ── Round-Robin: quantum expirou? ────────────────────────────────
    if (policy_ == SchedulingPolicy::ROUND_ROBIN && running_pid_ != -1) {
        if (quantum_counter_ >= quantum_) {
            // Preempta
            for (auto& p : procs)
                if (p.pid == running_pid_ && p.state == ProcessState::RUNNING)
                    p.state = ProcessState::READY;
            recordGantt(running_pid_, current_time);
            running_pid_      = -1;
            quantum_counter_  = 0;
        }
    }

    // ── Seleciona próximo ──────────────────────────────────────────────
    int next_pid = selectNext(procs, current_time);

    // ── Preempção (SJF / Prioridade) ──────────────────────────────────
    if (next_pid != running_pid_ && running_pid_ != -1) {
        for (auto& p : procs)
            if (p.pid == running_pid_ && p.state == ProcessState::RUNNING)
                p.state = ProcessState::READY;
        recordGantt(running_pid_, current_time);
        running_pid_     = -1;
        quantum_counter_ = 0;
    }

    if (next_pid == -1) {
        running_pid_ = -1;
        return -1; // CPU ociosa
    }

    // ── Executa um tick ───────────────────────────────────────────────
    running_pid_  = next_pid;
    gantt_start_  = current_time; // usado apenas na primeira entrada

    for (auto& p : procs) {
        if (p.pid != running_pid_) continue;

        if (p.response_time == -1) p.response_time = current_time - p.arrival_time;
        if (p.start_time    == -1) p.start_time    = current_time;
        p.state = ProcessState::RUNNING;
        p.remaining_time--;
        quantum_counter_++;

        if (p.remaining_time <= 0) {
            p.finish_time = current_time + 1;
            p.wait_time   = p.finish_time - p.arrival_time - p.burst_time;
            p.state       = ProcessState::DONE;
            recordGantt(running_pid_, current_time + 1);
            running_pid_     = -1;
            quantum_counter_ = 0;
        }
        break;
    }

    // Incrementa wait_time dos processos prontos não executando
    for (auto& p : procs)
        if (p.state == ProcessState::READY && p.arrival_time <= current_time)
            p.wait_time++;

    return next_pid;
}