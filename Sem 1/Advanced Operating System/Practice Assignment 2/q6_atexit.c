/*
Write a C program to demonstrate the use of atexit() by registering three exit functions, 
ensuring they execute in reverse order of registration. The first exit function should free dynamically 
allocated memory with a NULL check condition, while the others display appropriate messages. 
*/

#include <stdio.h>
#include <stdlib.h>
int *p;
void f1(){
    if(p != NULL){
        free(p);
        p = NULL;
        printf("Memory released\n");
    }else
        printf("Memory is NULL\n");
}

void f2(){ printf("Function 2 executed\n"); }

void f3(){ printf("Function 3 executed\n"); }

int main(){
    p = (int *)malloc(5 * sizeof(int));
    if(p == NULL){
        printf("Memory allocation failed\n");
        return 1;
    }
    atexit(f1);
    atexit(f2);
    atexit(f3);
    printf("Main function executed\n");
    return 0;
}