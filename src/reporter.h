#pragma once
#include "process.h"
#include "scheduler.h"
#include <vector>

class Reporter {
public:
    void generate(const std::vector<Process>& procs,
                  const std::vector<GanttEntry>& gantt,
                  const std::string& policy_name,
                  int total_page_faults,
                  const std::string& page_policy_name);
private:
    void printGantt(const std::vector<GanttEntry>& gantt);
    void printMetrics(const std::vector<Process>& procs);
};