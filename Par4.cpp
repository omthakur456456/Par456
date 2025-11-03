#include <stdio.h>

struct Process {
    int pid;
    int arrival;
    int burst;
    int remaining;
    int waiting;
    int turnaround;
};

int main() {
    int n, time = 0, quantum, completed = 0;
    int i, done;
    float total_wait = 0, total_turn = 0;
    struct Process p[10];
    
    printf("Enter number of processes: ");
    scanf("%d", &n);
    
    // Input arrival and burst times
    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for Process %d: ", p[i].pid);
        scanf("%d%d", &p[i].arrival, &p[i].burst);
        p[i].remaining = p[i].burst;
        p[i].waiting = 0;
        p[i].turnaround = 0;
    }
    
    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);
    
    do {
        done = 1;
        for (i = 0; i < n; i++) {
            if (p[i].remaining > 0 && p[i].arrival <= time) {
                done = 0;
                if (p[i].remaining > quantum) {
                    time += quantum;
                    p[i].remaining -= quantum;
                } else {
                    time += p[i].remaining;
                    p[i].waiting = time - p[i].arrival - p[i].burst;
                    p[i].turnaround = time - p[i].arrival;
                    p[i].remaining = 0;
                    completed++;
                }
            } else if (p[i].arrival > time && p[i].remaining > 0) {
                // If no process has arrived, skip time forward
                time++;
                break;
            }
        }
    } while (completed < n);
    
    // Output results
    printf("\nPID\tArrival\tBurst\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].waiting, p[i].turnaround);
        total_wait += p[i].waiting;
        total_turn += p[i].turnaround;
    }
    
    printf("Average Waiting Time: %.2f\n", total_wait / n);
    printf("Average Turnaround Time: %.2f\n", total_turn / n);
    
    return 0;
}
