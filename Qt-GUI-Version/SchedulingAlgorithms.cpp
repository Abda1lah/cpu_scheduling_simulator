// ============================================================================
// SchedulingAlgorithms.cpp
// Scheduling logic taken from the original console project.
// Conventions: smaller priority number = higher priority; ties go to the
// process that comes first after the stable sort by arrival time.
// ============================================================================
#include "SchedulingAlgorithms.h"

#include <algorithm>
#include <climits>
#include <queue>

namespace {

// Stable sort so equal arrival times keep the user's input order.
void sortByArrival(std::vector<Process>& processes) {
    std::stable_sort(processes.begin(), processes.end(),
                     [](const Process& a, const Process& b) { return a.AT < b.AT; });
}

// Adds a block to the Gantt chart. If the same process continues without a
// break, the previous block is extended instead of creating a new one.
void addSegment(std::vector<Segment>& gantt, const std::string& name, int start, int end) {
    if (!gantt.empty() && gantt.back().processName == name && gantt.back().endTime == start) {
        gantt.back().endTime = end;
    } else {
        Segment s;
        s.processName = name;
        s.startTime = start;
        s.endTime = end;
        gantt.push_back(s);
    }
}

void finishProcess(Process& pr, int finishTime) {
    pr.CT = finishTime;
    pr.TAT = pr.CT - pr.AT;
    pr.WT = pr.TAT - pr.BT;
    pr.remainingTime = 0;
    pr.completed = true;
}

// Used when the CPU is idle: the earliest arrival among unfinished processes.
int earliestPendingArrival(const std::vector<Process>& processes) {
    int earliest = INT_MAX;
    for (const Process& pr : processes) {
        if (!pr.completed && pr.AT < earliest) {
            earliest = pr.AT;
        }
    }
    return earliest;
}

// Restores the input order, computes the averages and detects idle gaps.
ScheduleResult buildResult(std::vector<Process> processes, std::vector<Segment> gantt) {
    std::stable_sort(processes.begin(), processes.end(),
                     [](const Process& a, const Process& b) { return a.id < b.id; });

    ScheduleResult result;
    double totalTAT = 0;
    double totalWT = 0;
    for (const Process& pr : processes) {
        totalTAT += pr.TAT;
        totalWT += pr.WT;
    }
    if (!processes.empty()) {
        result.avgTAT = totalTAT / processes.size();
        result.avgWT = totalWT / processes.size();
    }
    for (size_t i = 1; i < gantt.size(); ++i) {
        if (gantt[i].startTime > gantt[i - 1].endTime) {
            result.hasIdleGaps = true;
        }
    }
    result.processes = std::move(processes);
    result.gantt = std::move(gantt);
    return result;
}

// Shared engine for SJF and Non-preemptive Priority. "better(a, b)" must return
// true when a is strictly better than b (shorter burst / smaller priority number).
template <typename Better>
ScheduleResult runNonPreemptive(std::vector<Process> processes, Better better) {
    if (processes.empty()) return ScheduleResult();

    sortByArrival(processes);
    const int n = static_cast<int>(processes.size());
    std::vector<Segment> gantt;
    int currentTime = processes[0].AT;
    int completedCount = 0;

    while (completedCount < n) {
        int chosen = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].AT <= currentTime && !processes[i].completed) {
                if (chosen == -1 || better(processes[i], processes[chosen])) {
                    chosen = i;
                }
            }
        }

        if (chosen == -1) {                         // CPU idle: jump to next arrival
            currentTime = earliestPendingArrival(processes);
            continue;
        }

        const int start = currentTime;
        currentTime += processes[chosen].BT;
        addSegment(gantt, processes[chosen].p, start, currentTime);
        finishProcess(processes[chosen], currentTime);
        completedCount++;
    }
    return buildResult(std::move(processes), std::move(gantt));
}

// Shared engine for SRTF and Preemptive Priority (decision every time unit).
template <typename Better>
ScheduleResult runPreemptive(std::vector<Process> processes, Better better) {
    if (processes.empty()) return ScheduleResult();

    sortByArrival(processes);
    const int n = static_cast<int>(processes.size());
    std::vector<Segment> gantt;
    int currentTime = processes[0].AT;
    int completedCount = 0;

    while (completedCount < n) {
        int chosen = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].AT <= currentTime && processes[i].remainingTime > 0) {
                if (chosen == -1 || better(processes[i], processes[chosen])) {
                    chosen = i;
                }
            }
        }

        if (chosen == -1) {                         // CPU idle: jump to next arrival
            currentTime = earliestPendingArrival(processes);
            continue;
        }

        const int start = currentTime;
        processes[chosen].remainingTime--;
        currentTime++;
        addSegment(gantt, processes[chosen].p, start, currentTime);

        if (processes[chosen].remainingTime == 0) {
            finishProcess(processes[chosen], currentTime);
            completedCount++;
        }
    }
    return buildResult(std::move(processes), std::move(gantt));
}

} // namespace

