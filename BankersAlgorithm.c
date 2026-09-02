#include <stdio.h>
#include <stdbool.h>

#define MAX_PROCESSES 10
#define MAX_RESOURCES 10

int n_processes, n_resources;
int available[MAX_RESOURCES];
int max_claim[MAX_PROCESSES][MAX_RESOURCES];
int allocation[MAX_PROCESSES][MAX_RESOURCES];
int need[MAX_PROCESSES][MAX_RESOURCES];

// Calculate Need = Max - Allocation
void calculateNeed() {
    for (int i = 0; i < n_processes; i++) {
        for (int j = 0; j < n_resources; j++) {
            need[i][j] = max_claim[i][j] - allocation[i][j];
        }
    }
}

// Safety Algorithm
bool isSafeState(int safeSequence[]) {
    int work[MAX_RESOURCES];
    bool finish[MAX_PROCESSES] = {false};

    for (int i = 0; i < n_resources; i++) {
        work[i] = available[i];
    }

    int count = 0;
    while (count < n_processes) {
        bool processFound = false;

        for (int p = 0; p < n_processes; p++) {
            if (!finish[p]) {
                bool canAllocate = true;
                for (int j = 0; j < n_resources; j++) {
                    if (need[p][j] > work[j]) {
                        canAllocate = false;
                        break;
                    }
                }

                if (canAllocate) {
                    for (int j = 0; j < n_resources; j++) {
                        work[j] += allocation[p][j];
                    }
                    safeSequence[count++] = p;
                    finish[p] = true;
                    processFound = true;
                }
            }
        }

        if (!processFound) {
            return false; // Unsafe state
        }
    }

    return true; // Safe state
}

// Resource-Request Algorithm
void requestResources() {
    int p, request[MAX_RESOURCES];
    int safeSequence[MAX_PROCESSES];

    printf("\nEnter Process ID making request (0 to %d): ", n_processes - 1);
    scanf("%d", &p);

    if (p < 0 || p >= n_processes) {
        printf("Invalid Process ID!\n");
        return;
    }

    printf("Enter Request vector for P%d (%d integers): ", p, n_resources);
    for (int j = 0; j < n_resources; j++) {
        scanf("%d", &request[j]);
    }

    // Step 1: Check if Request <= Need
    for (int j = 0; j < n_resources; j++) {
        if (request[j] > need[p][j]) {
            printf("Error: Process P%d has exceeded its maximum claim!\n", p);
            return;
        }
    }

    // Step 2: Check if Request <= Available
    for (int j = 0; j < n_resources; j++) {
        if (request[j] > available[j]) {
            printf("Process P%d must wait. Resources are not currently available.\n", p);
            return;
        }
    }

    // Step 3: Pretend to allocate resources
    for (int j = 0; j < n_resources; j++) {
        available[j] -= request[j];
        allocation[p][j] += request[j];
        need[p][j] -= request[j];
    }

    // Step 4: Verify safety state with trial allocation
    if (isSafeState(safeSequence)) {
        printf("\nRequest GRANTED to Process P%d.\n", p);
        printf("System remains in a SAFE state.\nSafe Sequence: ");
        for (int i = 0; i < n_processes; i++) {
            printf("P%d", safeSequence[i]);
            if (i != n_processes - 1) printf(" -> ");
        }
        printf("\n");
    } else {
        // Rollback state if unsafe
        printf("\nRequest DENIED to Process P%d. Granting request causes UNSAFE state.\n", p);
        for (int j = 0; j < n_resources; j++) {
            available[j] += request[j];
            allocation[p][j] -= request[j];
            need[p][j] += request[j];
        }
    }
}

int main() {
    int choice;
    int safeSequence[MAX_PROCESSES];

    printf("Enter total number of processes: ");
    scanf("%d", &n_processes);

    printf("Enter total number of resource types: ");
    scanf("%d", &n_resources);

    printf("\nEnter Allocation Matrix (%dx%d) [Row by Row]:\n", n_processes, n_resources);
    for (int i = 0; i < n_processes; i++) {
        printf("Process P%d Allocation: ", i);
        for (int j = 0; j < n_resources; j++) {
            scanf("%d", &allocation[i][j]);
        }
    }

    printf("\nEnter Max Matrix (%dx%d) [Row by Row]:\n", n_processes, n_resources);
    for (int i = 0; i < n_processes; i++) {
        printf("Process P%d Max: ", i);
        for (int j = 0; j < n_resources; j++) {
            scanf("%d", &max_claim[i][j]);
        }
    }

    printf("\nEnter Available Resources vector (%d integers): ", n_resources);
    for (int j = 0; j < n_resources; j++) {
        scanf("%d", &available[j]);
    }

    calculateNeed();

    while (1) {
        printf("\n=========================================\n");
        printf("1. Run Banker's Algorithm (Safety Check)\n");
        printf("2. Request Resources\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (isSafeState(safeSequence)) {
                    printf("\nSystem is in a SAFE state.\nSafe Sequence: ");
                    for (int i = 0; i < n_processes; i++) {
                        printf("P%d", safeSequence[i]);
                        if (i != n_processes - 1) printf(" -> ");
                    }
                    printf("\n");
                } else {
                    printf("\nSystem is in an UNSAFE state!\n");
                }
                break;

            case 2:
                requestResources();
                break;

            case 3:
                return 0;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}
