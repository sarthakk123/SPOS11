/*
 * Practical 3: Write a program to simulate CPU Scheduling Algorithms: Round Robin (Preemptive)
 * This program simulates the Round Robin scheduling algorithm.
 */

#include <iostream>
#include <algorithm>   // For std::sort, std::max
#include <iomanip>     // For std::setprecision and std::fixed
#include <cstring>     // For memset
#include <queue>       // For the ready queue
#include <cmath>       // For std::min, std::max (though in algorithm, safer to include)

// Structure to hold process information
struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int start_time = -1; // Initialize to -1 to track first run
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
};

// Comparator for sorting by Arrival Time (AT)
bool compare1(process p1, process p2) {
    return p1.arrival_time < p2.arrival_time;
}

// Comparator for sorting by Process ID (PID) for final display
bool compare2(process p1, process p2) {
    return p1.pid < p2.pid;
}

int main() {
    int n;
    int tq; // Time Quantum
    struct process p[100];
    
    float avg_turnaround_time;
    float avg_waiting_time;
    float avg_response_time;
    float cpu_utilisation;
    
    int total_turnaround_time = 0;
    int total_waiting_time = 0;
    int total_response_time = 0;
    int total_burst_time = 0;
    int total_idle_time = 0;
    float throughput;
    
    int burst_remaining[100];
    int mark[100]; // Marks if a process has been added to the queue at least once
    
    memset(mark, 0, sizeof(mark));

    std::cout << std::setprecision(2) << std::fixed;

    std::cout << "Enter the number of processes: ";
    std::cin >> n;
    std::cout << "Enter time quantum: ";
    std::cin >> tq;
    
    for(int i = 0; i < n; i++) {
        std::cout << "Enter arrival time of process "<< i + 1 << ": ";
        std::cin >> p[i].arrival_time;
        std::cout << "Enter burst time of process "<< i + 1 << ": ";
        std::cin >> p[i].burst_time;
        
        burst_remaining[i] = p[i].burst_time;
        total_burst_time += p[i].burst_time;
        p[i].pid = i + 1;
        std::cout << std::endl;
    }

    // 1. Sort processes by arrival time to determine initial queueing order
    std::sort(p, p + n, compare1);

    std::queue<int> q; // Ready Queue stores the INDEX of the process
    int current_time = 0;
    int completed = 0;
    int current_process_index = 0;

    // 2. Initialize the ready queue with the first arriving process
    if (n > 0) {
        q.push(0);
        mark[0] = 1; // Mark the first process as having entered the queue
        current_time = p[0].arrival_time; // Start the clock at the first process arrival time
    }
    
    // Main Scheduling Loop
    while(completed != n) {
        if (q.empty()) {
            // CPU is idle. Advance time to the arrival of the next unqueued process.
            current_time++; 
            // The process index tracking loop (below) will handle finding the next process
        }
        
        if (!q.empty()) {
            int idx = q.front();
            q.pop();

            // 1. Calculate Start Time (Response Time)
            if(p[idx].start_time == -1) {
                // This is the first time the process is run
                p[idx].start_time = current_time;
                p[idx].response_time = p[idx].start_time - p[idx].arrival_time;
            }

            int time_to_run = std::min(tq, burst_remaining[idx]);
            
            // 2. Execute process
            current_time += time_to_run;
            burst_remaining[idx] -= time_to_run;
            
            // 3. Check for new arrivals while the process was running
            for(int i = 0; i < n; i++) {
                // If a process has arrived, is not completed, and has not yet been queued
                if(p[i].arrival_time <= current_time && p[i].pid != p[idx].pid && mark[i] == 0) {
                    q.push(i);
                    mark[i] = 1;
                }
            }

            // 4. Check for completion
            if(burst_remaining[idx] == 0) {
                completed++;
                p[idx].completion_time = current_time;
                p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;
                p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
                
                total_turnaround_time += p[idx].turnaround_time;
                total_waiting_time += p[idx].waiting_time;
                total_response_time += p[idx].response_time;
            }
            else {
                // Not completed, add back to the end of the queue
                q.push(idx);
            }
        }
        
        // This handles cases where the queue becomes empty but there are still future processes
        if(q.empty() && completed != n) {
            int next_unmarked = -1;
            int min_arrival = 10000000;
            // Find the process that arrives next that hasn't been queued yet
            for(int i = 0; i < n; i++) {
                if(mark[i] == 0) {
                    if (p[i].arrival_time < min_arrival) {
                        min_arrival = p[i].arrival_time;
                        next_unmarked = i;
                    }
                }
            }
            if (next_unmarked != -1) {
                // Advance time to the arrival of this next process
                if (current_time < p[next_unmarked].arrival_time) {
                    total_idle_time += p[next_unmarked].arrival_time - current_time;
                    current_time = p[next_unmarked].arrival_time;
                }
                q.push(next_unmarked);
                mark[next_unmarked] = 1;
            }
        }
    }

    // Final Metric Calculations
    
    // Find overall min arrival and max completion for utilization/throughput
    int min_arrival_time = 10000000;
    int max_completion_time = -1;
    for(int i = 0; i < n; i++) {
        min_arrival_time = std::min(min_arrival_time , p[i].arrival_time);
        max_completion_time = std::max(max_completion_time , p[i].completion_time);
    }

    avg_turnaround_time = (float)total_turnaround_time / n;
    avg_waiting_time = (float)total_waiting_time / n;
    avg_response_time = (float)total_response_time / n;
    
    // Utilization and Throughput calculations
    
    // Corrected utilization: (Total Burst Time) / (Total Time Elapsed since T=0) * 100
    if (max_completion_time > 0) {
        cpu_utilisation = ((float)total_burst_time / (float)max_completion_time) * 100;
    } else {
        cpu_utilisation = 0.0;
    }
    
    int total_time_span = max_completion_time - min_arrival_time;
    if (total_time_span > 0) {
        throughput = (float)n / total_time_span;
    } else {
        throughput = 0.0;
    }

    // Sort back by ID for final output display
    std::sort(p, p + n ,compare2);

    std::cout << std::endl << std::endl;

    // Display Results
    std::cout << "#P\t" << "AT\t" << "BT\t" << "ST\t" << "CT\t" << "TAT\t" << "WT\t" << "RT\t" << "\n" << std::endl;

    for(int i = 0; i < n; i++) {
        std::cout << p[i].pid << "\t" << p[i].arrival_time << "\t" << p[i].burst_time << "\t" 
             << p[i].start_time << "\t" << p[i].completion_time << "\t" << p[i].turnaround_time << "\t" 
             << p[i].waiting_time << "\t" << p[i].response_time << "\t" << "\n" << std::endl;
    }
    
    std::cout << "--- Summary Metrics ---" << std::endl;
    std::cout << "Average Turnaround Time = " << avg_turnaround_time << std::endl;
    std::cout << "Average Waiting Time = " << avg_waiting_time << std::endl;
    std::cout << "Average Response Time = " << avg_response_time << std::endl;
    std::cout << "CPU Utilization = " << cpu_utilisation << "%" << std::endl;
    std::cout << "Throughput = " << throughput << " process/unit time" << std::endl;
    
    return 0;
}

