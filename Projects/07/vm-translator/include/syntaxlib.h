#include <stdio.h>
#ifndef SYNTAX_H_INCLUDED
#define SYNTAX_H_INCLUDED

    void realise_func(char *command,char **d_Arr, FILE *file, char* filename, int *EQ_count, int *LT_count, int *GT_count, int *CLL_count);

    void push_const(char *command,char **d_Arr, FILE *file);
    
    void push(char *command,char **d_Arr, FILE *file);
    void pop(char *command,char **d_Arr, FILE *file);

    void push_static(char *command, char **d_Arr, FILE *file, char* filename);
    void pop_static(char *command, char **d_Arr, FILE *file, char* filename);

    void push_temp(char *command, char **d_Arr, FILE *file);
    void pop_temp(char *command, char **d_Arr, FILE *file);

    void push_pointer(char *command, char **d_Arr, FILE *file);
    void pop_pointer(char *command, char **d_Arr, FILE *file);

    void add(char *command, char **d_Arr, FILE *file);
    void sub(char *command, char **d_Arr, FILE *file);
    void neg(char *command, char **d_Arr, FILE *file);

    void and(char *command, char **d_Arr, FILE *file);
    void or(char *command, char **d_Arr, FILE *file);
    void not(char *command, char **d_Arr, FILE *file);

    void eq(char *command, char **d_Arr, FILE *file, int *count);
    void lt(char *command, char **d_Arr, FILE *file, int *count);
    void gt(char *command, char **d_Arr, FILE *file, int *count);

    void if_goto(char *command, char **d_Arr, FILE *file);
    void goto_lbl(char *command, char **d_Arr, FILE *file);
    void lable(char *command, char **d_Arr, FILE *file);

    void call(char *command, char **d_Arr, FILE *file, int *count, char* filename);
    void function(char *command, char **d_Arr, FILE *file);
    void vm_return(char *command, char **d_Arr, FILE *file);

    void Bootstrap(FILE *file);

#endif