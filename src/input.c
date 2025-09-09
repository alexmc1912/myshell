#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "commands.h"

#define MAX_ARGS 16
#define SEPARATORS " \t\n"

char* read_input() {
    char *input = NULL;
    size_t buflen = 0;
    getline(&input, &buflen, stdin); // takes line input
    return input;
}
/*
    Coding your own Shell in C
    https://medium.com/@santiagobedoa/coding-a-shell-using-c-1ea939f10e7e
*/

char** split_input(char *input) {
    int length = 0;
    int capacity = MAX_ARGS;
    char **args = malloc(capacity * sizeof(char*)); // array of arguments

    char *arg = strtok(input, SEPARATORS); // splits input into arguments

    while (arg != NULL) {
        args[length] = arg; // adds argument to array
        length++;   // increases size of arguments array to accomodate more arguments

        if (length >= capacity) {   // checks if number of arguments is less than max arguments and reallocates memory accordingly
            capacity = (int) (capacity * 1.5);
            args = realloc(args, capacity * sizeof(char*));
        }

        arg = strtok(NULL, SEPARATORS);
    }

    args[length] = NULL;
    free(arg);
    return args;
}
/*
    Coding your own Shell in C
    https://medium.com/@santiagobedoa/coding-a-shell-using-c-1ea939f10e7e
*/

void read_file(char *filename) {
    FILE *file = NULL;
    file = fopen(filename, "r");    // open file

    char *line = calloc(MAX_ARGS, sizeof(char*));
    while (file && line && fgets(line, MAX_ARGS * sizeof(char*), file)) { // reads each line
        char ** args = split_input(line);                                 // splits them into arguments
        commands(args);                    //runs each command
        free(args);
    }
    free(line);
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