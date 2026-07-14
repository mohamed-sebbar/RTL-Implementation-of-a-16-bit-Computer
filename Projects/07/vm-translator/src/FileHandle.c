#define _DEFAULT_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include "headers/filehandler.h"

int is_directory(char *path) {
    struct stat path_stat;
    if (stat(path, &path_stat) != 0) {
        printf("ERROR");
        return -1;
    }
    return S_ISDIR(path_stat.st_mode);
}


void read_directory(char *path, char *extension, void (*process_file)(FILE *), char* placeholder) {

    DIR *dir;
    struct dirent *ent;
    char filename[1024];
    // /home/gupatik/Desktop/nand2tetris/projects/07/VMtranslator/FibonacciElement/FibonacciSeries


    if ((dir = opendir(path)) == NULL) {
        printf("Error: could not open directory %s\n", path);
        return;
    }

    while ((ent = readdir(dir)) != NULL) {    
                
        if (ent->d_type == DT_REG && strstr(ent->d_name, extension) != NULL) {

            sprintf(filename, "%s/%s", path, ent->d_name);
            // printf("filein: %s\n", filename);

            strcpy(placeholder, ent->d_name);
            placeholder = strtok(placeholder, ".");

            FILE *filein = fopen(filename, "r");
            if (filein == NULL) exit(1);

            // printf("filein: %s\n", filename);
            process_file(filein);
        }
    }
        
    closedir(dir);
}




char *get_dirname(char* path) {
    char* delim = "/";
    char* token;
    char* last_token;
    char* dirname;

    token = strtok(path, delim);
    last_token = token;

    while (token != NULL) {
        last_token = token;
        token = strtok(NULL, delim);
    }

    dirname = malloc(strlen(last_token) + 1);
    strcpy(dirname, last_token);

    return dirname;
}


char *file_func(char *filename, char *delimiter, int length, char *placeholders){

    char *filename_copy = (char*) calloc(length, sizeof(char));

    if (filename_copy == NULL) {
        fprintf(stderr, "Fatal: failed to allocate %zu bytes.\n", sizeof(char)*length);
        abort();
    }

    strcpy(filename_copy, filename);

    char *placeholder = (char*) calloc(length, sizeof(char));

    if (placeholder == NULL) {
        fprintf(stderr, "Fatal: failed to allocate %zu bytes.\n", sizeof(char)*length);
        abort();
    }
    
    placeholder = strtok(filename_copy, delimiter);

    strcpy(placeholders, placeholder);
    
    char *extension = strtok(NULL, delimiter);

    if(strcmp(extension, "vm") != 0) {printf("ERROR! \nPlease note .vm files are the only ones being accepted.\n"); exit(1);}

    return strcat(placeholder, ".asm");
}
