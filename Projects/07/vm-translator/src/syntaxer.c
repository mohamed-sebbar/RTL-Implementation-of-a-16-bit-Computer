#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "headers/syntaxlib.h"


void realise_func(char *command, char **d_Arr, FILE *file, char* filename, int *EQ_count, int *LT_count, int *GT_count, int *CLL_count){

    if (strcmp(d_Arr[0], "push") == 0)
    { 
        if (strcmp(d_Arr[1], "constant") == 0)
            push_const(command, d_Arr, file);
        else if (strcmp(d_Arr[1], "static") == 0)
            push_static(command, d_Arr, file, filename);
        else if (strcmp(d_Arr[1], "temp") == 0)
            push_temp(command, d_Arr, file);
        else if (strcmp(d_Arr[1], "pointer") == 0)
            push_pointer(command, d_Arr, file);
        else
            push(command, d_Arr, file);
    }     
    else if (strcmp(d_Arr[0], "pop") == 0)
    {
        if (strcmp(d_Arr[1], "static") == 0)
            pop_static(command, d_Arr, file, filename);
        else if (strcmp(d_Arr[1], "temp") == 0)
            pop_temp(command, d_Arr, file);
        else if (strcmp(d_Arr[1], "pointer") == 0)
            pop_pointer(command, d_Arr, file);
        else
            pop(command, d_Arr, file);
    }

    else if (strcmp(d_Arr[0], "add") == 0)
        add(command, d_Arr, file);
    else if (strcmp(d_Arr[0], "sub") == 0)
        sub(command, d_Arr, file);
    else if (strcmp(d_Arr[0], "neg") == 0)
        neg(command, d_Arr, file);

    else if (strcmp(d_Arr[0], "and") == 0)
        and(command, d_Arr, file);
    else if (strcmp(d_Arr[0], "or") == 0)
        not(command, d_Arr, file);
    else if (strcmp(d_Arr[0], "not") == 0)
        not(command, d_Arr, file);

    else if (strcmp(d_Arr[0], "eq") == 0)
        eq(command, d_Arr, file, EQ_count); 
    else if (strcmp(d_Arr[0], "gt") == 0)
        gt(command, d_Arr, file, GT_count);
    else if (strcmp(d_Arr[0], "lt") == 0)
        lt(command, d_Arr, file, LT_count);

    else if (strcmp(d_Arr[0], "label") == 0)
        lable(command, d_Arr, file);
    else if (strcmp(d_Arr[0], "goto") == 0)
        goto_lbl(command, d_Arr, file);
    else if (strcmp(d_Arr[0], "if-goto") == 0)
        if_goto(command, d_Arr, file);

    else if (strcmp(d_Arr[0], "call") == 0)
        call(command, d_Arr, file, CLL_count, filename);
    else if (strcmp(d_Arr[0], "function") == 0)
        function(command, d_Arr, file);
    else if (strcmp(d_Arr[0], "return") == 0)
        vm_return(command, d_Arr, file);
}




void push_const(char *command, char **d_Arr, FILE *file){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char num[5];
    strcpy(num, d_Arr[2]);
    
    fputs("@", file);
    fputs(num, file);
    fputs("\n", file);
    fputs("D=A\n", file);
    fputs("@SP\n", file);
    fputs("AM=M+1\n", file);
    fputs("A=A-1\n", file);
    fputs("M=D\n", file);
}



void push_static(char *command, char **d_Arr, FILE *file, char* filename){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char segp[15];
    strcpy(segp, filename);
    strcat(segp, ".");
    strcat(segp, d_Arr[2]);
    
    fputs("@", file);
    fputs(segp, file);
    fputs("\n", file);
    fputs("D=M\n", file);
    fputs("@SP\n", file);
    fputs("AM=M+1\n", file);
    fputs("A=A-1\n", file);
    fputs("M=D\n", file);
}

void pop_static(char *command, char **d_Arr, FILE *file, char* filename){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char segp[15];
    strcpy(segp, filename);
    strcat(segp, ".");
    strcat(segp, d_Arr[2]);
    
    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);
    fputs("@", file);
    fputs(segp, file);
    fputs("\n", file);
    fputs("M=D\n", file);
}



void push_temp(char *command, char **d_Arr, FILE *file){

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char segp[10];
    int num = 5 + atoi(d_Arr[2]);
    char s_num[5];
    sprintf(s_num, "%d", num);
    strcpy(segp, s_num);

    fputs("@", file);
    fputs(segp, file);
    fputs("\n", file);
    fputs("D=M\n", file);
    fputs("@SP\n", file);
    fputs("AM=M+1\n", file);
    fputs("A=A-1\n", file);
    fputs("M=D\n", file);
}

