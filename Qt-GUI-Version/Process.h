#pragma once
// ============================================================================
// Process.h
// Shared data types. This file has NO Qt code, so the scheduling logic stays
// completely independent from the GUI.
// ============================================================================
#include <string>
#include <vector>

// One process. Same fields as your console project, plus "id" which remembers
// the position in which the user entered the process (used to restore the
// original order after the algorithms sort by arrival time).
struct Process {
    std::string p;              // process name (P1, P2, ...)
    int id = 0;                 // original input position

    int AT = 0;                 // arrival time
    int BT = 0;                 // burst time
    int remainingTime = 0;      // used by SRTF / Priority (preemptive) / RR

    int Priority = 0;           // smaller number = higher priority

    int CT = 0;                 // completion time
    int TAT = 0;                // turnaround time
    int WT = 0;                 // waiting time

    bool completed = false;
};

// One block of the Gantt chart.
struct Segment {
    std::string processName;
    int startTime = 0;
    int endTime = 0;
};

enum class Algorithm {
    FCFS,
    SJF,
    SRTF,
    PriorityNonPreemptive,
    PriorityPreemptive,
    RoundRobin
};

// Everything an algorithm returns to the GUI.
struct ScheduleResult {
    std::vector<Process> processes;   // in the user's original input order
    std::vector<Segment> gantt;       // in execution order
    double avgTAT = 0.0;
    double avgWT = 0.0;
    bool hasIdleGaps = false;         // true if the CPU sat idle between blocks
};
