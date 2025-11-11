#include <stdio.h>
#include <stdbool.h>

int main() {
    int n, m;

    printf("Enter the number of processes\n");
    scanf("%d", &n);

    printf("Enter the number of resource types\n");
    scanf("%d", &m);

    int available[m], max[n][m], allocation[n][m], need[n][m];

    // Input available resources
    for (int i = 0; i < m; i++) {
        printf("available[%d] = ", i);
        scanf("%d", &available[i]);
    }

    // Input maximum resources for each process
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("max[%d][%d] = ", i, j);
            scanf("%d", &max[i][j]);
        }
    }

    // Input allocated resources for each process
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("allocation[%d][%d] = ", i, j);
            scanf("%d", &allocation[i][j]);
        }
    }

    // Calculate the need matrix
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            need[i][j] = max[i][j] - allocation[i][j];
        }
    }

    int work[m];
    for (int j = 0; j < m; j++) {
        work[j] = available[j];
    }

    int finish[n];
    for (int i = 0; i < n; i++) {
        finish[i] = 0;
    }

    int safeSeq[n], count = 0;
    bool found;

    // Safety algorithm
    while (count < n) {
        found = false;

        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int j;
                for (j = 0; j < m; j++) {
                    if (need[i][j] > work[j])
                        break;
                }

                if (j == m) {
                    for (int k = 0; k < m; k++)
                        work[k] += allocation[i][k];

                    safeSeq[count++] = i;
                    finish[i] = 1;
                    found = true;
                }
            }
        }

        if (!found) {
            printf("System is NOT in a safe state.\n");
            return 0;
        }
    }

    printf("System is in a SAFE state.\nSafe sequence: ");
    for (int i = 0; i < n; i++) {
        printf("P%d ", safeSeq[i]);
    }

    printf("\n");
    return 0;
}
//bankers

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to clear leftover characters in the input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Function to check if system is in a safe state
void BankerssafeSequence(int r, int c, bool pFinish[], int need[][c], int avl[], int alloc[][c]) {
    int processCount = 0;
    int k = 0;
    bool temp, process;
    int safeorder[r];

    while (processCount < r) {
        process = false;

        for (int i = 0; i < r; i++) {
            if (pFinish[i]) // Skip if already finished
                continue;

            temp = true;
            for (int j = 0; j < c; j++) {
                if (need[i][j] > avl[j]) {
                    temp = false;
                    break;
                }
            }

            if (!temp)
                continue;

            // Process can safely execute
            for (int j = 0; j < c; j++)
                avl[j] += alloc[i][j]; // Release resources

            pFinish[i] = true;
            safeorder[k++] = i;
            processCount++;
            process = true;
        }

        // No process could execute → deadlock
        if (!process) {
            printf("\nDeadlock occurred. System is in UNSAFE state.\n");
            return;
        }
    }

    // Print safe sequence
    printf("\nSystem is in a SAFE state.\n");
    printf("Safe Sequence: ");
    for (int i = 0; i < r; i++)
        printf("P%d ", safeorder[i]);

    // Print final available resources
    printf("\n\nFinal Available Resources: ");
    for (int i = 0; i < c; i++)
        printf("%d ", avl[i]);
    printf("\n");
}

// Function to handle resource requests from user
void ResourcesRequest(int r, int c, int avl[], bool pFinish[], int need[][c], int alloc[][c]) {
    clearInputBuffer();
    char ch;

    printf("\n\nDo you want to request additional resources? (y/n): ");
    scanf("%c", &ch);

    if (ch == 'y' || ch == 'Y') {
        int p;
        printf("\nEnter process number (0 to %d): ", r - 1);
        scanf("%d", &p);

        int addResources[c];
        printf("Enter number of resources to request for each type:\n");
        for (int i = 0; i < c; i++) {
            printf("Resource %d: ", i);
            scanf("%d", &addResources[i]);
        }

        // Check if request <= need
        for (int i = 0; i < c; i++) {
            if (addResources[i] > need[p][i]) {
                printf("\nRequested resources exceed process need.\n");
                return;
            }
        }

        // Check if request <= available
        for (int i = 0; i < c; i++) {
            if (addResources[i] > avl[i]) {
                printf("\nRequested resources exceed available resources.\n");
                return;
            }
        }

        // Grant the request (simulate)
        for (int i = 0; i < c; i++) {
            alloc[p][i] += addResources[i];
            avl[i] -= addResources[i];
            need[p][i] -= addResources[i];
        }

        printf("\nRequest granted temporarily. Checking safety...\n");
        BankerssafeSequence(r, c, pFinish, need, avl, alloc);
    }
}

// Main function
int main() {
    char again;

    do {
        int r, c;

        printf("\n===== BANKER'S ALGORITHM =====\n");
        printf("Enter number of processes: ");
        scanf("%d", &r);

        printf("Enter number of resource types: ");
        scanf("%d", &c);

        int max[r][c], alloc[r][c], need[r][c];
        int avl[c], avlCopy[c];
        bool pFinish[r];

        // Input max matrix
        printf("\nEnter the MAX matrix (maximum demand of each process):\n");
        for (int i = 0; i < r; i++) {
            printf("Process P%d: ", i);
            for (int j = 0; j < c; j++)
                scanf("%d", &max[i][j]);
        }

        // Input allocation matrix
        printf("\nEnter the ALLOCATION matrix (current allocation for each process):\n");
        for (int i = 0; i < r; i++) {
            printf("Process P%d: ", i);
            for (int j = 0; j < c; j++)
                scanf("%d", &alloc[i][j]);
        }

        // Input available resources
        printf("\nEnter AVAILABLE resources for each type:\n");
        for (int i = 0; i < c; i++) {
            printf("Resource %d: ", i);
            scanf("%d", &avl[i]);
        }

        // Backup available
        for (int i = 0; i < c; i++)
            avlCopy[i] = avl[i];

        // Initialize process finish flags
        for (int i = 0; i < r; i++)
            pFinish[i] = false;

        // Compute Need matrix = Max - Alloc
        for (int i = 0; i < r; i++)
            for (int j = 0; j < c; j++)
                need[i][j] = max[i][j] - alloc[i][j];

        // Display Need matrix
        printf("\nNEED Matrix:\n");
        for (int i = 0; i < r; i++) {
            printf("P%d: ", i);
            for (int j = 0; j < c; j++)
                printf("%d ", need[i][j]);
            printf("\n");
        }

        // Run safety check
        BankerssafeSequence(r, c, pFinish, need, avl, alloc);

        // Reset data for next check
        for (int i = 0; i < c; i++)
            avl[i] = avlCopy[i];
        for (int i = 0; i < r; i++)
            pFinish[i] = false;

        // Handle optional resource request
        ResourcesRequest(r, c, avl, pFinish, need, alloc);

        clearInputBuffer();

        printf("\n\nDo you want to run again? (y/n): ");
        scanf("%c", &again);

    } while (again == 'y' || again == 'Y');

    printf("\nProgram terminated.\n");
    return 0;
}
//resource request