void pop_temp(char *command, char **d_Arr, FILE *file){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char segp[10];
    int num = 5 + atoi(d_Arr[2]);
    char s_num[5];
    sprintf(s_num, "%d", num);
    strcpy(segp, s_num);
    
    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);
    fputs("@", file);
    fputs(segp, file);
    fputs("\n", file);
    fputs("M=D\n", file);
}



void push_pointer(char *command, char **d_Arr, FILE *file){

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char segp[10];
    if(strcmp(d_Arr[2], "0") == 0)
        strcpy(segp, "THIS");
    else if(strcmp(d_Arr[2], "1") == 0)
        strcpy(segp, "THAT");

    fputs("@", file);
    fputs(segp, file);
    fputs("\n", file);
    fputs("D=M\n", file);

    fputs("@SP\n", file);
    fputs("AM=M+1\n", file);
    fputs("A=A-1\n", file);
    fputs("M=D\n", file);
}

void pop_pointer(char *command, char **d_Arr, FILE *file){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char segp[10];
    if(strcmp(d_Arr[2], "0") == 0)
        strcpy(segp, "THIS");
    else if(strcmp(d_Arr[2], "1") == 0)
        strcpy(segp, "THAT");
    
    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("@", file);
    fputs(segp, file);
    fputs("\n", file);
    fputs("M=D\n", file);
}



void push(char *command, char **d_Arr, FILE *file){

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char num[5];
    strcpy(num, d_Arr[2]);

    char segp[10];
    if(strcmp(d_Arr[1], "local") == 0)
        strcpy(segp, "LCL");
    else if(strcmp(d_Arr[1], "argument") == 0)
        strcpy(segp, "ARG");
    else if(strcmp(d_Arr[1], "this") == 0)
        strcpy(segp, "THIS");
    else if(strcmp(d_Arr[1], "that") == 0)
        strcpy(segp, "THAT");

    fputs("@", file);
    fputs(num, file);
    fputs("\n", file);
    fputs("D=A\n", file);

    fputs("@", file);
    fputs(segp, file);
    fputs("\n", file);
    fputs("A=M+D\n", file);
    fputs("D=M\n", file);

    fputs("@SP\n", file);
    fputs("AM=M+1\n", file);
    fputs("A=A-1\n", file);
    fputs("M=D\n", file);
}

void pop(char *command, char **d_Arr, FILE *file){

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    char num[5];
    strcpy(num, d_Arr[2]);

    char segp[10];
    if(strcmp(d_Arr[1], "local") == 0)
        strcpy(segp, "LCL");
    else if(strcmp(d_Arr[1], "argument") == 0)
        strcpy(segp, "ARG");
    else if(strcmp(d_Arr[1], "this") == 0)
        strcpy(segp, "THIS");
    else if(strcmp(d_Arr[1], "that") == 0)
        strcpy(segp, "THAT");
    

    fputs("@", file);
    fputs(num, file);
    fputs("\n", file);
    fputs("D=A\n", file);
    fputs("@", file);
    fputs(segp, file);
    fputs("\n", file);
    fputs("D=M+D\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M+D\n", file);

    fputs("A=D-M\n", file);
    fputs("M=D-A\n", file);
}



void add(char *command, char **d_Arr, FILE *file){
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("A=A-1\n", file);
    fputs("M=M+D\n", file);
}

void sub(char *command, char **d_Arr, FILE *file){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("A=A-1\n", file);
    fputs("M=M-D\n", file);
}

void neg(char *command, char **d_Arr, FILE *file){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("M=-M\n", file);
}



void not(char *command, char **d_Arr, FILE *file){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("M=!M\n", file);
}

void and(char *command, char **d_Arr, FILE *file){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("A=A-1\n", file);
    fputs("M=M&D\n", file);
}

void or(char *command, char **d_Arr, FILE *file){
    
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("A=A-1\n", file);
    fputs("M=M|D\n", file);
}



void eq(char *command, char **d_Arr, FILE *file, int *count){

    char s_count[10];
    sprintf(s_count, "%d", *count);

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("D=M-D\n", file);
    
    fputs("@", file);
    fputs("EQ", file);
    fputs(s_count, file);
    fputs("\n", file);
    fputs("D;JEQ\n", file);
    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("M=0\n", file);
   
    fputs("@", file);
    fputs("END", file);
    fputs(s_count, file);
    fputs("\n", file);
    fputs("0;JMP\n", file);

    fputs("(", file);
    fputs("EQ", file);
    fputs(s_count, file);
    fputs(")\n", file);
    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("M=-1\n", file);

    fputs("(", file);
    fputs("END", file);
    fputs(s_count, file);
    fputs(")\n", file);
    
    (*count)++;
}

