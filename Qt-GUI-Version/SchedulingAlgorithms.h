#pragma once
// ============================================================================
// SchedulingAlgorithms.h
// The six scheduling algorithms. Pure C++ (no Qt).
// Every function takes the processes by value (a private working copy) and
// returns a ScheduleResult. The input vector must not be empty.
// ============================================================================
#include "Process.h"

ScheduleResult runFCFS(std::vector<Process> processes);
ScheduleResult runSJF(std::vector<Process> processes);                      // non-preemptive
ScheduleResult runSRTF(std::vector<Process> processes);                     // preemptive
ScheduleResult runPriorityNonPreemptive(std::vector<Process> processes);
ScheduleResult runPriorityPreemptive(std::vector<Process> processes);
ScheduleResult runRoundRobin(std::vector<Process> processes, int timeQuantum);

// Convenience dispatcher used by the GUI. timeQuantum is only used by Round Robin.
ScheduleResult runAlgorithm(Algorithm algorithm,
                            const std::vector<Process>& processes,
                            int timeQuantum);
