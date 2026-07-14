#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/parserlib.h"


char **split_func(char *command, char *delimiter, int length){

    char command_copy[82];
    
    strcpy(command_copy, command);

    char **placeholder;
    placeholder = dalloc(3, 12);

    placeholder[0] = strtok(command_copy, delimiter);

    for (int i = 1; i < 3; i++) 
        placeholder[i] = strtok(NULL, delimiter);
    
    return placeholder;
}


char **dalloc(int num, int length){
    
    char **Arr;

    Arr = malloc(num* sizeof(char*));

    if (Arr)
        for (int i = 0; i < num; i++)
            Arr[i] = malloc(length* sizeof(char));

    else if (Arr == NULL) {
        fprintf(stderr, "Fatal: failed to allocate %zu bytes.\n", sizeof(char)*(length));
        abort();
    }
    return Arr;
}

void dfree(char **Arr){
    
    if (Arr)
        for (int i = 0; i < 3; i++)
            if(Arr[i] != NULL)
                free(Arr[i]);
    free(Arr);
}
