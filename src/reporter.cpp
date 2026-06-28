#include "reporter.h"
#include <iostream>
#include <iomanip>
#include <numeric>

void Reporter::generate(const std::vector<Process>& procs,
                        const std::vector<GanttEntry>& gantt,
                        const std::string& policy_name,
                        int total_page_faults,
                        const std::string& page_policy_name) {
    std::cout << "\n========================================\n";
    std::cout << "  RELATORIO FINAL\n";
    std::cout << "  Escalonamento : " << policy_name      << "\n";
    std::cout << "  Substituicao  : " << page_policy_name << "\n";
    std::cout << "========================================\n";
    printGantt(gantt);
    printMetrics(procs);
    std::cout << "\n  Total de Page Faults: " << total_page_faults << "\n";
    std::cout << "========================================\n";
}

void Reporter::printGantt(const std::vector<GanttEntry>& gantt) {
    std::cout << "\n  Linha do Tempo (Gantt):\n  |";
    for (auto& e : gantt) {
        if (e.pid == -1)
            std::cout << " IDLE(" << e.start << "-" << e.end << ") |";
        else
            std::cout << " P" << e.pid << "(" << e.start << "-" << e.end << ") |";
    }
    std::cout << "\n";
}

void Reporter::printMetrics(const std::vector<Process>& procs) {
    std::cout << "\n  " << std::left
              << std::setw(6)  << "PID"
              << std::setw(10) << "Chegada"
              << std::setw(10) << "Burst"
              << std::setw(12) << "Fim"
              << std::setw(12) << "Espera"
              << std::setw(14) << "Resp.Time"
              << "\n  " << std::string(62, '-') << "\n";

    double sum_wait = 0, sum_resp = 0;
    for (auto& p : procs) {
        std::cout << "  " << std::left
                  << std::setw(6)  << p.pid
                  << std::setw(10) << p.arrival_time
                  << std::setw(10) << p.burst_time
                  << std::setw(12) << p.finish_time
                  << std::setw(12) << p.wait_time
                  << std::setw(14) << p.response_time
                  << "\n";
        sum_wait += p.wait_time;
        sum_resp += p.response_time;
    }

    int n = (int)procs.size();
    std::cout << "\n  Tempo Medio de Espera   : " << std::fixed << std::setprecision(2)
              << sum_wait / n << "\n";
    std::cout << "  Tempo Medio de Resposta : " << std::fixed << std::setprecision(2)
              << sum_resp / n << "\n";
}