#include <stdio.h>
#ifndef FILEHANDLER_H_INCLUDED
#define FILEHANDLER_H_INCLUDED

char *file_func(char *filename, char *delimiter, int length, char *placeholder);
int is_directory(char* path);
void read_directory(char *path, char *extension, void (*process_file)(FILE *), char* placeholder);
char *get_dirname(char* path);

#endif