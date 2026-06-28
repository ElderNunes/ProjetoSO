#include "engine.h"
#include <iostream>
#include <cmath>
#include <algorithm>

Engine::Engine(const SimConfig& cfg) : cfg_(cfg) {
    procs_ = parseCSV(cfg_.csv_path);

    // Calcula quantas páginas cada processo precisa
    for (auto& p : procs_) {
        p.pages_needed = (int)std::ceil((double)p.memory_mb / cfg_.page_size_mb);
    }
}

void Engine::run() {
    Scheduler scheduler(cfg_.sched_policy, cfg_.quantum);
    MemoryManager memory(cfg_.physical_mb, cfg_.virtual_mb,
                         cfg_.page_size_mb, cfg_.page_policy);
    Reporter reporter;

    int clock = 0;

    // Simulação termina quando todos os processos acabam
    auto all_done = [&]() {
        for (auto& p : procs_)
            if (p.state != ProcessState::DONE) return false;
        return true;
    };

    // Limite de segurança para evitar loop infinito
    int max_ticks = 10000;

    std::cout << "[ENGINE] Iniciando simulacao...\n";
    std::cout << "[ENGINE] Escalonador : " << scheduler.policyName() << "\n";
    std::cout << "[ENGINE] Mem. Fisica : " << cfg_.physical_mb << " MB  ("
              << cfg_.physical_mb / cfg_.page_size_mb << " frames)\n";
    std::cout << "[ENGINE] Politica PG : " << memory.policyName() << "\n\n";

    while (!all_done() && clock < max_ticks) {
        // ── Tick do escalonador ───────────────────────────────────────
        int running_pid = scheduler.tick(procs_, clock);

        // ── Acesso a memória do processo em execução ──────────────────
        if (running_pid != -1) {
            Process* p = nullptr;
            for (auto& proc : procs_)
                if (proc.pid == running_pid) { p = &proc; break; }

            if (p) {
                int faults = memory.accessPages(p->pid, p->pages_needed);
                if (faults > 0)
                    std::cout << "[MEM] t=" << clock << " P" << running_pid
                              << " -> " << faults << " page fault(s)\n";
            }
        }

        // ── Libera memória de processos concluídos ────────────────────
        for (auto& p : procs_)
            if (p.state == ProcessState::DONE && p.finish_time == clock + 1)
                memory.releaseProcess(p.pid);

        clock++;
    }

    if (clock >= max_ticks)
        std::cerr << "[AVISO] Limite de ticks atingido!\n";

    std::cout << "\n[ENGINE] Simulacao concluida em " << clock << " unidades de tempo.\n";

    reporter.generate(procs_, scheduler.getGantt(),
                      scheduler.policyName(),
                      memory.totalPageFaults(),
                      memory.policyName());
}