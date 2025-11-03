#include <stdio.h>

int main() {
    int frames, pages[50], temp[50];
    int i, j, k, pageFaults = 0, pageHits = 0;
    int totalPages, pos = 0, isHit;
    
    // Input number of pages
    printf("Enter total number of pages: ");
    scanf("%d", &totalPages);
    
    printf("Enter the page reference string:\n");
    for(i = 0; i < totalPages; i++) {
        scanf("%d", &pages[i]);
    }
    
    // Input number of frames
    printf("Enter number of frames: ");
    scanf("%d", &frames);
    
    for(i = 0; i < frames; i++) {
        temp[i] = -1; // Initialize all frames to -1
    }
    
    printf("\nPage\tFrames\t\tHit/Miss\n");
    
    for(i = 0; i < totalPages; i++) {
        isHit = 0;
        
        // Check if page is already in frame (Hit)
        for(j = 0; j < frames; j++) {
            if(temp[j] == pages[i]) {
                isHit = 1;
                pageHits++;
                break;
            }
        }
        
        if(!isHit) {
            temp[pos] = pages[i]; // Replace the oldest page (FIFO)
            pos = (pos + 1) % frames;
            pageFaults++;
        }
        
        printf("%d\t", pages[i]);
        for(k = 0; k < frames; k++) {
            if(temp[k] != -1)
                printf("%d ", temp[k]);
            else
                printf("- ");
        }
        
        if(isHit)
            printf("\t\tHit\n");
        else
            printf("\t\tMiss\n");
    }
    
    printf("\nTotal Page Faults: %d\n", pageFaults);
    printf("Total Page Hits: %d\n", pageHits);
    
    return 0;
}
