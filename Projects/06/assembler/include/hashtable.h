#ifndef HASHTABLE_H_INCLUDED
#define HASHTABLE_H_INCLUDED

int search(char *comm, int *key, int *start, int *temp);
void insert(int *key,char *comm, int count, int length);
void *Init();
void Release();
void Table();
void display(); 

#endif