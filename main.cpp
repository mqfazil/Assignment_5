#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <climits>

struct Process {
    int id;
    int burst;
};

void printTable(const std::string& algo,
                const std::vector<int>& waitTime,
                const std::vector<int>& turnaround,
                int n)
{
    std::cout << "\n----------------- " << algo << " -----------------\n";
    std::cout << std::left
              << std::setw(12) << "Process ID"
              << std::setw(14) << "Waiting Time"
              << "Turnaround Time\n";
    std::cout << std::string(42, '-') << "\n";

    double totalWT = 0, totalTAT = 0;
    for (int i = 0; i < n; i++) {
        totalWT  += waitTime[i];
        totalTAT += turnaround[i];
        std::cout << std::left
                  << std::setw(12) << (i + 1)
                  << std::setw(14) << waitTime[i]
                  << turnaround[i] << "\n";
    }

    std::cout << std::string(42, '-') << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Average Waiting Time   : " << totalWT  / n << " ms\n";
    std::cout << "Average Turnaround Time: " << totalTAT / n << " ms\n";
}

void fcfs(std::vector<Process> procs) {
    int n = procs.size();
    std::vector<int> waitTime(n), turnaround(n);

    // All arrive at t=0; order is as given (P1..P5)
    int currentTime = 0;
    for (int i = 0; i < n; i++) {
        waitTime[i]   = currentTime;
        turnaround[i] = currentTime + procs[i].burst;
        currentTime  += procs[i].burst;
    }
    printTable("FCFS", waitTime, turnaround, n);
}

void sjf(std::vector<Process> procs) {
    int n = procs.size();
    std::vector<int> waitTime(n), turnaround(n);
    std::vector<bool> done(n, false);

    // Non-preemptive SJF: at each step pick the undone process with shortest burst
    int currentTime = 0;
    for (int step = 0; step < n; step++) {
        // Find shortest burst among remaining (all arrive at t=0)
        int minBurst = INT_MAX;
        int idx = -1;
        for (int i = 0; i < n; i++) {
            if (!done[i] && procs[i].burst < minBurst) {
                minBurst = procs[i].burst;
                idx = i;
            }
        }
        waitTime[idx]   = currentTime;
        turnaround[idx] = currentTime + procs[idx].burst;
        currentTime    += procs[idx].burst;
        done[idx]        = true;
    }
    printTable("SJF (Non-Preemptive)", waitTime, turnaround, n);
}

int main() {
    // Processes from Q2: P1=2, P2=1, P3=8, P4=4, P5=5 (all arrive at t=0)
    std::vector<Process> processes = {
        {1, 2},
        {2, 1},
        {3, 8},
        {4, 4},
        {5, 5}
    };

    fcfs(processes);
    sjf(processes);

    return 0;
}