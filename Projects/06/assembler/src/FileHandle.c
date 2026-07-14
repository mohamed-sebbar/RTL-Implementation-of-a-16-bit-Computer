#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/filehandler.h"


char *file_func(char *filename, char *delimiter, int length){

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
    char *extension = strtok(NULL, delimiter);

    if(strcmp(extension, "asm") != 0) {printf("ERROR! \nPlease note .asm files are the only ones being accepted.\n"); exit(1);}

    return strcat(placeholder, ".hack");
}