void gt(char *command, char **d_Arr, FILE *file, int *count){

    char s_count[10];
    sprintf(s_count, "%d", *count);

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("D=M-D\n", file);

    fputs("@", file);
    fputs("GT", file);
    fputs(s_count, file);
    fputs("\n", file);
    fputs("D;JGT\n", file);
    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("M=0\n", file);

    fputs("@", file);
    fputs("END", file);
    fputs(s_count, file);
    fputs("\n", file);
    fputs("0;JMP\n", file);

    fputs("(", file);
    fputs("GT", file);
    fputs(s_count, file);
    fputs(")\n", file);
    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("M=-1\n", file);

    fputs("(", file);
    fputs("END", file);
    fputs(s_count, file);
    fputs(")\n", file);

    (*count)++;
}

void lt(char *command, char **d_Arr, FILE *file, int *count){

    char s_count[10];
    sprintf(s_count, "%d", *count);

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("D=M-D\n", file);

    fputs("@", file);
    fputs("LT", file);
    fputs(s_count, file);
    fputs("\n", file);
    fputs("D;JLT\n", file);
    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("M=0\n", file);

    fputs("@", file);
    fputs("END", file);
    fputs(s_count, file);
    fputs("\n", file);
    fputs("0;JMP\n", file);

    fputs("(", file);
    fputs("LT", file);
    fputs(s_count, file);
    fputs(")\n", file);
    fputs("@SP\n", file);
    fputs("A=M-1\n", file);
    fputs("M=-1\n", file);

    fputs("(", file);
    fputs("END", file);
    fputs(s_count, file);
    fputs(")\n", file);

    (*count)++;
}



void lable(char *command, char **d_Arr, FILE *file){
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("(", file);
    fputs(d_Arr[1], file);
    fputs(")\n", file);
}

void goto_lbl(char *command, char **d_Arr, FILE *file){
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@", file);
    fputs(d_Arr[1], file);
    fputs("\n", file);
    fputs("0;JMP\n", file);
}

void if_goto(char *command, char **d_Arr, FILE *file){
    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);

    fputs("@", file);
    fputs(d_Arr[1], file);
    fputs("\n", file);
    fputs("D;JNE\n", file);
}



void call(char *command, char **d_Arr, FILE *file, int *count, char* filename){
   
    char s_count[10];
    sprintf(s_count, "%d", *count);

    char dests[4][5]={"LCL", "ARG", "THIS", "THAT"};

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@", file);
    fputs(filename, file);
    fputs(".", file);
    fputs(d_Arr[1], file);
    fputs("$ret.", file);
    fputs(s_count, file);
    fputs("\n", file);

    fputs("D=A\n", file);

    fputs("@SP\n", file);
    fputs("AM=M+1\n", file);
    fputs("A=A-1\n", file);
    fputs("M=D\n", file);
    
    for (int i = 0; i < 4; i++)
    {
        fputs("@", file);
        fputs(dests[i], file);
        fputs("\n", file);
        fputs("D=M\n", file);

        fputs("@SP\n", file);
        fputs("AM=M+1\n", file);
        fputs("A=A-1\n", file);
        fputs("M=D\n", file);
    }

    fputs("@SP\n", file);
    fputs("D=M\n", file);
    fputs("@5\n", file);
    fputs("D=D-A\n", file);
    fputs("@", file);
    fputs(d_Arr[2], file);
    fputs("\n", file);
    fputs("D=D-A\n", file);
    fputs("@ARG\n", file);
    fputs("M=D\n", file);


    fputs("@SP\n", file);
    fputs("D=M\n", file);
    fputs("@LCL\n", file);
    fputs("M=D\n", file);

    fputs("@", file);
    fputs(d_Arr[1], file);
    fputs("\n", file);
    fputs("0;JMP\n", file);

    fputs("(", file);
    fputs(filename, file);
    fputs(".", file);
    fputs(d_Arr[1], file);
    fputs("$ret.", file);
    fputs(s_count, file);
    fputs(")\n", file);

    (*count)++;
}

