/* 
Write a C program that demonstrates the use of buffer blocks, use fixed-size buffers to store,
display and clear the buffer block. Display cleared buffer block.
*/

#include <stdio.h> 
#include <string.h> 
#define BLOCKS 3 
#define SIZE 20 
int main(){ 
    char buffer[BLOCKS][SIZE]; 
    int used[BLOCKS] = {0}; 
    int block = 0;

    printf("Enter string: "); 
    fgets(buffer[block], SIZE, stdin); 
    used[block] = 1; 

    printf("\nAllocated Block: B%d\n", block + 1); 
    printf("Stored String: %s", buffer[block]); 
    
    memset(buffer[block], 0, SIZE); 
    used[block] = 0; 

    printf("\nCleared Block: B%d\n", block + 1); 
    printf("Buffer Content: %s[EMPTY]\n", buffer[block]); 
return 0; 
}