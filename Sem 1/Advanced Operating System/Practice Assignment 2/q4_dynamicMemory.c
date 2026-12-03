/*
Write an interactive C program demonstrating dynamic memory allocation, including allocation, 
reallocation and deallocation of memory
*/

#include <stdio.h>
#include <stdlib.h>
int main(){
    int *p, *temp;
    int n, newn, i;
    
    printf("Enter number of elements: ");
    scanf("%d", &n);
    
    p = (int *)malloc(n * sizeof(int));
    if(p == NULL){
       printf("Memory allocation failed\n");
       return 1;
    }
    
    printf("Virtual Address: %p\n", (void *)p);
    printf("Enter %d numbers:\n", n);
    for(i = 0; i < n; i++)
       scanf("%d", &p[i]);
    
        printf("Stored values:\n");
    for(i = 0; i < n; i++)
       printf("%d ", p[i]);
    
    printf("\nEnter new size: ");
    scanf("%d", &newn);
    temp = (int *)realloc(p, newn * sizeof(int));
    if(temp == NULL){
        printf("Reallocation failed\n");
        return 1;
    }
    
    p = temp;
    if(newn > n){
        printf("Enter additional numbers:\n");
        for (i = n; i < newn; i++)
            scanf("%d", &p[i]);
    }
    
    printf("Values after reallocation:\n");
    for(i = 0; i < newn; i++)
        printf("%d ", p[i]);
    free(p);
    p = NULL;
    printf("\nMemory released\n");
    return 0;
}