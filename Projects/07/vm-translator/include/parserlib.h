#ifndef PARSER_H_INCLUDED
#define PARSER_H_INCLUDED

    char **split_func(char *command, char *delimiter, int length);
    char **dalloc(int num, int length);
    void dfree(char **Arr);

#endif