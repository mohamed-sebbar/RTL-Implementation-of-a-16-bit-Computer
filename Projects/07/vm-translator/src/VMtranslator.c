/*
 * Hack Virtual Machine Translator
 * nand2tetris Projects 7 & 8
 *
 * Author: Mohamed Sebbar
 * Year: 2023
 *
 * A modular VM-to-Hack assembly translator implemented in C.
 * The translator converts stack-based virtual machine instructions
 * into Hack assembly while supporting memory access, arithmetic and
 * logical operations, branching, functions, calls, returns, and bootstrap code.
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/parserlib.h"
#include "headers/syntaxlib.h"
#include "headers/filehandler.h"

void my_code_block();


FILE *filein, *fileout;

char delimiter[2] = ".";
char del[2] = " ";
char ext[4] = "vm";

char filename[255];
char filename_cp[255];
char placeholding[20];
char *instruction;
char **instr_parts;

int length;
int num = 3;
int EQ=0, LT=0, GT=0, CLL=0;


int main(int argc, char const *argv[])
{
    if (argc == 2)
    {
        strcpy(filename, argv[1]);
    }
    else exit(1);
    
    // printf("ENTER your file name: (make sure it hase .vm extension)\n");
    // scanf("%s", filename);
    length = strlen(filename);
    filename[length] = '\0';
    instruction = calloc(82, sizeof(char));

    // fileout = fopen(filename, "w");
    // if (fileout == NULL) exit(1);

    if (is_directory(filename) == 1)
    {
        strcpy(filename_cp, filename);
        filename_cp[length] = '\0';

        char *dirname = get_dirname(filename_cp);

        char compl_dir[30];
        strcpy(compl_dir, strcat(dirname, ".asm"));

        fileout = fopen(compl_dir, "w");
        if (fileout == NULL) exit(1);

        Bootstrap(fileout);

        read_directory(filename, ext, my_code_block, placeholding);
        // printf("placeholding: %s", placeholding);
        free(dirname);
    }
    else if (is_directory(filename) == 0)
    {
        char file_res[30];
        strcpy(file_res, file_func(filename, delimiter, length, placeholding));
    
        //Entry file:
        filein = fopen(filename, "r");
        if (filein == NULL) exit(1);

        //Output file:
        fileout = fopen(file_res, "w");
        if (fileout == NULL) exit(1);
        
        Bootstrap(fileout);

        my_code_block(filein);
    }
    free(instruction);
    return 0;
}


void my_code_block(FILE *file_input){

    while (fgets(instruction, 82, file_input))
    {
        int len = strlen(instruction);

        // Replacing the new line with the null character
        // This is a tip to avoid any headache here on.
        if( instruction[len-1] == '\n' ) {instruction[len-2] = '\0';}

        if (len-1 != 0)
        {
            instr_parts = dalloc(3, 10);
            for (int i = 0; i < 3; i++)
            {
                if (split_func(instruction, del, len)[i] != NULL)
                {
                    memcpy(instr_parts[i], split_func(instruction, del, len)[i], 10);
                    // printf("instruction part %d: %s\n", i+1, instr_parts[i]);
                }
            }
            realise_func(instruction, instr_parts, fileout, placeholding, &EQ, &LT, &GT, &CLL);
            
            dfree(instr_parts);
        }
    }
}

