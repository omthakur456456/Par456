#include <stdio.h>
#include <stdbool.h>
#define MAX_P 10    // maximum number of processes
#define MAX_R 10    // maximum number of resource types

int n, m;    // n = processes, m = resources
int Max[MAX_P][MAX_R];
int Allocation[MAX_P][MAX_R];
int Need[MAX_P][MAX_R];
int Available[MAX_R];

/* --- utility --- */
void calc_need(void) {
    int i, j;
    
    for (i = 0; i < n; ++i)
        for (j = 0; j < m; ++j)
            Need[i][j] = Max[i][j] - Allocation[i][j];
}

void print_state(void) {
    int i, j;
    
    puts("\nCurrent State:");
    puts("Process | Allocation | Max | Need ");
    puts("---");
    for (i = 0; i < n; ++i) {
        printf("P%-6d ", i);
        for (j = 0; j < m; ++j) printf("%3d", Allocation[i][j]);
        printf("    ");
        for (j = 0; j < m; ++j) printf("%3d", Max[i][j]);
        printf("    ");
        for (j = 0; j < m; ++j) printf("%3d", Need[i][j]);
        putchar('\n');
    }
    printf("Available:");
    for (j = 0; j < m; ++j) printf("%3d", Available[j]);
    puts("\n");
}

/* --- safety algorithm --- */
bool is_safe(int safe_seq[MAX_P]) {
    int work[MAX_R];
    bool finish[MAX_P] = {false};
    int i, j;
    int count = 0;
    bool found, can_run;
    
    for (j = 0; j < m; ++j) work[j] = Available[j];
    
    while (count < n) {
        found = false;
        for (i = 0; i < n; ++i) {
            if (!finish[i]) {
                can_run = true;
                for (j = 0; j < m; ++j)
                    if (Need[i][j] > work[j]) { 
                        can_run = false;
                        break; 
                    }
                if (can_run) {
                    for (j = 0; j < m; ++j) 
                        work[j] += Allocation[i][j];
                    safe_seq[count++] = i;
                    finish[i] = true;
                    found = true;
                }
            }
        }
        if (!found) return false; // no suitable process found ? unsafe
    }
    return true;
}

/* --- resource-request algorithm --- */
bool request_resources(int p, int req[]) {
    int j;
    int seq[MAX_P];
    bool safe;
    
    /* Step-1: request = need ? */
    for (j = 0; j < m; ++j)
        if (req[j] > Need[p][j]) return false;
    
    /* Step-2: request = available ? */
    for (j = 0; j < m; ++j)
        if (req[j] > Available[j]) return false; // must wait
    
    /* Step-3: pretend to allocate */
    for (j = 0; j < m; ++j) {
        Available[j] -= req[j];
        Allocation[p][j] += req[j];
        Need[p][j] -= req[j];
    }
    
    safe = is_safe(seq);
    
    if (!safe) { // rollback
        for (j = 0; j < m; ++j) {
            Available[j] += req[j];
            Allocation[p][j] -= req[j];
            Need[p][j] += req[j];
        }
    }
    return safe;
}

/* --- main driver --- */
int main(void) {
    int ch, p, j;
    int i;
    int seq[MAX_P];
    int req[MAX_R];
    
    printf("Enter number of processes (=%d): ", MAX_P); scanf("%d",&n);
    printf("Enter number of resource types (=%d): ", MAX_R); scanf("%d", &m);
    
    puts("\nEnter Allocation matrix:");
    for (i = 0; i < n; ++i)
        for (j = 0; j < m; ++j)
            scanf("%d", &Allocation[i][j]);
    
    puts("Enter Max matrix:");
    for (i = 0; i < n; ++i)
        for (j = 0; j < m; ++j)
            scanf("%d", &Max[i][j]);
    
    puts("Enter Available vector:");
    for (j = 0; j < m; ++j) scanf("%d", &Available[j]);
    
    calc_need();
    
    while (1) {
        printf("\nMenu:\n"
               "1. Display State & Check Safety\n"
               "2. Make a Resource Request\n"
               "0. Exit\nChoice: ");
        scanf("%d", &ch);
        
        if (ch == 0) break;
        
        if (ch == 1) {
            print_state();
            if (is_safe(seq)) {
                printf("System is in a SAFE state.\nSafe sequence: ");
                for (i = 0; i < n; ++i) 
                    printf("P%d%s", seq[i], (i==n-1?"\n":" ? "));
            } else {
                puts("System is in an UNSAFE state!");
            }
        }
        else if (ch == 2) {
            printf("Requesting process number (0-%d): ", n-1); scanf("%d", &p);
            printf("Enter request vector of size %d: ", m);
            for (j = 0; j < m; ++j) scanf("%d", &req[j]);
            
            if (request_resources(p, req)) {
                puts("\nRequest GRANTED. New state:");
            } else {
                puts("\nRequest DENIED (would lead to unsafe state).");
            }
            print_state();
        }
    }
    return 0;
}
