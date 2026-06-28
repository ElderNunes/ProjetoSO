#include "process.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>

// LENDO O CSV

std::vector<Process> parseCSV(const std::string& path) {
    std::vector<Process> procs;
    std::ifstream file(path); // Abrir arquivo

    if (!file.is_open())
        throw std::runtime_error("Nao foi possivel abrir o arquivo: " + path);

    std::string line;
    // Pula o cabecalho se existir
    if (std::getline(file, line)) {
        // Verifica se e cabecalho (contém letras)
        bool is_header = false;
        for (char c : line) {
            if (std::isalpha(c)) { is_header = true; break; }
        }
        if (!is_header) {
            // Era dado, processa a linha
            std::istringstream ss(line);
            std::string tok;
            Process p;
            p.pid = (int)procs.size() + 1;
            std::getline(ss, tok, ','); p.arrival_time = std::stoi(tok);
            std::getline(ss, tok, ','); p.burst_time   = std::stoi(tok);
            std::getline(ss, tok, ','); p.priority     = std::stoi(tok);
            std::getline(ss, tok, ','); p.memory_mb    = std::stoi(tok);
            p.remaining_time = p.burst_time; // Tempo restante = Tempo de burst
            procs.push_back(p);
        }
    }

    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream ss(line);
        std::string tok;
        Process p;
        p.pid = (int)procs.size() + 1;
        std::getline(ss, tok, ','); p.arrival_time = std::stoi(tok);
        std::getline(ss, tok, ','); p.burst_time   = std::stoi(tok);
        std::getline(ss, tok, ','); p.priority     = std::stoi(tok);
        std::getline(ss, tok, ','); p.memory_mb    = std::stoi(tok);
        p.remaining_time = p.burst_time;
        procs.push_back(p);
    }

    std::cout << "[CSV] " << procs.size() << " processo(s) carregado(s).\n";
    return procs;
}