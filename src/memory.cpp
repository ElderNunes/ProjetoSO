#include "memory.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <stdexcept>

MemoryManager::MemoryManager(int physical_mb, int virtual_mb, int page_size_mb, PagePolicy policy)
    : page_size_mb_(page_size_mb), policy_(policy) {

    physical_frames_ = physical_mb / page_size_mb;
    virtual_frames_  = virtual_mb  / page_size_mb;
    free_frames_     = physical_frames_;

    frames_.resize(physical_frames_, {-1, -1});
}

std::string MemoryManager::policyName() const {
    switch (policy_) {
        case PagePolicy::FIFO:    return "FIFO";
        case PagePolicy::LRU:     return "LRU";
        case PagePolicy::OPTIMAL: return "Otimo";
    }
    return "?";
}

int MemoryManager::findFreeFrame() {
    for (int i = 0; i < physical_frames_; i++)
        if (frames_[i].pid == -1) return i;
    return -1;
}

void MemoryManager::loadPage(int pid, int page, int frame) {
    frames_[frame] = {pid, page};
    page_table_[pid][page].frame   = frame;
    page_table_[pid][page].present = true;

    if (policy_ == PagePolicy::FIFO)
        fifo_queue_.push_back(frame);
    if (policy_ == PagePolicy::LRU)
        lru_time_[frame] = lru_clock_++;
}

int MemoryManager::evictFIFO() {
    int frame = fifo_queue_.front();
    fifo_queue_.pop_front();
    return frame;
}

int MemoryManager::evictLRU() {
    int oldest_frame = -1;
    int oldest_time  = std::numeric_limits<int>::max();
    for (auto& [f, t] : lru_time_) {
        if (t < oldest_time) { oldest_time = t; oldest_frame = f; }
    }
    lru_time_.erase(oldest_frame);
    return oldest_frame;
}

int MemoryManager::evictOptimal(const std::vector<int>& future_access) {
    // Escolhe o frame cujo conteúdo será usado mais tarde no futuro
    int evict_frame  = -1;
    int farthest_use = -1;

    for (int f = 0; f < physical_frames_; f++) {
        if (frames_[f].pid == -1) continue;
        int pid  = frames_[f].pid;
        int page = frames_[f].page;

        // Procura na lista futura de acessos: usa a codificação pid*1000+page
        int key = pid * 1000 + page;
        int next_use = std::numeric_limits<int>::max();
        for (int i = 0; i < (int)future_access.size(); i++) {
            if (future_access[i] == key) { next_use = i; break; }
        }

        if (next_use > farthest_use) {
            farthest_use = next_use;
            evict_frame  = f;
        }
    }
    return (evict_frame == -1) ? 0 : evict_frame;
}

int MemoryManager::accessPages(int pid, int pages_needed,
                                const std::vector<int>& future_access) {
    // Inicializa tabela de páginas do processo se necessário
    if (page_table_.find(pid) == page_table_.end())
        page_table_[pid].resize(pages_needed);

    if ((int)page_table_[pid].size() < pages_needed)
        page_table_[pid].resize(pages_needed);

    int faults = 0;

    for (int page = 0; page < pages_needed; page++) {
        auto& entry = page_table_[pid][page];

        if (entry.present) {
            // Hit — atualiza LRU
            if (policy_ == PagePolicy::LRU)
                lru_time_[entry.frame] = lru_clock_++;
            continue;
        }

        // Page fault
        faults++;
        total_page_faults_++;

        int frame = findFreeFrame();

        if (frame == -1) {
            // Precisa evictar
            switch (policy_) {
                case PagePolicy::FIFO:    frame = evictFIFO();              break;
                case PagePolicy::LRU:     frame = evictLRU();               break;
                case PagePolicy::OPTIMAL: frame = evictOptimal(future_access); break;
            }
            // Invalida a entrada da página evicada
            int evicted_pid  = frames_[frame].pid;
            int evicted_page = frames_[frame].page;
            if (evicted_pid != -1 && page_table_.count(evicted_pid)) {
                auto& ep = page_table_[evicted_pid];
                if (evicted_page < (int)ep.size()) {
                    ep[evicted_page].present = false;
                    ep[evicted_page].frame   = -1;
                }
            }
        } else {
            free_frames_--;
        }

        loadPage(pid, page, frame);
    }

    return faults;
}

void MemoryManager::releaseProcess(int pid) {
    if (!page_table_.count(pid)) return;
    for (auto& entry : page_table_[pid]) {
        if (!entry.present) continue;
        int f = entry.frame;
        frames_[f] = {-1, -1};
        free_frames_++;
        // Remove do FIFO / LRU
        auto it = std::find(fifo_queue_.begin(), fifo_queue_.end(), f);
        if (it != fifo_queue_.end()) fifo_queue_.erase(it);
        lru_time_.erase(f);
    }
    page_table_.erase(pid);
}

void MemoryManager::printState() const {
    std::cout << "[MEM] Frames ocupados: ";
    for (int i = 0; i < physical_frames_; i++) {
        if (frames_[i].pid != -1)
            std::cout << "[F" << i << ":P" << frames_[i].pid << "p" << frames_[i].page << "] ";
        else
            std::cout << "[F" << i << ":--] ";
    }
    std::cout << " | PageFaults totais: " << total_page_faults_ << "\n";
}