#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "include/hashtable.h"

// #define SIZE 100

// using (malloc,realloc) with error prons, setting limits to the for loop (DONE)
// creating Free() Func to free up the hashArray (DONE)
// (Main thing to focus on) separate the hashArray allocation from the Table() Func (DONE)

typedef struct  {
   char *data;  
   int num; 
}DataItem;

DataItem *hashArray; 
DataItem *new_p; 
DataItem item;

int size;

void *Init(){

   hashArray = (DataItem*) malloc(sizeof(DataItem)*24);

   // Exiting the programm if something went wong, since there will be no hashArray to work with
   if (hashArray == NULL) {
     fprintf(stderr, "Fatal: failed to allocate %zu bytes.\n", sizeof(DataItem)*24);
     abort();
   }
   return hashArray;
}

void Release(){
   free(hashArray);
}

void Table(){

// R0:
   hashArray[0].data = "R0"; 
   hashArray[0].num = 0; 
// R1:
   hashArray[1].data = "R1"; 
   hashArray[1].num = 1; 
// R2:
   hashArray[2].data = "R2"; 
   hashArray[2].num = 2; 
// R3:
   hashArray[3].data = "R3"; 
   hashArray[3].num = 3; 
// R4:
   hashArray[4].data = "R4"; 
   hashArray[4].num = 4; 
// R5:
   hashArray[5].data = "R5"; 
   hashArray[5].num = 5; 
// R6:
   hashArray[6].data = "R6"; 
   hashArray[6].num = 6; 
// R7:
   hashArray[7].data = "R7"; 
   hashArray[7].num = 7; 
// R8:
   hashArray[8].data = "R8"; 
   hashArray[8].num = 8; 
// R9:
   hashArray[9].data = "R9"; 
   hashArray[9].num = 9; 
// R10:
   hashArray[10].data = "R10"; 
   hashArray[10].num = 10; 
// R11:
   hashArray[11].data = "R11"; 
   hashArray[11].num = 11; 
// R12:
   hashArray[12].data = "R12"; 
   hashArray[12].num = 12; 
// R13:
   hashArray[13].data = "R13"; 
   hashArray[13].num = 13; 
// R14:
   hashArray[14].data = "R14"; 
   hashArray[14].num = 14; 
// R15:
   hashArray[15].data = "R15"; 
   hashArray[15].num = 15; 
// SCREEN:
   hashArray[16].data = "SCREEN"; 
   hashArray[16].num = 16384; 
// KBD:
   hashArray[17].data = "KBD"; 
   hashArray[17].num = 24576; 
// SP:
   hashArray[18].data = "SP"; 
   hashArray[18].num = 0; 
// LCL:
   hashArray[19].data = "LCL"; 
   hashArray[19].num = 1; 
// ARG:
   hashArray[20].data = "ARG"; 
   hashArray[20].num = 2; 
// THIS:
   hashArray[21].data = "THIS"; 
   hashArray[21].num = 3; 
// THAT:
   hashArray[22].data = "THAT"; 
   hashArray[22].num = 4; 
}


int search(char *comm, int *key, int *start, int *temp){

   // (*temp) plays the role of a place holder of results of this Func

   bool Need_allocation = true;

	for (int i = 0; hashArray[i].data != NULL; i++)
      if (strcmp(comm, hashArray[i].data) == 0) 
         {
            Need_allocation = false; 
            (*temp) = (hashArray[i].num);
            break;
         }

   if(Need_allocation)
   {
      new_p = realloc(hashArray, sizeof(DataItem)*((*key)+1));

      // Exiting the programm if something went wong, since we will have a fault result anyways
      if (new_p == NULL)
      {
         fprintf(stderr, "Fatal: failed to allocate %zu bytes.\n", sizeof(DataItem)*24);
         abort();
      }
      hashArray = new_p;

      hashArray[(*key)].data = comm; 
      hashArray[(*key)].num = *start;
      
      // Incrementing the key to access the nex cell of hashArray:
      (*key)++;
      (*temp) = (*start);
      (*start)++;

      size = (*key);
   }       
}

void insert(int *key, char *comm, int line, int length){

   bool check = true;

   for (int i = 0; hashArray[i].data != NULL; i++){
      if (strcmp(comm, hashArray[i].data) == 0) check = false;
   }

   if (check)
   {
      new_p = realloc(hashArray, sizeof(DataItem)*((*key)+1));

      // Exiting the programm if something went wong, since we will have a fault result anyways
      if (new_p == NULL)
      {
         fprintf(stderr, "Fatal: failed to allocate %zu bytes.\n", sizeof(DataItem)*24);
         abort();
      }
      hashArray = new_p;

      hashArray[(*key)].data = comm; 
      hashArray[(*key)].num = line;

      (*key)++;

      size = (*key);
   }
   else {printf("ERROR! and we don't allow duplicating stuff\n"); exit(1);} 
}

void display() {

   printf("size: %d\n", size);

	for (int i = 0; hashArray[i].data != NULL; i++)
      printf("(%s,%d)\n",hashArray[i].data, hashArray[i].num);
}



