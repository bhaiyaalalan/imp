#include <stdio.h>

int main() {
    int n_pages, n_frames;
    int page_fault = 0, front = 0;

    // Input number of pages and frames
    printf("Enter the number of pages: ");
    scanf("%d", &n_pages);

    printf("Enter the number of frames: ");
    scanf("%d", &n_frames);

    int pages[n_pages];

    // Input the page reference string
    printf("Enter the page reference string:\n");
    for (int i = 0; i < n_pages; i++) {
        scanf("%d", &pages[i]);
    }

    int frames[n_frames];

    // Initialize all frames to -1 (empty)
    for (int i = 0; i < n_frames; i++) {
        frames[i] = -1;
    }

    printf("\nPage Frame Structure:\n");

    // Traverse each page in the reference string
    for (int i = 0; i < n_pages; i++) {
        int found = 0;

        // Check if the page is already in one of the frames (hit)
        for (int j = 0; j < n_frames; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        // If the page is not found (miss), replace using FIFO
        if (found == 0) {
            frames[front] = pages[i];         // Replace the oldest page
            front = (front + 1) % n_frames;   // Move to the next frame (circular)
            page_fault++;
        }

        // Print the current status of frames
        printf("%d\t", pages[i]);
        for (int k = 0; k < n_frames; k++) {
            if (frames[k] != -1) {
                printf("%d ", frames[k]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }

    // Final page fault count
    printf("\nTotal Page Faults = %d\n", page_fault);

    return 0;
}
//fifo


#include <stdio.h>

int main() {
    int n_pages, n_frames;
    int page_fault = 0;

    // Input number of pages and frames
    printf("Enter the number of pages: ");
    scanf("%d", &n_pages);

    printf("Enter the number of frames: ");
    scanf("%d", &n_frames);

    int pages[n_pages];

    // Input the page reference string
    printf("Enter the page reference string:\n");
    for (int i = 0; i < n_pages; i++) {
        scanf("%d", &pages[i]);
    }

    int frames[n_frames];
    int last_used[n_frames];  // To track the last used time of each page in the frame

    // Initialize frames and usage time
    for (int i = 0; i < n_frames; i++) {
        frames[i] = -1;
        last_used[i] = -1;
    }

    printf("\nPage Frame Structure:\n");

    // Traverse each page in the reference string
    for (int i = 0; i < n_pages; i++) {
        int found = 0;

        // Check if the page is already in memory (hit)
        for (int j = 0; j < n_frames; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                last_used[j] = i;  // Update last used time
                break;
            }
        }

        // If the page is not found (miss)
        if (found == 0) {
            int replace_index = -1;

            // Step 1: Check if there is an empty frame
            for (int j = 0; j < n_frames; j++) {
                if (frames[j] == -1) {
                    replace_index = j;
                    break;
                }
            }

            // Step 2: If no empty frame, find least recently used page
            if (replace_index == -1) {
                int lru_time = last_used[0];
                replace_index = 0;

                for (int j = 1; j < n_frames; j++) {
                    if (last_used[j] < lru_time) {
                        lru_time = last_used[j];
                        replace_index = j;
                    }
                }
            }

            // Step 3: Replace page
            frames[replace_index] = pages[i];
            last_used[replace_index] = i;
            page_fault++;
        }

        // Print the current frame contents
        printf("%d\t", pages[i]);
        for (int k = 0; k < n_frames; k++) {
            if (frames[k] != -1) {
                printf("%d ", frames[k]);
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }

    printf("\nTotal Page Faults = %d\n", page_fault);
    return 0;
}
//LRU