// ---------------------------------------------------------------- FCFS
ScheduleResult runFCFS(std::vector<Process> processes) {
    if (processes.empty()) return ScheduleResult();

    sortByArrival(processes);
    std::vector<Segment> gantt;
    int currentTime = processes[0].AT;

    for (Process& pr : processes) {
        if (currentTime < pr.AT) {                  // CPU idle until this arrival
            currentTime = pr.AT;
        }
        const int start = currentTime;
        currentTime += pr.BT;
        addSegment(gantt, pr.p, start, currentTime);
        finishProcess(pr, currentTime);
    }
    return buildResult(std::move(processes), std::move(gantt));
}

// ---------------------------------------------------------------- SJF
ScheduleResult runSJF(std::vector<Process> processes) {
    return runNonPreemptive(std::move(processes),
        [](const Process& a, const Process& b) { return a.BT < b.BT; });
}

// ---------------------------------------------------------------- SRTF
ScheduleResult runSRTF(std::vector<Process> processes) {
    return runPreemptive(std::move(processes),
        [](const Process& a, const Process& b) { return a.remainingTime < b.remainingTime; });
}

// ---------------------------------------------------------------- Priority
ScheduleResult runPriorityNonPreemptive(std::vector<Process> processes) {
    return runNonPreemptive(std::move(processes),
        [](const Process& a, const Process& b) { return a.Priority < b.Priority; });
}

ScheduleResult runPriorityPreemptive(std::vector<Process> processes) {
    return runPreemptive(std::move(processes),
        [](const Process& a, const Process& b) { return a.Priority < b.Priority; });
}

// ---------------------------------------------------------------- Round Robin
ScheduleResult runRoundRobin(std::vector<Process> processes, int timeQuantum) {
    if (processes.empty() || timeQuantum <= 0) return ScheduleResult();

    sortByArrival(processes);
    const int n = static_cast<int>(processes.size());
    std::vector<Segment> gantt;
    std::queue<int> readyQueue;
    std::vector<bool> enqueued(n, false);
    int currentTime = processes[0].AT;
    int completedCount = 0;

    // Puts every process that has arrived by now (and is not queued yet) in the queue.
    auto enqueueArrivals = [&]() {
        for (int i = 0; i < n; i++) {
            if (!enqueued[i] && processes[i].AT <= currentTime) {
                readyQueue.push(i);
                enqueued[i] = true;
            }
        }
    };

    enqueueArrivals();

    while (completedCount < n) {
        if (readyQueue.empty()) {                   // CPU idle: jump to next arrival
            currentTime = earliestPendingArrival(processes);
            enqueueArrivals();
            continue;
        }

        const int currentIndex = readyQueue.front();
        readyQueue.pop();

        const int start = currentTime;
        const int executionTime = std::min(timeQuantum, processes[currentIndex].remainingTime);

        processes[currentIndex].remainingTime -= executionTime;
        currentTime += executionTime;
        addSegment(gantt, processes[currentIndex].p, start, currentTime);

        // Processes that arrived during this slice go BEFORE the preempted one.
        enqueueArrivals();

        if (processes[currentIndex].remainingTime == 0) {
            finishProcess(processes[currentIndex], currentTime);
            completedCount++;
        } else {
            readyQueue.push(currentIndex);
        }
    }
    return buildResult(std::move(processes), std::move(gantt));
}

// ---------------------------------------------------------------- Dispatcher
ScheduleResult runAlgorithm(Algorithm algorithm,
                            const std::vector<Process>& processes,
                            int timeQuantum) {
    switch (algorithm) {
    case Algorithm::FCFS:                  return runFCFS(processes);
    case Algorithm::SJF:                   return runSJF(processes);
    case Algorithm::SRTF:                  return runSRTF(processes);
    case Algorithm::PriorityNonPreemptive: return runPriorityNonPreemptive(processes);
    case Algorithm::PriorityPreemptive:    return runPriorityPreemptive(processes);
    case Algorithm::RoundRobin:            return runRoundRobin(processes, timeQuantum);
    }
    return ScheduleResult();
}
