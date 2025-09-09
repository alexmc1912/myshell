#ifndef FILEIO_H_
#define FILEIO_H_

#include <stdbool.h>

void check_input_output(char *line);
void file_output(char ** args, char * filename, char * symbol);
void file_input(char ** args, char * infilename, bool output, char * outfilename, char * symbol);

#endif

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