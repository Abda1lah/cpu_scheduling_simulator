#include <iostream>
#include <string>
#include <algorithm>
#include <iomanip>
#include <vector>
using namespace std;

class Process {
public:
    string p;

    int AT;
    int BT;
    int remainingTime;

    int Priority;

    int CT;
    int TAT;
    int WT;

    bool completed=false;
};
// for SRTF
struct Segment {
    string processName;
    int startTime;
    int endTime;
};
//================ Main Function ================

int main() {

    int choice;

    do {

        // Menu
        cout << "\n+----------------------------------+\n";
        cout << "|      CPU Scheduling Simulator    |\n";
        cout << "+----------------------------------+\n";

        cout << "1. FCFS\n";
        cout << "2. SJF\n";
        cout << "3. SRTF\n";
        cout << "4. Priority (Non-Preemptive)\n";
        cout << "5. Priority (Preemptive)\n";
        cout << "6. Round Robin\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 0) {
            cout << "Program terminated.\n";
            break;
        }

        if (choice < 1 || choice > 6) {
            cout << "Invalid choice!\n";
            continue;
        }

        // Number of Processes
        int n;

        cout << "\nEnter number of processes: ";
        cin >> n;

        if (n <= 0) {
            cout << "Invalid number of processes!\n";
            continue;
        }

        // Create Processes
        Process* processes = new Process[n];

        // Input Process Data
        for (int i = 0; i < n; i++) {

            processes[i].p = "P" + to_string(i + 1);

            cout << "\nEnter Arrival Time of "<< processes[i].p << ": ";
            cin >> processes[i].AT;

            cout << "Enter Burst Time of "<< processes[i].p << ": ";
            cin >> processes[i].BT;

            processes[i].remainingTime = processes[i].BT;

            // Priority Input
            if (choice == 4 || choice == 5) {

                cout << "Enter Priority of "<< processes[i].p << ": ";
                cin >> processes[i].Priority;
            }

            // Initialize Results
            processes[i].CT = 0;
            processes[i].TAT = 0;
            processes[i].WT = 0;
        }

        // Time Quantum Input
        int timeQuantum = 0;

        if (choice == 6) {

            cout << "\nEnter Time Quantum: ";
            cin >> timeQuantum;
        }


        // Algorithms.
        switch (choice){
            case 1:{
                //sort by arrival time
                stable_sort(processes, processes + n,[](Process a, Process b) {
                        return a.AT < b.AT;
                    });
                int* startTime = new int[n];
                int currentTime = processes[0].AT;

                // FCFS Scheduling
                for (int i = 0; i < n; i++) {
                    startTime[i] = currentTime;

                    currentTime += processes[i].BT;

                    processes[i].CT = currentTime;

                    processes[i].TAT = processes[i].CT - processes[i].AT;

                    processes[i].WT = processes[i].TAT - processes[i].BT;
                }

                // Display Results
                cout << "\nFCFS Results:\n";
                cout<<"=================================\n";
                cout << left
                    << setw(10) << "Process | "
                    << setw(5) << "AT | "
                    << setw(5) << "BT | "
                    << setw(5) << "CT | "
                    << setw(6) << "TAT | "
                    << setw(10) << "WT" << endl;
                    cout<<"=================================\n";
                for (int i = 0; i < n; i++) {
                    cout << left
                    << setw(8) << processes[i].p<<"| "
                    << setw(3) << processes[i].AT<<"| "
                    << setw(3) << processes[i].BT<<"| "
                    << setw(3) << processes[i].CT<<"| "
                    << setw(4) << processes[i].TAT<<"| "
                    << setw(10) << processes[i].WT << endl;
                }

                // Calculate Averages
                double totalTAT = 0;
                double totalWT = 0;

                for (int i = 0; i < n; i++) {
                    totalTAT += processes[i].TAT;
                    totalWT += processes[i].WT;
                }

                cout << "\nAverage Turnaround Time = "<< totalTAT / n << endl;

                cout << "Average Waiting Time = "<< totalWT / n << endl;

                cout << "\nGantt Chart:\n";
                // Top border
                for (int i = 0; i < n; i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                // Process names
                for (int i = 0; i < n; i++) {
                    cout << "|    " << processes[i].p << "    ";
                }
                cout << "|\n";

                // Bottom border
                for (int i = 0; i < n; i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                // Time values
                cout << startTime[0];

                for (int i = 0; i < n; i++) {
                    if(processes[i].CT<10)
                        cout << "          " << processes[i].CT;
                    else
                        cout << "         " << processes[i].CT;
                }

                cout << endl;

                delete[] startTime;
                break;
            }
            case 2: {
                /*sort by arrival time because if two processes have the same burst time (BT),
                we keep the one that appeared first in the array.*/ 
                stable_sort(processes, processes + n,[](Process a, Process b) {
                        return a.AT < b.AT;
                    });
                int currentTime = processes[0].AT;
                int completedCount = 0;
                int* startTime = new int[n];
                while (completedCount < n) {

                    int shortestIndex = -1;

                    // Find the shortest available process

                    for (int i = 0; i < n; i++) {

                        if (processes[i].AT <= currentTime &&
                            processes[i].completed == false) {

                            if (shortestIndex == -1 ||
                                processes[i].BT < processes[shortestIndex].BT) {

                                shortestIndex = i;
                            }
                        }
                    }

                    // Execute selected process

                    if (shortestIndex != -1) {
                        startTime[shortestIndex] = currentTime;

                        currentTime += processes[shortestIndex].BT;

                        processes[shortestIndex].CT = currentTime;

                        processes[shortestIndex].TAT = processes[shortestIndex].CT - processes[shortestIndex].AT;
                        
                        processes[shortestIndex].WT = processes[shortestIndex].TAT - processes[shortestIndex].BT;
                        
                        processes[shortestIndex].completed = true;
                        
                        completedCount++;
                    }
                }
                cout << "\nSJF Results:\n";
                cout<<"=================================\n";
                cout << left
                << setw(10) << "Process | "
                << setw(5) << "AT | "
                << setw(5) << "BT | "
                << setw(5) << "CT | "
                << setw(6) << "TAT | "
                << setw(10) << "WT" << endl;
                cout<<"=================================\n";
                for (int i = 0; i < n; i++) {
                    cout << left
                    << setw(8) << processes[i].p<<"| "
                    << setw(3) << processes[i].AT<<"| "
                    << setw(3) << processes[i].BT<<"| "
                    << setw(3) << processes[i].CT<<"| "
                    << setw(4) << processes[i].TAT<<"| "
                    << setw(10) << processes[i].WT << endl;
                }
                // Calculate Averages
                double totalTAT = 0;
                double totalWT = 0;

                for (int i = 0; i < n; i++) {

                    totalTAT += processes[i].TAT;
                    totalWT += processes[i].WT;
                }

                cout << "\nAverage Turnaround Time = "
                    << totalTAT / n << endl;

                cout << "Average Waiting Time = "
                    << totalWT / n << endl;

                // sort processes by execution order.
                int* executionOrder = new int[n];

                for (int i = 0; i < n; i++) {
                    executionOrder[i] = i;
                }

                for (int i = 0; i < n - 1; i++) {

                    for (int j = 0; j < n - i - 1; j++) {

                        if (startTime[executionOrder[j]] > startTime[executionOrder[j + 1]]) {

                            int temp = executionOrder[j];

                            executionOrder[j] = executionOrder[j + 1];

                            executionOrder[j + 1] = temp;
                        }
                    }
                }
                cout << "\nGantt Chart:\n";

                // Top Border
                for (int i = 0; i < n; i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                // Process Names
                for (int i = 0; i < n; i++) {

                    int index = executionOrder[i];

                    cout << "|    " << processes[index].p << "    ";
                }
                cout << "|\n";

                // Bottom Border
                for (int i = 0; i < n; i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                // Time
                cout << startTime[executionOrder[0]];

                for (int i = 0; i < n; i++) {

                    int index = executionOrder[i];
                    if(processes[index].CT<10)
                        cout << "          "<< processes[index].CT;
                    else
                    cout << "         "<< processes[index].CT;
                }

                cout << endl;
                delete[] startTime;
                delete[] executionOrder;
                break;
            }
            case 3: {

                stable_sort(processes, processes + n,[](Process a, Process b) {
                        return a.AT < b.AT;
                    });

                int currentTime = processes[0].AT;
                int completedCount = 0;
                vector<Segment> ganttChart;
                while (completedCount < n) {

                    int shortestIndex = -1;
                    // Shortest remaining time
                    for (int i = 0; i < n; i++) {

                        if (processes[i].AT <= currentTime &&
                            processes[i].remainingTime > 0) {

                            if (shortestIndex == -1 ||
                                processes[i].remainingTime <
                                processes[shortestIndex].remainingTime) {

                                shortestIndex = i;
                            }
                        }
                    }
                    if (shortestIndex != -1) {

                        int start = currentTime;

                        processes[shortestIndex].remainingTime--;

                        currentTime++;
                        if (!ganttChart.empty() &&
                            ganttChart.back().processName == processes[shortestIndex].p) {

                            ganttChart.back().endTime = currentTime;
                        }
                        else {
                            ganttChart.push_back({
                            processes[shortestIndex].p,
                            start,
                            currentTime
                            });
                        }
                        if (processes[shortestIndex].remainingTime == 0) {

                            processes[shortestIndex].CT = currentTime;

                            processes[shortestIndex].TAT = processes[shortestIndex].CT - processes[shortestIndex].AT;

                            processes[shortestIndex].WT = processes[shortestIndex].TAT - processes[shortestIndex].BT;

                            completedCount++;
                        }
                    }
                }
                cout << "\nSRTF Results:\n";
                cout<<"=================================\n";
                cout << left
                << setw(10) << "Process | "
                << setw(5) << "AT | "
                << setw(5) << "BT | "
                << setw(5) << "CT | "
                << setw(6) << "TAT | "
                << setw(10) << "WT" << endl;
                cout<<"=================================\n";
                for (int i = 0; i < n; i++) {
                    cout << left
                    << setw(8) << processes[i].p<<"| "
                    << setw(3) << processes[i].AT<<"| "
                    << setw(3) << processes[i].BT<<"| "
                    << setw(3) << processes[i].CT<<"| "
                    << setw(4) << processes[i].TAT<<"| "
                    << setw(10) << processes[i].WT << endl;
                }
                double totalTAT = 0;
                double totalWT = 0;

                for (int i = 0; i < n; i++) {
                    totalTAT += processes[i].TAT;
                    totalWT += processes[i].WT;
                }

                cout << "\nAverage Turnaround Time = "<< totalTAT / n << endl;

                cout << "Average Waiting Time = "<< totalWT / n << endl;
                    cout << "\nGantt Chart:\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "|    " << ganttChart[i].processName << "    ";
                }
                cout << "|\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                cout << ganttChart[0].startTime;

                for (int i = 0; i < ganttChart.size(); i++) {
                    if(ganttChart[i].endTime<10)
                    cout << "          " << ganttChart[i].endTime;
                    else{
                        cout << "         " << ganttChart[i].endTime;
                    }
                }
                cout << endl;
                break;
            }
            case 4: {
                stable_sort(processes, processes + n,[](Process a, Process b) {
                        return a.AT < b.AT;
                    });
                    int currentTime = processes[0].AT;
                    int completedCount = 0;
                    int* startTime = new int[n];
                    while (completedCount < n) {

                        int highestPriorityIndex = -1;

                        for (int i = 0; i < n; i++) {

                            if (processes[i].AT <= currentTime &&
                                processes[i].completed == false) {

                                if (highestPriorityIndex == -1 ||
                                    processes[i].Priority <
                                    processes[highestPriorityIndex].Priority) {

                                    highestPriorityIndex = i;
                                }
                            }
                        }
                        if (highestPriorityIndex != -1) {

                            startTime[highestPriorityIndex] = currentTime;

                            currentTime += processes[highestPriorityIndex].BT;

                            processes[highestPriorityIndex].CT = currentTime;

                            processes[highestPriorityIndex].TAT = processes[highestPriorityIndex].CT - processes[highestPriorityIndex].AT;

                            processes[highestPriorityIndex].WT = processes[highestPriorityIndex].TAT - processes[highestPriorityIndex].BT;

                            processes[highestPriorityIndex].completed = true;

                            completedCount++;
                        }
                    }
                    cout << "\nNon-preemptive Priority Results:\n";
                    cout<<"============================================\n";
                    cout << left
                    << setw(10) << "Process | "
                    << setw(5) << "AT | "
                    << setw(5) << "BT | "
                    << setw(11) << "Priority | "
                    << setw(5) << "CT | "
                    << setw(6) << "TAT | "
                    << setw(10) << "WT" << endl;
                    cout<<"============================================\n";
                    for (int i = 0; i < n; i++) {
                        cout << left
                        << setw(8) << processes[i].p<<"| "
                        << setw(3) << processes[i].AT<<"| "
                        << setw(3) << processes[i].BT<<"| "
                        << setw(4) << right << processes[i].Priority<<setw(7)<< "| "
                        <<left 
                        << setw(3) << processes[i].CT<<"| "
                        << setw(4) << processes[i].TAT<<"| "
                        << setw(10) << processes[i].WT << endl;
                }
                // Calculate Averages
                double totalTAT = 0;
                double totalWT = 0;

                for (int i = 0; i < n; i++) {
                    totalTAT += processes[i].TAT;
                    totalWT += processes[i].WT;
                }

                cout << "\nAverage Turnaround Time = "<< totalTAT / n << endl;

                cout << "Average Waiting Time = "<< totalWT / n << endl;

                // sort processes by execution order.
                int* executionOrder = new int[n];

                for (int i = 0; i < n; i++) {
                    executionOrder[i] = i;
                }

                for (int i = 0; i < n - 1; i++) {
                    for (int j = 0; j < n - i - 1; j++) {

                        if (startTime[executionOrder[j]] >
                            startTime[executionOrder[j + 1]]) {

                            int temp = executionOrder[j];
                            executionOrder[j] = executionOrder[j + 1];
                            executionOrder[j + 1] = temp;
                        }
                    }
                }
                cout << "\nGantt Chart:\n";

                for (int i = 0; i < n; i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                for (int i = 0; i < n; i++) {
                    int index = executionOrder[i];
                    cout << "|    " << processes[index].p << "    ";
                }
                cout << "|\n";

                for (int i = 0; i < n; i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                cout << startTime[executionOrder[0]];

                for (int i = 0; i < n; i++) {
                    int index = executionOrder[i];
                    if(processes[index].CT<10)
                        cout << "          " << processes[index].CT;
                    else
                        cout << "         " << processes[index].CT;
                }
                cout << endl;

                delete[] startTime;
                delete[] executionOrder;

                break;
            }

            case 5: {

                stable_sort(processes, processes + n,[](Process a, Process b) {
                        return a.AT < b.AT;
                    });

                int currentTime = processes[0].AT;
                int completedCount = 0;

                vector<Segment> ganttChart;

                while (completedCount < n) {

                    int highestPriorityIndex = -1;

                    // Find the available process with the highest priority
                    for (int i = 0; i < n; i++) {

                        if (processes[i].AT <= currentTime &&
                            processes[i].remainingTime > 0) {

                            if (highestPriorityIndex == -1 ||
                                processes[i].Priority <
                                processes[highestPriorityIndex].Priority) {

                                highestPriorityIndex = i;
                            }
                        }
                    }

                    // Execute the selected process
                    if (highestPriorityIndex != -1) {

                        int start = currentTime;

                        processes[highestPriorityIndex].remainingTime--;

                        currentTime++;

                        // Record execution in Gantt Chart
                        if (!ganttChart.empty() &&
                            ganttChart.back().processName == processes[highestPriorityIndex].p) {

                            ganttChart.back().endTime = currentTime;
                        }
                        else {
                            ganttChart.push_back({
                                processes[highestPriorityIndex].p,
                                start,
                                currentTime
                            });
                        }

                        // Check if the process has finished
                        if (processes[highestPriorityIndex].remainingTime == 0) {

                            processes[highestPriorityIndex].CT = currentTime;

                            processes[highestPriorityIndex].TAT = processes[highestPriorityIndex].CT - processes[highestPriorityIndex].AT;

                            processes[highestPriorityIndex].WT = processes[highestPriorityIndex].TAT - processes[highestPriorityIndex].BT;

                            completedCount++;
                        }
                    }
                }

                // Display Results
                cout << "\nPreemptive Priority Results:\n";
                    cout<<"============================================\n";
                    cout << left
                    << setw(10) << "Process | "
                    << setw(5) << "AT | "
                    << setw(5) << "BT | "
                    << setw(11) << "Priority | "
                    << setw(5) << "CT | "
                    << setw(6) << "TAT | "
                    << setw(10) << "WT" << endl;
                    cout<<"============================================\n";
                    for (int i = 0; i < n; i++) {
                        cout << left
                        << setw(8) << processes[i].p<<"| "
                        << setw(3) << processes[i].AT<<"| "
                        << setw(3) << processes[i].BT<<"| "
                        << setw(4) << right << processes[i].Priority<<setw(7)<< "| "
                        <<left 
                        << setw(3) << processes[i].CT<<"| "
                        << setw(4) << processes[i].TAT<<"| "
                        << setw(10) << processes[i].WT << endl;
                }

                // Calculate Averages
                double totalTAT = 0;
                double totalWT = 0;

                for (int i = 0; i < n; i++) {
                    totalTAT += processes[i].TAT;
                    totalWT += processes[i].WT;
                }

                cout << "\nAverage Turnaround Time = "
                    << totalTAT / n << endl;

                cout << "Average Waiting Time = "
                    << totalWT / n << endl;

                // Display Gantt Chart
                cout << "\nGantt Chart:\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "|    " << ganttChart[i].processName << "    ";
                }
                cout << "|\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                cout << ganttChart[0].startTime;

                for (int i = 0; i < ganttChart.size(); i++) {
                    if(ganttChart[i].endTime<10)
                        cout << "          " << ganttChart[i].endTime;
                    else 
                        cout << "         " << ganttChart[i].endTime;
                }
                cout << endl;

                break;
            }

            case 6: {

                stable_sort(processes, processes + n,[](Process a, Process b) {
                        return a.AT < b.AT;
                    });

                int currentTime = processes[0].AT;
                int completedCount = 0;

                vector<Segment> ganttChart;
                vector<int> readyQueue;

                int front = 0;

                // Add the first available process
                readyQueue.push_back(0);

                processes[0].completed = true;

                while (completedCount < n) {

                    // Check if the ready queue is empty
                    if (front == readyQueue.size()) {

                        for (int i = 0; i < n; i++) {
                            if (processes[i].remainingTime > 0 &&
                                processes[i].completed == false) {

                                readyQueue.push_back(i);
                                processes[i].completed = true;
                                break;
                            }
                        }
                    }

                    int currentIndex = readyQueue[front];
                    front++;

                    int start = currentTime;

                    int executionTime;

                    if (processes[currentIndex].remainingTime > timeQuantum) {
                        executionTime = timeQuantum;
                    }
                    else {
                        executionTime = processes[currentIndex].remainingTime;
                    }

                    processes[currentIndex].remainingTime -= executionTime;

                    currentTime += executionTime;

                    // Record execution in Gantt Chart
                    if (!ganttChart.empty() &&
                        ganttChart.back().processName == processes[currentIndex].p) {

                        ganttChart.back().endTime = currentTime;
                    }
                    else {
                        ganttChart.push_back({
                            processes[currentIndex].p,
                            start,
                            currentTime
                        });
                    }

                    // Add newly arrived processes to the ready queue
                    for (int i = 0; i < n; i++) {

                        if (processes[i].AT > start &&
                            processes[i].AT <= currentTime &&
                            processes[i].remainingTime > 0 &&
                            processes[i].completed == false) {

                            readyQueue.push_back(i);
                            processes[i].completed = true;
                        }
                    }

                    // Check if the current process has finished
                    if (processes[currentIndex].remainingTime == 0) {

                        processes[currentIndex].CT = currentTime;

                        processes[currentIndex].TAT = processes[currentIndex].CT - processes[currentIndex].AT;

                        processes[currentIndex].WT = processes[currentIndex].TAT - processes[currentIndex].BT;

                        completedCount++;
                    }
                    else {

                        // Add the process again at the end of the queue
                        readyQueue.push_back(currentIndex);
                    }
                }

                // Display Results
                cout << "\nRound Robin Results:\n";
                cout<<"=================================\n";
                cout << left
                << setw(10) << "Process | "
                << setw(5) << "AT | "
                << setw(5) << "BT | "
                << setw(5) << "CT | "
                << setw(6) << "TAT | "
                << setw(10) << "WT" << endl;
                cout<<"=================================\n";
                for (int i = 0; i < n; i++) {
                    cout << left
                    << setw(8) << processes[i].p<<"| "
                    << setw(3) << processes[i].AT<<"| "
                    << setw(3) << processes[i].BT<<"| "
                    << setw(3) << processes[i].CT<<"| "
                    << setw(4) << processes[i].TAT<<"| "
                    << setw(10) << processes[i].WT << endl;
                }

                // Calculate Averages
                double totalTAT = 0;
                double totalWT = 0;

                for (int i = 0; i < n; i++) {
                    totalTAT += processes[i].TAT;
                    totalWT += processes[i].WT;
                }

                cout << "\nAverage Turnaround Time = "
                    << totalTAT / n << endl;

                cout << "Average Waiting Time = "
                    << totalWT / n << endl;

                // Display Gantt Chart
                cout << "\nGantt Chart:\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "|    " << ganttChart[i].processName << "    ";
                }
                cout << "|\n";

                for (int i = 0; i < ganttChart.size(); i++) {
                    cout << "+----------";
                }
                cout << "+\n";

                cout << ganttChart[0].startTime;

                for (int i = 0; i < ganttChart.size(); i++) {
                    if(ganttChart[i].endTime <10)
                        cout << "          " << ganttChart[i].endTime;
                    else
                        cout << "         " << ganttChart[i].endTime;
                }
                cout << endl;

                break;
            }
        }
        // Free Memory
        delete[] processes;

    } while (choice != 0);

    return 0;
}
