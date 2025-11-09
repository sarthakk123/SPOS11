/*
 * Practical 3: Write a program to simulate CPU Scheduling Algorithms: FCFS
 * This program simulates the First-Come, First-Served (FCFS) scheduling algorithm.
 */

#include <iostream>
#include <algorithm>
#include <iomanip>
#include <cmath>
using namespace std;

// Structure to hold process information
struct process
{
    int pid;
    int arrival_time;
    int burst_time;
    int start_time;
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
};

bool compareArrival(process p1, process p2)
{
    return p1.arrival_time < p2.arrival_time;
}

bool compareID(process p1, process p2)
{
    return p1.pid < p2.pid;
}

int main()
{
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

    cout << setprecision(2) << fixed;

    cout << "Enter the number of processes: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter arrival time of process " << i + 1 << ": ";
        cin >> p[i].arrival_time;
        cout << "Enter burst time of process " << i + 1 << ": ";
        cin >> p[i].burst_time;
        p[i].pid = i + 1;
        cout << endl;
    }

    // 1. Sort processes based on arrival time
    sort(p, p + n, compareArrival);

    // 2. FCFS Scheduling Logic and Metric Calculation
    for (int i = 0; i < n; i++)
    {
        // Start time is the max of previous process's completion time or its own arrival time
        p[i].start_time = (i == 0) ? p[i].arrival_time : max(p[i - 1].completion_time, p[i].arrival_time);

        // Completion time calculation
        p[i].completion_time = p[i].start_time + p[i].burst_time;

        // Metric calculations
        p[i].turnaround_time = p[i].completion_time - p[i].arrival_time;
        p[i].waiting_time = p[i].turnaround_time - p[i].burst_time;
        p[i].response_time = p[i].start_time - p[i].arrival_time;

        // Total up metrics
        total_turnaround_time += p[i].turnaround_time;
        total_waiting_time += p[i].waiting_time;
        total_response_time += p[i].response_time;

        // Calculate total idle time (CPU idle time)
        total_idle_time += (i == 0) ? (p[i].arrival_time) : (p[i].start_time - p[i - 1].completion_time);
    }

    // 3. Calculate Averages and Utilization
    avg_turnaround_time = (float)total_turnaround_time / n;
    avg_waiting_time = (float)total_waiting_time / n;
    avg_response_time = (float)total_response_time / n;

    // Check if any process ran to avoid division by zero
    if (n > 0 && p[n - 1].completion_time > 0)
    {
        cpu_utilisation = ((p[n - 1].completion_time - total_idle_time) / (float)p[n - 1].completion_time) * 100;
        throughput = float(n) / (p[n - 1].completion_time - p[0].arrival_time);
    }
    else
    {
        cpu_utilisation = 0.0;
        throughput = 0.0;
    }

    // 4. Sort back by ID for final output display
    sort(p, p + n, compareID);

    cout << endl;
    cout << "#P\tAT\tBT\tST\tCT\tTAT\tWT\tRT\t" << "\n"
         << endl;

    for (int i = 0; i < n; i++)
    {
        cout << p[i].pid << "\t" << p[i].arrival_time << "\t" << p[i].burst_time << "\t"
             << p[i].start_time << "\t" << p[i].completion_time << "\t" << p[i].turnaround_time << "\t"
             << p[i].waiting_time << "\t" << p[i].response_time << "\t" << "\n"
             << endl;
    }
    cout << "Average Turnaround Time = " << avg_turnaround_time << endl;
    cout << "Average Waiting Time = " << avg_waiting_time << endl;
    cout << "Average Response Time = " << avg_response_time << endl;
    cout << "CPU Utilization = " << cpu_utilisation << "%" << endl;
    cout << "Throughput = " << throughput << " process/unit time" << endl;

    return 0;
}
