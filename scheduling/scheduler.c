#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

typedef struct {
    int pid;
    int arrival;
    int burst;
    int priority;
    int remaining;
    int finish;
    int waiting;
    int turnaround;
} Process;

void reset(Process p[], Process orig[], int n) {
    for (int i = 0; i < n; i++) {
        p[i] = orig[i];
        p[i].remaining = orig[i].burst;
        p[i].finish = p[i].waiting = p[i].turnaround = 0;
    }
}

void print_results(Process p[], int n, char *algo) {
    printf("\n--- %s Results ---\n", algo);
    printf("%-5s %-10s %-10s %-10s %-12s %-12s\n",
           "PID", "Arrival", "Burst", "Priority", "Waiting", "Turnaround");
    float avg_wt = 0, avg_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("%-5d %-10d %-10d %-10d %-12d %-12d\n",
               p[i].pid, p[i].arrival, p[i].burst,
               p[i].priority, p[i].waiting, p[i].turnaround);
        avg_wt += p[i].waiting;
        avg_tat += p[i].turnaround;
    }
    printf("Average Waiting Time: %.2f\n", avg_wt / n);
    printf("Average Turnaround Time: %.2f\n", avg_tat / n);
}

// FCFS
void fcfs(Process p[], int n) {
    int time = 0;
    // sort by arrival
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (p[j].arrival > p[j+1].arrival) {
                Process tmp = p[j]; p[j] = p[j+1]; p[j+1] = tmp;
            }
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival) time = p[i].arrival;
        p[i].waiting = time - p[i].arrival;
        p[i].finish = time + p[i].burst;
        p[i].turnaround = p[i].finish - p[i].arrival;
        time = p[i].finish;
    }
    print_results(p, n, "FCFS");
}

// SJF Non-Preemptive
void sjf(Process p[], int n) {
    int time = 0, completed = 0;
    int done[MAX] = {0};
    while (completed < n) {
        int idx = -1, min_burst = 99999;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time && p[i].burst < min_burst) {
                min_burst = p[i].burst;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        p[idx].waiting = time - p[idx].arrival;
        p[idx].finish = time + p[idx].burst;
        p[idx].turnaround = p[idx].finish - p[idx].arrival;
        time = p[idx].finish;
        done[idx] = 1;
        completed++;
    }
    print_results(p, n, "SJF (Non-Preemptive)");
}

// Round Robin
void round_robin(Process p[], int n, int quantum) {
    int time = 0, completed = 0;
    int queue[MAX * 10], front = 0, rear = 0;
    int in_queue[MAX] = {0};

    // sort by arrival
    for (int i = 0; i < n-1; i++)
        for (int j = 0; j < n-i-1; j++)
            if (p[j].arrival > p[j+1].arrival) {
                Process tmp = p[j]; p[j] = p[j+1]; p[j+1] = tmp;
            }

    queue[rear++] = 0;
    in_queue[0] = 1;

    while (completed < n) {
        if (front == rear) { time++; 
            for (int i = 0; i < n; i++)
                if (!in_queue[i] && p[i].remaining > 0 && p[i].arrival <= time) {
                    queue[rear++] = i; in_queue[i] = 1;
                }
            continue;
        }
        int idx = queue[front++];
        int exec = (p[idx].remaining < quantum) ? p[idx].remaining : quantum;
        p[idx].remaining -= exec;
        time += exec;

        for (int i = 0; i < n; i++)
            if (!in_queue[i] && p[i].remaining > 0 && p[i].arrival <= time) {
                queue[rear++] = i; in_queue[i] = 1;
            }

        if (p[idx].remaining == 0) {
            p[idx].finish = time;
            p[idx].turnaround = p[idx].finish - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            completed++;
        } else {
            queue[rear++] = idx;
        }
    }
    print_results(p, n, "Round Robin");
}

// Priority Non-Preemptive
void priority_np(Process p[], int n) {
    int time = 0, completed = 0;
    int done[MAX] = {0};
    while (completed < n) {
        int idx = -1, min_pri = 99999;
        for (int i = 0; i < n; i++) {
            if (!done[i] && p[i].arrival <= time && p[i].priority < min_pri) {
                min_pri = p[i].priority;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        p[idx].waiting = time - p[idx].arrival;
        p[idx].finish = time + p[idx].burst;
        p[idx].turnaround = p[idx].finish - p[idx].arrival;
        time = p[idx].finish;
        done[idx] = 1;
        completed++;
    }
    print_results(p, n, "Priority (Non-Preemptive)");
}

int main() {
    Process original[MAX] = {
        {1, 0, 8, 3, 8, 0, 0, 0},
        {2, 1, 4, 1, 4, 0, 0, 0},
        {3, 2, 9, 4, 9, 0, 0, 0},
        {4, 3, 5, 2, 5, 0, 0, 0},
    };
    int n = 4;
    int quantum = 3;
    Process p[MAX];

    reset(p, original, n);
    fcfs(p, n);

    reset(p, original, n);
    sjf(p, n);

    reset(p, original, n);
    round_robin(p, n, quantum);

    reset(p, original, n);
    priority_np(p, n);
	
    reset(p, original, n);
    srtn(p, n);

    reset(p, original, n);
    priority_p(p, n);

    // Save results to file for Python visualization
    FILE *f = fopen("results.csv", "w");
    fprintf(f, "Algorithm,PID,Arrival,Burst,Waiting,Turnaround\n");
    
    Process temp[MAX];
    reset(temp, original, n);
    fcfs(temp, n);
    for (int i = 0; i < n; i++)
        fprintf(f, "FCFS,%d,%d,%d,%d,%d\n", temp[i].pid, temp[i].arrival, temp[i].burst, temp[i].waiting, temp[i].turnaround);

    reset(temp, original, n);
    sjf(temp, n);
    for (int i = 0; i < n; i++)
        fprintf(f, "SJF,%d,%d,%d,%d,%d\n", temp[i].pid, temp[i].arrival, temp[i].burst, temp[i].waiting, temp[i].turnaround);

    fclose(f);
    printf("\nResults saved to results.csv\n");
    return 0;
}
// SRTN - Preemptive SJF
void srtn(Process p[], int n) {
    int time = 0, completed = 0;
    int prev = -1;
    while (completed < n) {
        int idx = -1, min_rem = 99999;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].remaining < min_rem) {
                min_rem = p[i].remaining;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        p[idx].remaining--;
        time++;
        if (p[idx].remaining == 0) {
            p[idx].finish = time;
            p[idx].turnaround = p[idx].finish - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            completed++;
        }
    }
    print_results(p, n, "SRTN (Preemptive SJF)");
}

// Preemptive Priority
void priority_p(Process p[], int n) {
    int time = 0, completed = 0;
    while (completed < n) {
        int idx = -1, min_pri = 99999;
        for (int i = 0; i < n; i++) {
            if (p[i].arrival <= time && p[i].remaining > 0 && p[i].priority < min_pri) {
                min_pri = p[i].priority;
                idx = i;
            }
        }
        if (idx == -1) { time++; continue; }
        p[idx].remaining--;
        time++;
        if (p[idx].remaining == 0) {
            p[idx].finish = time;
            p[idx].turnaround = p[idx].finish - p[idx].arrival;
            p[idx].waiting = p[idx].turnaround - p[idx].burst;
            completed++;
        }
    }
    print_results(p, n, "Priority (Preemptive)");
}
