#include <stdio.h>

int main() {
    int blockSize[10], processSize[10];
    int blockAllocated[10];
    int i, j, numBlocks, numProcesses;
    int allocated;
    
    // Input number of blocks and their sizes
    printf("Enter number of memory blocks: ");
    scanf("%d", &numBlocks);
    printf("Enter sizes of %d blocks:\n", numBlocks);
    for(i = 0; i < numBlocks; i++) {
        scanf("%d", &blockSize[i]);
    }
    
    // Input number of processes and their sizes
    printf("Enter number of processes: ");
    scanf("%d", &numProcesses);
    printf("Enter sizes of %d processes:\n", numProcesses);
    for(i = 0; i < numProcesses; i++) {
        scanf("%d", &processSize[i]);
    }
    
    // Initialize block allocation tracker
    for(i = 0; i < numBlocks; i++) {
        blockAllocated[i] = 0;
    }
    
    // First Fit Allocation
    printf("\nProcess No.\tProcess Size\tBlock No.\n");
    for(i = 0; i < numProcesses; i++) {
        allocated = 0;
        for(j = 0; j < numBlocks; j++) {
            if(blockAllocated[j] == 0 && blockSize[j] >= processSize[i]) {
                // Allocate block j to process i
                printf("%d\t\t%d\t\t%d\n", i+1, processSize[i], j+1);
                blockSize[j] -= processSize[i]; // Reduce available size
                blockAllocated[j] = 1; // Mark block as allocated
                allocated = 1;
                break;
            }
        }
        if(!allocated) {
            printf("%d\t\t%d\t\tNot Allocated\n", i+1, processSize[i]);
        }
    }
    return 0;
}
