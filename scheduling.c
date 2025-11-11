#include <stdio.h>

int main() {
    int n, i;
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    int arrival[n], burst[n];
    int completion[n], turnaround[n], waiting[n];

    printf("Enter arrival time and burst time for each process:\n");
    for (i = 0; i < n; i++) {
        printf("Process %d:\n", i + 1);
        printf("Arrival Time: ");
        scanf("%d", &arrival[i]);
        printf("Burst Time: ");
        scanf("%d", &burst[i]);
    }

    int current_time = 0;
    for (i = 0; i < n; i++) {
        // If the CPU is idle, move current_time to arrival of the next process
        if (current_time < arrival[i]) {
            current_time = arrival[i];
        }
        completion[i] = current_time + burst[i];      // Completion time
        turnaround[i] = completion[i] - arrival[i];  // Turnaround time
        waiting[i] = turnaround[i] - burst[i];       // Waiting time
        current_time = completion[i];                 
    }

  
    printf("\nProcess\tArrival\tBurst\tCompletion\tTurnaround\tWaiting\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t\t%d\t\t%d\n",
            i + 1, arrival[i], burst[i], completion[i], turnaround[i], waiting[i]);
    }

  
    float total_tat = 0, total_wt = 0;
    for (i = 0; i < n; i++) {
        total_tat += turnaround[i];
        total_wt += waiting[i];
    }
    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);
    printf("Average Waiting Time = %.2f\n", total_wt / n);

    return 0;
}//FCFS



#include <stdio.h>
#define max 10

int main() {
    int n, completed = 0, current_time = 0;
    int at[max], bt[max], rt[max];
    int wt[max], tat[max];
    int min_idx, min_remaining, process_found;
    int gantt[100], gantt_time[100], g_index = 0; // for Gantt chart

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter arrival time of process %d: ", i + 1);
        scanf("%d", &at[i]);
        printf("Enter burst time of process %d: ", i + 1);
        scanf("%d", &bt[i]);
        rt[i] = bt[i];   // remaining time initially = burst time
        wt[i] = 0;
        tat[i] = 0;
    }

    printf("\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n");

    while (completed < n) {
        min_remaining = 100000;
        min_idx = -1;
        process_found = 0;

        // Step 1: Find process with minimum remaining time among arrived ones
        for (int i = 0; i < n; i++) {
            if (at[i] <= current_time && rt[i] > 0) {
                if (rt[i] < min_remaining) {
                    min_remaining = rt[i];
                    min_idx = i;
                    process_found = 1;
                } else if (rt[i] == min_remaining) {
                    // If tie, choose process with earlier arrival
                    if (at[i] < at[min_idx]) {
                        min_idx = i;
                    }
                }
            }
        }

        // Step 2: If a process is found, execute for 1 unit of time
        if (process_found) {
            rt[min_idx]--;
            current_time++;

            // Record execution in Gantt chart
            if (g_index == 0 || gantt[g_index - 1] != min_idx + 1) {
                gantt[g_index] = min_idx + 1;
                gantt_time[g_index] = current_time;
                g_index++;
            } else {
                gantt_time[g_index - 1] = current_time;
            }

            // Step 3: If process completed
            if (rt[min_idx] == 0) {
                completed++;
                tat[min_idx] = current_time - at[min_idx];
                wt[min_idx] = tat[min_idx] - bt[min_idx];
                if (wt[min_idx] < 0)
                    wt[min_idx] = 0;

                printf("%d\t%d\t%d\t%d\t%d\n",
                       min_idx + 1, at[min_idx], bt[min_idx],
                       wt[min_idx], tat[min_idx]);
            }
        } else {
            // If no process has arrived yet
            current_time++;
        }
    }

    // Step 4: Display Gantt Chart
    printf("\nGantt Chart:\n|");
    for (int i = 0; i < g_index; i++) {
        printf(" P%d |", gantt[i]);
    }

    printf("\n0");
    for (int i = 0; i < g_index; i++) {
        printf(" %d", gantt_time[i]);
    }
    printf("\n");

    return 0;
}
//srtf


