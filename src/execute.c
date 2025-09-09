#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_ARGS 16

// Function to execute the command
int execute(char **inp) {
    pid_t pid;
    pid_t wpid;
    int status;
    bool bg = false; // Variable to track if the process should be run in the background
    int i = 0;

    // Check if the command should be run in the background by checking if it has '&' in the argument list
    while (*(inp + i)) {
        if (!strcmp(*(inp + i), "&")) {
            bg = true;
            break;
        }
        i++;
    }

    pid = fork();
    if (pid == 0) { // Child process
        if (execvp(inp[0], inp) == -1) { // Execute the command using execvp system call
            perror("Error executing the command.\n"); // Print error message if there is an error
        }
        exit(EXIT_FAILURE); // Exit child process with failure status if the command is not executed
    } else if (pid < 0) {
        perror("Error forking the process.\n"); // Print error message if there is an error forking the process
    } else { // Parent process
        // If the command is to be run in the background, print message and return
        if (inp[1] != NULL && bg) {
            printf("Process running in the background.\n");
            return 1;
        } else {
            // Wait for child process to complete
            do {
                wpid = waitpid(pid, &status, WUNTRACED); // Wait for child process to complete or be stopped
            } while (!WIFEXITED(status) && !WIFSIGNALED(status)); // Continue waiting while the child process is not exited normally or not terminated by a signal
        }
    }
    return 0;
}

// Signal handler function to handle the interrupt signal
void signal_handler(int signal_number) {
    printf("\n");
}

/*

Name: Alex McSwiney

Student Number: 21381461

I acknowledge the University's stance on academic integrity violations and plagiarism.
I have read and comprehended the DCU Academic Integrity and Plagiarism Policy.
I accept any consequences that may result from this policy. In preparing this assignment, I have credited all sources 
of information, including facts, ideas, opinions, and viewpoints from external sources. 
Any direct quotes, or journal articles, internet sources, module texts, or any other references
are appropriately acknowledged and cited within the assignment's references section.
I accept that the material presented in this assignment is entirely my own work, except where I have referenced.
*/
