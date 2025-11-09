/*
 * Practical 3: Write a program to simulate CPU Scheduling Algorithms: SJF (Preemptive / SRTF)
 * This program simulates the Shortest Remaining Time First (SRTF) scheduling algorithm.
 */

#include <iostream>
#include <algorithm> // For std::min, std::max
#include <iomanip>   // For std::setprecision and std::fixed
#include <cmath>     // For general math functions
#include <cstring>   // For memset
using namespace std;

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

// Comparator for sorting by Process ID (PID) for final display
bool compareID(process p1, process p2) {
    return p1.pid < p2.pid;
}

int main() {
    int n;
    struct process p[100];
    float avg_turnaround_time;
    float avg_waiting_time;
    float avg_response_time;
    float cpu_utilisation;
    int total_turnaround_time = 0;
    int total_waiting_time = 0;
    int total_response_time = 0;
    int total_idle_time = 0;
    float throughput;
    
    // Array to hold the remaining burst time for each process (crucial for preemptive)
    int burst_remaining[100];
    int is_completed[100]; // Marks if a process is done
    
    memset(is_completed , 0, sizeof(is_completed));

    cout << setprecision(2) << fixed;

    cout << "Enter the number of processes: ";
    cin >> n;

    for(int i = 0; i < n; i++) {
        cout << "Enter arrival time of process " << i + 1 << ": ";
        cin >> p[i].arrival_time;
        cout << "Enter burst time of process " << i + 1 << ": ";
        cin >> p[i].burst_time;
        burst_remaining[i] = p[i].burst_time; // Initialize remaining burst time
        p[i].pid = i + 1;
        cout << endl;
    }

    int current_time = 0;
    int completed = 0;
    int total_burst_time = 0; // Needed for accurate utilization calculation

    // Calculate total burst time initially
    for(int i = 0; i < n; i++) {
        total_burst_time += p[i].burst_time;
    }

    while(completed != n) {
        int idx = -1; // Index of the process with shortest remaining time
        int min_burst = 10000000;
        
        // Find the process with the shortest remaining burst time that has arrived
        for(int i = 0; i < n; i++) {
            if(p[i].arrival_time <= current_time && is_completed[i] == 0) {
                if(burst_remaining[i] < min_burst) {
                    min_burst = burst_remaining[i];
                    idx = i;
                }
                // Tie-breaker: If remaining burst times are equal, select the one that arrived earlier (FCFS)
                else if(burst_remaining[i] == min_burst) {
                    if(idx == -1 || p[i].arrival_time < p[idx].arrival_time) {
                        idx = i;
                    }
                }
            }
        }

        if(idx != -1) {
            // Process found:
            
            // 1. Record start time and response time on first run
            if(p[idx].start_time == -1) {
                p[idx].start_time = current_time;
                p[idx].response_time = p[idx].start_time - p[idx].arrival_time;
            }

            // 2. Run the process for 1 unit of time (Preemption check happens at the start of next loop)
            burst_remaining[idx] -= 1;
            current_time++;

            // 3. Check for completion
            if(burst_remaining[idx] == 0) {
                p[idx].completion_time = current_time;
                p[idx].turnaround_time = p[idx].completion_time - p[idx].arrival_time;
                p[idx].waiting_time = p[idx].turnaround_time - p[idx].burst_time;
                
                total_turnaround_time += p[idx].turnaround_time;
                total_waiting_time += p[idx].waiting_time;
                total_response_time += p[idx].response_time;

                is_completed[idx] = 1;
                completed++;
            }
        }
        else {
            // CPU is idle, advance time
            current_time++;
        }
    }
    
    // Find overall min arrival and max completion for utilization/throughput
    int min_arrival_time = 10000000;
    int max_completion_time = -1;
    for(int i = 0; i < n; i++) {
        min_arrival_time = min(min_arrival_time , p[i].arrival_time);
        max_completion_time = max(max_completion_time , p[i].completion_time);
    }
    
    // Total elapsed time since the first process arrived
    int total_time = max_completion_time - min_arrival_time;
    
    // Total idle time is the total elapsed time minus total burst time
    total_idle_time = max_completion_time - total_burst_time;
    
    // 3. Calculate Averages and Utilization
    avg_turnaround_time = (float)total_turnaround_time / n;
    avg_waiting_time = (float)total_waiting_time / n;
    avg_response_time = (float)total_response_time / n;
    
    if (max_completion_time > 0) {
        // Utilization is (Total Burst Time) / (Total Completion Time)
        cpu_utilisation = ((float)total_burst_time / (float)max_completion_time) * 100;
    } else {
        cpu_utilisation = 0.0;
    }

    if (total_time > 0) {
        throughput = (float)n / total_time;
    } else {
        throughput = 0.0;
    }

    // Sort back by ID for final output display
    sort(p, p + n, compareID);

    cout << endl << endl;

    // Display Results
    cout << "#P\t" << "AT\t" << "BT\t" << "ST\t" << "CT\t" << "TAT\t" << "WT\t" << "RT\t" << "\n" << endl;

    for(int i = 0; i < n; i++) {
        cout << p[i].pid << "\t" << p[i].arrival_time << "\t" << p[i].burst_time << "\t" 
             << p[i].start_time << "\t" << p[i].completion_time << "\t" << p[i].turnaround_time << "\t" 
             << p[i].waiting_time << "\t" << p[i].response_time << "\t" << "\n" << endl;
    }
    cout << "Average Turnaround Time = " << avg_turnaround_time << endl;
    cout << "Average Waiting Time = " << avg_waiting_time << endl;
    cout << "Average Response Time = " << avg_response_time << endl;
    cout << "CPU Utilization = " << cpu_utilisation << "%" << endl;
    cout << "Throughput = " << throughput << " process/unit time" << endl;
    
    return 0;
}

