/*
 * Hack Assembler
 * nand2tetris Project 6
 *
 * Author: Mohamed Sebbar
 * Year: 2023
 *
 * Converts Hack assembly language into 16-bit machine code.
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#include "include/mnemlib.h"
#include "include/hashtable.h"
#include "include/filehandler.h"


char *dTb(int x) {
    char *num = (char*)calloc(16, sizeof(char));
    for (int i = 0; i < 15; i++) {
        int mask = (1 << i);
        if (x & mask) num[14-i] = '1';
        else num[14-i] = '0';
    }
    num[15]='\0';
    return num;
    free(num);
}


// returns boollean values on the type of the function in this line;
// done by one for loo that chcks the occurenc of some symbols in the current string
bool commandType(char Arr[], int size, 
                bool *A_command, bool *C_command, bool *L_command, 
                bool *dest_Ex, bool *comp_Ex, bool *jump_Ex, 
                int *len_untill_comm, bool *comment_Ex, 
                bool *spaces);

// takes the command if it was a C type then writing the equivilant binary of it to the desired file
char *C_command(char Arr[], int size, bool *dest_Ex, bool *comp_Ex, bool *jump_Ex, FILE *outfile);

// checks for the current command if it's a label, and returning the string
// called in the first ass since we need to assign that lable to the symbol table
char *Is_Label_Func(char Arr[], int size);

// The command that shows if A command need to be tabeled or not
// if A contains a char which is not a number
// then bool need_table = true
bool A_Need_table(char Arr[], int size);

// returns the A command symbol
char *A_command_Sym(char Arr[], char mnemonic[], int size);

// converting whatever we gave it (made for A_command Symb) from decimal to binary string
char *A_conversion(int num, FILE *outfile);
  
bool Is_space(char Arr[], int size, bool *spaces);

  
int main(int argc, char const *argv[])
{
    char del = '.';
    char file_in[20];
    char file_out[20];

    // printf("Enter a file name:");
    // scanf("%s", file_in);
    if (argc == 2)
    {
        strcpy(file_in, argv[1]);
    }
    else exit(1);


    // handling the file input from the user:
    strcpy(file_out,file_func(file_in, &del, strlen(file_in)));
    printf("file_out: %s\n", file_out);


    //Entry file:
    FILE *filein = fopen(file_in, "r");
    if (filein == NULL) exit(1);


    //Output file:
    FILE *fileout = fopen(file_out, "w");
    if (fileout == NULL) exit(1);

    int len, len_till_comm, line = 0;

    // The command buffer
    char *command = calloc(82, sizeof(char));
    char *A_mnemonic;

    // Boolean values if such name existed or not: (I know how to name, so figure it out yourself)
    bool BA_command, BC_command, BL_command, Is_comment, Is_dest, Is_comp, Is_jump, Is_only_comm, Is_only_spaces;


    // Responsabe of the number of predefinded elements in symbole table
    int key_count = 23;
    int ram16 =16, sym_num;

    // First pass reading and manipulating labels
    // creating the symbole table, and only focusing on three checks
    // A_need a table check, L check, and comment check

    Init();
    Table(); 

    while (fgets(command, 81, filein))
    {
        len = strlen(command);

        commandType(command, len, 
                    &BA_command, &BC_command, &BL_command, 
                    &Is_dest, &Is_comp, &Is_jump, 
                    &len_till_comm, &Is_comment, 
                    &Is_only_spaces);
        
        // modifing the length of the string after a comment was found
        // we count till the occurence of '/' then we return the len_till_comm variable
        // then we assighn it to the actual length if only Is_comment == true

        if(Is_comment) len = len_till_comm;

        if ((len-1) != 0 && !Is_only_spaces)
        {
            if (!BA_command && !BC_command && !BL_command) { printf("Command Unknown. Error: convention Typos! \nLine: %d \n", line); exit(1);}

            if(!BL_command) 
                line++;

            if (BL_command) 
                insert(&key_count, Is_Label_Func(command, len), line, len-1);
        }   
    }

    rewind(filein);

    // Second pass where the actual translating is done
    // Here we take the command and pass it throught multiple chacks
    // A command check, C command check, command check, and also the lable chack to return its value from the symbol table

    // This func allocate all needed pre-defined symboles:
    // Table();

    while (fgets(command, 81, filein))
    {
        len = strlen(command);
        
        commandType(command, len, 
                    &BA_command, &BC_command, &BL_command, 
                    &Is_dest, &Is_comp, &Is_jump, 
                    &len_till_comm, &Is_comment, 
                    &Is_only_spaces);
        
        if(Is_comment) len = len_till_comm;


        if ((len-1) != 0)
        {

            if (BC_command) C_command(command, len, &Is_dest, &Is_comp, &Is_jump, fileout);   

            if (BA_command) {  
                if (A_Need_table(command, len))
                {
                   // Allocating some space based on length for the symbole
                   char *command_sym = (char*)calloc(len, sizeof(char));
                   // Getting the symbole from the expression @xxx
                   command_sym = A_command_Sym(command, A_mnemonic, len);
                   // we declared sym_num as a placeholder to the result of search command:
                   search(command_sym, &key_count, &ram16, &sym_num);
                   // we convert this number found in the symbol table to it's binry format
                   A_conversion(sym_num, fileout);

                }
                else {
                    // if we don't need a table then it's a normal A instruction
                    // wich we parse and get the num after @
                    // then convert it to an int
                    int command_sym_num = atoi(A_command_Sym(command, A_mnemonic, len));
                    A_conversion(command_sym_num, fileout);
                }
            } 
        } 
    }

    display();

    fclose(filein);
    fclose(fileout);
    Release();

    return 0;
}


bool commandType(char Arr[], int size, 
                bool *A_command, bool *C_command, bool *L_command, 
                bool *dest_Ex, bool *comp_Ex, bool *jump_Ex, 
                int *len_untill_comm, bool *comment_Ex, 
                bool *spaces){
   

    *A_command = false, *C_command = false, *L_command = false, 
    *dest_Ex = false, *comp_Ex = false, *jump_Ex =false, 
    *comment_Ex = false, 
    *spaces = true;

    for (int i = 0; i < size-1; i++)
    {
        // if line is only spaces:
        if (Arr[i] != ' ') 
            (*spaces) = false;

        if (Arr[i] == '/') 
        {
            (*comment_Ex) = true;
            (*len_untill_comm) = i+1;
            return 0;
        }
        // The A command
        if (Arr[i] == '@' && Arr[i+1] == '@' ) 
        {
            printf("'A instruction' type is not respecting crieterias!\n");
            // printf("%s", Arr);
            exit(1);
        }
        if (Arr[i] == '@') *A_command = true;
        
        // The C command
        if (Arr[i] == '=')
        {
            *C_command = true;
            *dest_Ex = true;
            *comp_Ex = true;
        }
        if (Arr[i] == ';')
        {
            *C_command = true;
            *jump_Ex = true;
            *comp_Ex = true;
        }  
    
        // The L command
        if (Arr[i] == '(') *L_command = true;  
    }
}


bool A_Need_table(char Arr[], int size){
   
    bool Need_table = false;

    for (int i = 0; i < size-1; i++) 
        if (Arr[i] != '@' && Arr[i] != ' ')
            if (isdigit(Arr[i]) == 0) {Need_table = true; break;}

    return Need_table;             
}


char *A_command_Sym(char Arr[], char mnemonic[], int size){
    
    mnemonic = (char*)calloc(size, sizeof(char));

    int track, i=0;
    
    for (i = 0, track = 0; i < size-1; i++)
    {
        if (Arr[i] != '@' && Arr[i] != ' ')
        {
            mnemonic[track] = Arr[i];
            track++;
        }
    }

    mnemonic[track] = '\0';

    return mnemonic;
    free(mnemonic);
}


char *A_conversion(int num, FILE *outfile){

    int x = num;

    if (x < 0 || x > 32767)
    {
        printf("Memory access is Unavailable. \nError: A instruction!");
        exit(1);
    }
    
    //The final command we want to put in file
    char *Bin_A_command= (char*)calloc(17,sizeof(char));
    Bin_A_command[0] = '0';

    for (int i = 1, j = 0; j < 15; i++, j++) Bin_A_command[i] = dTb(x)[j];
    Bin_A_command[16] = '\0';

    fputs(Bin_A_command, outfile);
    fputs("\n",outfile);

    // return Bin_A_command;

    free(Bin_A_command);
}


char *C_command(char Arr[], int size, bool *dest_Ex, bool *comp_Ex, bool *jump_Ex, FILE *outfile){
    
    char *dest = (char*) calloc(4,sizeof(char));
    char *comp = (char*) calloc(4,sizeof(char));
    char *jump = (char*) calloc(4,sizeof(char));
    
    int j=0;
    int track;

    if (*dest_Ex)
    {            
        for (track = 0 ; Arr[j] != '='; j++)
        {
            if (Arr[j] != ' ')
            {
                dest[track] = Arr[j];
                track++;
            } 
        }  
        dest[track] = '\0';
        j++;
    }
    
    // Allocating memory for the DEST Array
    // and checking if the dest existed in the first place
    // else we will hardcode the 3bit 0 value in it

    char *B_dest = (char*)calloc(4,sizeof(char));
    if(*dest_Ex) B_dest = F_dest(dest);
    else B_dest = "000";
    free(dest);

    if (*comp_Ex && *jump_Ex)
    {
        for (track = 0; Arr[j] != ';'; j++)
        {
            if (Arr[j] != ' ')
            { 
                comp[track] = Arr[j];
                track++;
            }
        }  
        comp[track] = '\0';
        j++;
    } 
    else if (*comp_Ex && !(*jump_Ex))
    {
        for (track = 0; j < size-1; j++)
        {
            if (Arr[j] != ' ')
            { 
                comp[track] = Arr[j];
                track++;
            }
        }  
        comp[track] = '\0';
    }
    
    // Allocating memory for the COMP Array
    // and checing if the jump existed in the first place
    // else we will exit since it's an impssible instruction

    char *B_comp = (char*)calloc(4,sizeof(char));
    if(*comp_Ex) B_comp = F_comp(comp);
    else exit(1);
    free(comp);

    if (*jump_Ex)
    {
        for (track = 0; j < size-1; j++)
        {
            if (Arr[j] != ' ')
            {
                jump[track] = Arr[j];
                track++;
            } 
        }  
        jump[track] = '\0';
    }
    
    // Allocating memory for the JUMP Array
    // and checing if the jump existed in the first place
    // else we will hardcode the 3bit 0 value in it

    char *B_jump= (char*)calloc(4,sizeof(char));
    if(*jump_Ex) B_jump = F_jump(jump);
    else B_jump = "000";
    free(jump);
    
    //Alloocating memory The final command we want to put in file
    char *Bin_C_commande = (char*)calloc(17,sizeof(char)); 

    // we hardcode the first three values since it's a hack language convention
    Bin_C_commande[0] = Bin_C_commande[1] = Bin_C_commande[2] = '1';

    // And here we starting the loops to insert the valuse each in it's position:

    // the first 7 bits after the hard coded ones is for the comp
    for (int i = 3, j = 0; j < 7; i++, j++) Bin_C_commande[i] = B_comp[j];

    // the next 3 bits are reserved for the dest
    for (int i = 10, j = 0; j < 3; i++, j++) Bin_C_commande[i] = B_dest[j];

    // And the last ones are for the jump instruction
    for (int i = 13, j = 0; j < 3; i++, j++) Bin_C_commande[i] = B_jump[j];

    // Memory management with the null char:
    Bin_C_commande[16] = '\0';
    
    // putting the binary representation of c command in the output file:
    fputs(Bin_C_commande, outfile);
    // putting new line
    fputs("\n",outfile);
    

    // return Bin_C_commande;

    // freeing up Bin_C_commande after we're done with it
    free(Bin_C_commande);
}


char *Is_Label_Func(char Arr[], int size){

    // allocating memory for the label with a size-2:
    // excluding the pair of parentheses we're left with size-3
    // Adding a one for the null, we get size-2
    char *lable = (char*)calloc(size, sizeof(char));

    
    bool is_total_lable = false;

    // checking if the lable is writtten correctely or not
    // by finding the other ')'
    // since in command tye if we found the '(' we assum there's a label
    // here we either ensure or completely denie that
    for (int i = 0; i < size-1; i++)
    {
        if(Arr[i] != '(' && Arr[i] != ')') 
            lable[i-1] = Arr[i];

        if (Arr[i] == ')') 
            is_total_lable = true;
    }

    if (!is_total_lable)
    {
        printf("A Lable is not being declared well!\n");
        exit(1);
    }
     
    // lable[size-3] = '\0';
    return lable;
}
