#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/wait.h>
#include <stdlib.h>

#define max 100

int main() {
    int filedes[2];
    int n;
    char string[max];
    char line[max];
    pid_t pid;

    printf("Enter the string for parent: ");
    fflush(stdin);
    fgets(string, sizeof(string), stdin);

    // Create pipe
    if (pipe(filedes) < 0) {
        printf("Pipe creation failed\n");
        exit(0);
    }

    // Create child process
    if ((pid = fork()) < 0) {
        printf("Fork failed\n");
        exit(0);
    }

    if (pid > 0) {
        // Parent process
        close(filedes[0]);                  // Close unused read end
        write(filedes[1], string, max);     // Write message to pipe
        printf("Message written by parent\n");
        wait(NULL);                         // Wait for child to finish
    } else {
        // Child process
        close(filedes[1]);                  // Close unused write end
        n = read(filedes[0], line, max);    // Read message from pipe
        line[n] = '\0';                     // Add string terminator
        printf("Message read by child:\n");
        printf("%s", line);
    }

    return 0;
}
//pine one

#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/wait.h>
#include <stdlib.h>

#define max 100

int main() {
    int filedes1[2], filedes2[2];
    int n1, n2;
    char string1[max], string2[max];
    char line1[max], line2[max];
    pid_t pid;

    printf("Enter the string for parent to write:\n");
    fflush(stdin);
    fgets(string1, sizeof(string1), stdin);

    printf("Enter the string for child to write:\n");
    fflush(stdin);
    fgets(string2, sizeof(string2), stdin);

    // Create two pipes
    if (pipe(filedes1) < 0 || pipe(filedes2) < 0) {
        printf("Pipe creation failed\n");
        exit(0);
    }

    // Create child process
    if ((pid = fork()) < 0) {
        printf("Fork failed\n");
        exit(0);
    }

    if (pid > 0) {
        // Parent process
        close(filedes1[0]);  // Close read end of first pipe
        close(filedes2[1]);  // Close write end of second pipe

        // Parent writes message to child
        write(filedes1[1], string1, max);
        printf("Message written by parent → child (Pipe 1)\n");

        // Parent reads message from child
        n2 = read(filedes2[0], line2, max);
        line2[n2] = '\0';
        printf("Message received by parent ← child (Pipe 2):\n");
        printf("%s", line2);

        wait(NULL); // Wait for child to finish
    } 
    else {
        // Child process
        close(filedes1[1]);  // Close write end of first pipe
        close(filedes2[0]);  // Close read end of second pipe

        // Child reads message from parent
        n1 = read(filedes1[0], line1, max);
        line1[n1] = '\0';
        printf("Message received by child ← parent (Pipe 1):\n");
        printf("%s", line1);

        // Child writes message to parent
        write(filedes2[1], string2, max);
        printf("Message written by child → parent (Pipe 2)\n");
    }

    return 0;
}
//2way commy