#pragma once
#include <vector>
#include <unordered_map>
#include <deque>
#include <string>

enum class PagePolicy { FIFO, LRU, OPTIMAL };

struct PageTableEntry {
    int frame    = -1;   // -1 = não está em memória física
    bool present = false;
};

class MemoryManager {
public:
    MemoryManager(int physical_mb, int virtual_mb, int page_size_mb, PagePolicy policy);

    // Acessa 'pages_needed' páginas do processo pid.
    // Retorna quantos page faults ocorreram nesta chamada.
    int accessPages(int pid, int pages_needed, const std::vector<int>& future_access = {});

    // Remove todas as páginas de um processo da memória física
    void releaseProcess(int pid);

    int totalPageFaults() const { return total_page_faults_; }
    std::string policyName() const;

    void printState() const;

private:
    int physical_frames_;
    int virtual_frames_;
    int page_size_mb_;
    PagePolicy policy_;
    int total_page_faults_ = 0;

    // frames_used[frame_index] = {pid, page}
    struct FrameInfo { int pid; int page; };
    std::vector<FrameInfo> frames_;   // tamanho = physical_frames_
    int free_frames_;

    // Tabela de páginas por processo: page_table_[pid][page] = PageTableEntry
    std::unordered_map<int, std::vector<PageTableEntry>> page_table_;

    // Para FIFO
    std::deque<int> fifo_queue_;  // índices de frame em ordem de chegada

    // Para LRU: mapa frame -> last_use_time
    std::unordered_map<int, int> lru_time_;
    int lru_clock_ = 0;

    int findFreeFrame();
    int evictFIFO();
    int evictLRU();
    int evictOptimal(const std::vector<int>& future_access);
    void loadPage(int pid, int page, int frame);
};