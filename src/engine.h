#pragma once
#include "process.h"
#include "scheduler.h"
#include "memory.h"
#include "reporter.h"

struct SimConfig {
    std::string csv_path;
    SchedulingPolicy sched_policy = SchedulingPolicy::ROUND_ROBIN;
    int quantum       = 2;
    PagePolicy page_policy = PagePolicy::FIFO;
    int physical_mb   = 64;
    int virtual_mb    = 256;
    int page_size_mb  = 4;
};

class Engine {
public:
    explicit Engine(const SimConfig& cfg);
    void run();

private:
    SimConfig cfg_;
    std::vector<Process> procs_;
};