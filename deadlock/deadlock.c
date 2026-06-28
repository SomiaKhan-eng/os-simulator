#include <stdio.h>
#include <stdbool.h>

#define MAX_P 5
#define MAX_R 3

int available[MAX_R];
int maximum[MAX_P][MAX_R];
int allocation[MAX_P][MAX_R];
int need[MAX_P][MAX_R];
int n_processes, n_resources;

void calculate_need() {
    for (int i = 0; i < n_processes; i++)
        for (int j = 0; j < n_resources; j++)
            need[i][j] = maximum[i][j] - allocation[i][j];
}

void print_state() {
    printf("\n%-10s", "Process");
    printf("%-20s", "Allocation");
    printf("%-20s", "Max");
    printf("%-20s\n", "Need");
    for (int i = 0; i < n_processes; i++) {
        printf("P%-9d", i);
        for (int j = 0; j < n_resources; j++) printf("%d ", allocation[i][j]);
        printf("%-14s", "");
        for (int j = 0; j < n_resources; j++) printf("%d ", maximum[i][j]);
        printf("%-14s", "");
        for (int j = 0; j < n_resources; j++) printf("%d ", need[i][j]);
        printf("\n");
    }
    printf("\nAvailable: ");
    for (int j = 0; j < n_resources; j++) printf("%d ", available[j]);
    printf("\n");
}

bool bankers_algorithm(int safe_seq[]) {
    int work[MAX_R];
    bool finish[MAX_P] = {false};
    for (int j = 0; j < n_resources; j++)
        work[j] = available[j];

    int count = 0;
    while (count < n_processes) {
        bool found = false;
        for (int i = 0; i < n_processes; i++) {
            if (!finish[i]) {
                bool can_allocate = true;
                for (int j = 0; j < n_resources; j++) {
                    if (need[i][j] > work[j]) {
                        can_allocate = false;
                        break;
                    }
                }
                if (can_allocate) {
                    for (int j = 0; j < n_resources; j++)
                        work[j] += allocation[i][j];
                    safe_seq[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }
        if (!found) {
            printf("\nSYSTEM IS IN DEADLOCK STATE!\n");
            printf("No safe sequence exists.\n");
            return false;
        }
    }
    return true;
}

bool request_resources(int pid, int request[]) {
    printf("\nProcess P%d requesting: ", pid);
    for (int j = 0; j < n_resources; j++) printf("%d ", request[j]);
    printf("\n");

    // Check request <= need
    for (int j = 0; j < n_resources; j++) {
        if (request[j] > need[pid][j]) {
            printf("ERROR: Request exceeds maximum need!\n");
            return false;
        }
    }
    // Check request <= available
    for (int j = 0; j < n_resources; j++) {
        if (request[j] > available[j]) {
            printf("Process P%d must WAIT — resources not available.\n", pid);
            return false;
        }
    }

    // Try allocating
    for (int j = 0; j < n_resources; j++) {
        available[j] -= request[j];
        allocation[pid][j] += request[j];
        need[pid][j] -= request[j];
    }

    int safe_seq[MAX_P];
    if (bankers_algorithm(safe_seq)) {
        printf("Request GRANTED — system remains in safe state.\n");
        printf("Safe sequence: ");
        for (int i = 0; i < n_processes; i++)
            printf("P%d ", safe_seq[i]);
        printf("\n");
        return true;
    } else {
        // Rollback
        for (int j = 0; j < n_resources; j++) {
            available[j] += request[j];
            allocation[pid][j] -= request[j];
            need[pid][j] += request[j];
        }
        printf("Request DENIED — would lead to unsafe state. ROLLED BACK.\n");
        return false;
    }
}

// Deadlock detection using RAG cycle detection
void detect_deadlock() {
    printf("\n--- Deadlock Detection Mode ---\n");
    bool finish[MAX_P] = {false};
    int work[MAX_R];
    for (int j = 0; j < n_resources; j++)
        work[j] = available[j];

    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < n_processes; i++) {
            if (!finish[i]) {
                bool can_finish = true;
                for (int j = 0; j < n_resources; j++) {
                    if (need[i][j] > work[j]) {
                        can_finish = false;
                        break;
                    }
                }
                if (can_finish) {
                    for (int j = 0; j < n_resources; j++)
                        work[j] += allocation[i][j];
                    finish[i] = true;
                    changed = true;
                }
            }
        }
    }

    bool deadlock = false;
    printf("Deadlocked processes: ");
    for (int i = 0; i < n_processes; i++) {
        if (!finish[i]) {
            printf("P%d ", i);
            deadlock = true;
        }
    }
    if (!deadlock)
        printf("None — system is safe!");
    printf("\n");
}

int main() {
    n_processes = 5;
    n_resources = 3;

    // Available resources
    int avail[] = {3, 3, 2};
    for (int j = 0; j < n_resources; j++)
        available[j] = avail[j];

    // Maximum demand
    int max[][MAX_R] = {
        {7, 5, 3},
        {3, 2, 2},
        {9, 0, 2},
        {2, 2, 2},
        {4, 3, 3}
    };

    // Current allocation
    int alloc[][MAX_R] = {
        {0, 1, 0},
        {2, 0, 0},
        {3, 0, 2},
        {2, 1, 1},
        {0, 0, 2}
    };

    for (int i = 0; i < n_processes; i++)
        for (int j = 0; j < n_resources; j++) {
            maximum[i][j] = max[i][j];
            allocation[i][j] = alloc[i][j];
        }

    calculate_need();

    printf("=== DEADLOCK SIMULATOR WITH BANKER'S ALGORITHM ===\n");
    print_state();

    // Check initial safe state
    printf("\n--- Checking Initial System State ---");
    int safe_seq[MAX_P];
    if (bankers_algorithm(safe_seq)) {
        printf("System is in SAFE state.\n");
        printf("Safe sequence: ");
        for (int i = 0; i < n_processes; i++)
            printf("P%d ", safe_seq[i]);
        printf("\n");
    }

    // Test safe request
    int req1[] = {1, 0, 2};
    request_resources(1, req1);

    // Test unsafe request — this should be denied
    int req2[] = {3, 3, 0};
    request_resources(0, req2);

    // Detect deadlock
    detect_deadlock();

    return 0;
}
