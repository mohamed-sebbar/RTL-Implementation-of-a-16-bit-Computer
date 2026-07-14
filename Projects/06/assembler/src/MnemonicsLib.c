#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/mnemlib.h"

char *F_dest(char *V_dest){

    char *B_dest = (char*)calloc(4,sizeof(char));

    if (strcmp(V_dest,"M") == 0)        B_dest = "001";
    else if (strcmp(V_dest,"D") == 0)   B_dest = "010";
    else if (strcmp(V_dest,"MD") == 0)  B_dest = "011";
    else if (strcmp(V_dest,"A") == 0)   B_dest = "100";
    else if (strcmp(V_dest,"AM") == 0)  B_dest = "101";
    else if (strcmp(V_dest,"AD") == 0)  B_dest = "110";
    else if (strcmp(V_dest,"AMD") == 0) B_dest = "111";
    else 
    {
        printf("'C instruction' type is not respecting crieterias! \nError: Destination!\n"); 
        exit(1);
    }
    
    return B_dest;
    free(B_dest);
}

char *F_comp(char *V_comp){

    char *B_comp = (char*)calloc(8,sizeof(char));

    if (strcmp(V_comp,"0") == 0)        B_comp = "0101010";
    else if (strcmp(V_comp,"1") == 0)   B_comp = "0111111";
    else if (strcmp(V_comp,"-1") == 0)  B_comp = "0111010";
    else if (strcmp(V_comp,"D") == 0)   B_comp = "0001100";
    else if (strcmp(V_comp,"A") == 0)   B_comp = "0110000";
    else if (strcmp(V_comp,"M") == 0)   B_comp = "1110000";
    else if (strcmp(V_comp,"!D") == 0)  B_comp = "0001101";
    else if (strcmp(V_comp,"!A") == 0)  B_comp = "0110001";
    else if (strcmp(V_comp,"!M") == 0)  B_comp = "1110001";
    else if (strcmp(V_comp,"-D") == 0)  B_comp = "0001111";
    else if (strcmp(V_comp,"-A") == 0)  B_comp = "0110011";
    else if (strcmp(V_comp,"-M") == 0)  B_comp = "1110011";
    else if (strcmp(V_comp,"D+1") == 0) B_comp = "0011111";
    else if (strcmp(V_comp,"A+1") == 0) B_comp = "0110111";
    else if (strcmp(V_comp,"M+1") == 0) B_comp = "1110111";
    else if (strcmp(V_comp,"D-1") == 0) B_comp = "0001110";
    else if (strcmp(V_comp,"A-1") == 0) B_comp = "0110010";
    else if (strcmp(V_comp,"M-1") == 0) B_comp = "1110010";
    else if (strcmp(V_comp,"D+A") == 0) B_comp = "0000010";
    else if (strcmp(V_comp,"D+M") == 0) B_comp = "1000010";
    else if (strcmp(V_comp,"D-A") == 0) B_comp = "0010011";
    else if (strcmp(V_comp,"D-M") == 0) B_comp = "1010011";
    else if (strcmp(V_comp,"A-D") == 0) B_comp = "0000111";
    else if (strcmp(V_comp,"M-D") == 0) B_comp = "1000111";
    else if (strcmp(V_comp,"D&A") == 0) B_comp = "0000000";
    else if (strcmp(V_comp,"D&M") == 0) B_comp = "1000000";
    else if (strcmp(V_comp,"D|A") == 0) B_comp = "0010101";
    else if (strcmp(V_comp,"D|M") == 0) B_comp = "1010101";
    else 
    {
        printf("'C instruction' type is not respecting crieterias! \nError: computation!"); 
        exit(1);
    }
    
    return B_comp;
    free(B_comp);
}

char *F_jump(char *V_jump){

    char *B_jump = (char*)calloc(4,sizeof(char));

    if (strcmp(V_jump,"JGT") == 0)      B_jump = "001";
    else if (strcmp(V_jump,"JEQ") == 0) B_jump = "010";
    else if (strcmp(V_jump,"JGE") == 0) B_jump = "011";
    else if (strcmp(V_jump,"JLT") == 0) B_jump = "100";
    else if (strcmp(V_jump,"JNE") == 0) B_jump = "101";
    else if (strcmp(V_jump,"JLE") == 0) B_jump = "110";
    else if (strcmp(V_jump,"JMP") == 0) B_jump = "111";
    else 
    {
        printf("'C instruction' type is not respecting crieterias! \nError: Jump!"); 
        exit(1);
    }

    return B_jump;
    free(B_jump);
}
