#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void FCFS(int requests[], int n, int head) {
    int seek = 0;
    int i;
    
    printf("\nFCFS Disk Scheduling:\nOrder: ");
    for (i = 0; i < n; i++) {
        printf("%d ", requests[i]);
        seek += abs(requests[i] - head);
        head = requests[i];
    }
    printf("\nTotal Seek Time: %d\n", seek);
}

void SSTF(int requests[], int n, int head) {
    int seek = 0, completed = 0;
    int visited[100] = {0};
    int i, min, index;
    
    printf("\nSSTF Disk Scheduling:\nOrder: ");
    while (completed < n) {
        min = 10000;
        index = -1;
        
        for (i = 0; i < n; i++) {
            if (!visited[i] && abs(requests[i] - head) < min) {
                min = abs(requests[i] - head);
                index = i;
            }
        }
        
        visited[index] = 1;
        printf("%d ", requests[index]);
        seek += abs(requests[index] - head);
        head = requests[index];
        completed++;
    }
    
    printf("\nTotal Seek Time: %d\n", seek);
}

void SCAN(int requests[], int n, int head, int disk_size) {
    int seek = 0;
    int temp[100], index = 0;
    int i, j, t;
    
    // Separate and sort
    for (i = 0; i < n; i++)
        temp[i] = requests[i];
    temp[n++] = 0;
    temp[n++] = disk_size - 1;
    
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (temp[i] > temp[j]) {
                t = temp[i];
                temp[i] = temp[j];
                temp[j] = t;
            }
        }
    }
    
    // Find starting index
    for (i = 0; i < n; i++) {
        if (temp[i] >= head) {
            index = i;
            break;
        }
    }
    
    printf("\nSCAN Disk Scheduling (Head moving right then left):\nOrder: ");
    for (i = index; i < n; i++) {
        printf("%d ", temp[i]);
        seek += abs(temp[i] - head);
        head = temp[i];
    }
    for (i = index - 1; i >= 0; i--) {
        printf("%d ", temp[i]);
        seek += abs(temp[i] - head);
        head = temp[i];
    }
    
    printf("\nTotal Seek Time: %d\n", seek);
}

int main() {
    int requests[100], n, head, choice, disk_size;
    int i;
    
    printf("Enter number of disk requests: ");
    scanf("%d", &n);
    
    printf("Enter the request sequence:\n");
    for (i = 0; i < n; i++)
        scanf("%d", &requests[i]);
    
    printf("Enter initial head position: ");
    scanf("%d", &head);
    
    printf("Enter total disk size (e.g., 200): ");
    scanf("%d", &disk_size);
    
    do {
        printf("\nDisk Scheduling Algorithms:\n");
        printf("1. FCFS\n2. SSTF\n3. SCAN\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                FCFS(requests, n, head);
                break;
            case 2:
                SSTF(requests, n, head);
                break;
            case 3:
                SCAN(requests, n, head, disk_size);
                break;
            case 4:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}