void function(char *command, char **d_Arr, FILE *file){
    
    int nArgs = atoi(d_Arr[2]);

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("(", file);
    fputs(d_Arr[1], file);
    fputs(")", file);
    fputs("\n", file);

    for (int i = 0; i < nArgs; i++)
    {
        fputs("@SP\n", file);
        fputs("AM=M+1\n", file);
        fputs("A=A-1\n", file);
        fputs("M=0\n", file);
    }
}

void vm_return(char *command, char **d_Arr, FILE *file){
    
    char dests[4][5]={"THAT", "THIS", "ARG", "LCL"};

    fputs("// ", file);
    fputs(command, file);
    fputs("\n", file);

    fputs("@LCL\n", file);
    fputs("D=M\n", file);
    fputs("@endframe\n", file);
    fputs("M=D\n", file);

    fputs("@5\n", file);
    fputs("D=D-A\n", file);
    fputs("A=D\n", file);
    fputs("D=M\n", file);
    fputs("@retaddr\n", file);
    fputs("M=D\n", file);

    fputs("@SP\n", file);
    fputs("AM=M-1\n", file);
    fputs("D=M\n", file);
    fputs("@ARG\n", file);
    fputs("A=M\n", file);
    fputs("M=D\n", file);


    fputs("@ARG\n", file);
    fputs("D=M\n", file);
    fputs("@SP\n", file);
    fputs("M=D+1\n", file);

    for (int i = 0; i < 4; i++)
    {
        char s_index[2];
        sprintf(s_index, "%d", i+1);
        fputs("@", file);
        fputs(s_index, file);
        fputs("\n", file);

        fputs("D=A\n", file);
        fputs("@endframe\n", file);
        fputs("A=M-D\n", file);
        fputs("D=M\n", file);

        fputs("@", file);
        fputs(dests[i], file);
        fputs("\n", file);

        fputs("M=D\n", file);
    }
    
    fputs("@retaddr\n", file);
    fputs("A=M\n", file);
    fputs("0;JMP\n", file);

}



void Bootstrap(FILE *file){

    fputs("// Bootstrap\n", file);
    fputs("@256\n", file);
    fputs("D=A\n", file);
    fputs("@SP\n", file);
    fputs("M=D\n", file);
    fputs("\n", file); 

    
    fputs("// call Sys.init 0n", file);

    fputs("// push return-address\n", file);
    fputs("@RETURNbootstrap\n", file);
    fputs("D=A\n", file);
    fputs("@SP\n", file);
    fputs("A=M\n", file);
    fputs("M=D\n", file); 

    fputs("// push LCL\n", file);
    fputs("@SP\n", file);
    fputs("M=M+1\n", file);
    fputs("@LCL\n", file);
    fputs("D=M\n", file);
    fputs("@SP\n", file);
    fputs("A=M\n", file);
    fputs("M=D\n", file); 

    fputs("// push ARG\n", file);
    fputs("@SP\n", file);
    fputs("M=M+1\n", file);
    fputs("@ARG\n", file);
    fputs("D=M\n", file);
    fputs("@SP\n", file);
    fputs("A=M\n", file);
    fputs("M=D\n", file); 

    fputs("// push THIS\n", file);
    fputs("@SP\n", file);
    fputs("M=M+1\n", file);
    fputs("@THIS\n", file);
    fputs("D=M\n", file);
    fputs("@SP\n", file);
    fputs("A=M\n", file);
    fputs("M=D\n", file); 

    fputs("// push THAT\n", file);
    fputs("@SP\n", file);
    fputs("M=M+1\n", file);
    fputs("@THAT\n", file);
    fputs("D=M\n", file);
    fputs("@SP\n", file);
    fputs("A=M\n", file);
    fputs("M=D\n", file); 

    fputs("// ARG = SP-n-5\n", file);
    fputs("@SP\n", file);
    fputs("M=M+1\n", file);
    fputs("D=M\n", file);
    fputs("@0\n", file);
    fputs("D=D-A\n", file);
    fputs("@5\n", file);
    fputs("D=D-A\n", file);
    fputs("@ARG\n", file);
    fputs("M=D\n", file); 

    fputs("// LCL = SP\n", file);
    fputs("@SP\n", file);
    fputs("D=M\n", file);
    fputs("@LCL\n", file);
    fputs("M=D\n", file); 

    fputs("// goto Sys.init\n", file);
    fputs("@Sys.init\n", file);
    fputs("0;JMP\n", file); 
    fputs("(RETURNbootstrap)\n", file);

    fputs("\n", file);
    fputs("\n", file);
    fputs("\n", file);

}

