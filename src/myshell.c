#include <signal.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "commands.h"
#include "execute.h"
#include "fileio.h"
#include "input.h"

#define MAX_LEN 128

int main(int argc, char* argv[]) {
    char* pwd;
    char *line;

    char pathShell[MAX_LEN];
    getcwd(pathShell, sizeof(pathShell));
    setenv("SHELL_ROOT", pathShell, 1);
    setenv("MAN_README", strcat(pathShell, "/../manual/readme"), 1);

    signal(SIGINT, signal_handler);
    if (argc > 1) {
        read_file(argv[1]); // take input from file
    } else {
        while (true) {
            pwd = getenv("PWD");
            fprintf(stdout, "~%s$ ", pwd);  // display current directory
            line = read_input();     // take input from command line
            if (*line == '\n') { continue; }
            check_input_output(line);
        }
    }
    free(pwd);
    free(line);
    return 0;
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