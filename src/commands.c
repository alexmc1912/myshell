#include "commands.h"
#include <dirent.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#include "execute.h"

#define MAX_LEN 256

// function calls
void commands(char ** args) {
    if (!strcmp(args[0], "cd")) {
        change_directory(args);
    } else if (!strcmp(args[0], "clr")) {
        clear_screen();
    } else if (!strcmp(args[0], "dir")) {
        directory_list(args);
    } else if (!strcmp(args[0], "echo")) {
        echo(args);
    } else if (!strcmp(args[0], "environ")) {
        environment_variables();
    } else if (!strcmp(args[0], "help")) {
        help(args);
    } else if (!strcmp(args[0], "pause")) {
        pause_shell();
    } else if (!strcmp(args[0], "quit")) {
        quit_shell(args);
    } else {
        execute(args);
    }
    return;
}

void change_directory(char ** args) {
    if (!args[1]) {
		fprintf(stdout, "%s\n", getenv("PWD")); //changes to specified directory
	}
	else if (chdir(args[1]) != 0) {
		perror("directory does not exist"); // error if directory does not exist
	}
	else {
		char c[MAX_LEN];    // displays current directory if none is provided
		getcwd(c, sizeof(c));
		setenv("PWD", c, 1);
	}
    return;
}
/*
    The cd command in C and use of chdir()
    https://stackoverflow.com/questions/56031104/the-cd-command-in-c-and-use-of-chdir

    C program in linux to find the current working directory
    https://tuxthink.blogspot.com/2012/12/c-program-in-linux-to-find-current.html
*/

void clear_screen() {
    system("clear");    // clears the screen
    return;
}

void directory_list(char **args) {
    DIR *directory;
	struct dirent *dir;

	directory = (args[1] == NULL) ? opendir(".") : opendir(args[1]);    // if no directory provided list current directory
                                                                        // otherwise prints provided directory
	if (directory) {
        int i = 0;
		while ((dir = readdir(directory)) != NULL)  // read contents of directory and print contents
			printf("%s\n", dir->d_name);
            i++;
		closedir(directory);
	} else {
        perror("directory does not exist");
    }
    return;
}
/*
    dirent.h man page
    https://pubs.opengroup.org/onlinepubs/7908799/xsh/dirent.h.html
*/

void environment_variables() {
    extern char **environ;  // stores environment variables

    for (char **env = environ; *env; ++env) {   // prints environment variables
        fprintf(stdout, "%s\n", *env);
    }
    return;
}
/*
    Linux List All Environment Variables Command
    https://www.cyberciti.biz/faq/linux-list-all-environment-variables-env-command/
*/

void echo(char ** args) {
    if (!args[1]) {
        fprintf(stdout, "Invalid Usage: echo <message>\n"); // show use of echo if no message provided
    } else {
        int i = 1;
        while (args[i]) {
            fprintf(stdout, "%s ", args[i]);    // prints full message
            ++i;
        }
        fprintf(stdout, "\n");
    }
    return;
}

void help(char ** args) {
    FILE *f;
    char c;
    char *man = getenv("MAN_README");
    printf("%s\n", man);
    
    f = fopen(man, "r");
    if (f == NULL)
    {
        printf("Cannot open file \n");
        exit(0);
    }
    c = fgetc(f);
    while (c != EOF)
    {
        printf ("%c", c);
        c = fgetc(f);
    }
    fclose(f);
    return;
}

void pause_shell() {
    fprintf(stdout, "Press enter key to continue...");  // pauses shell and wait for enter key press ('\n' entry) 
    char c = getchar();
    while (c != '\n') { c = getchar(); }
    return;
}

void quit_shell(char ** args) {
    fprintf(stdout, "Exiting shell...\n");  // quit shell
    free(args);
    exit(0);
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