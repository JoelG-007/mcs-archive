/*
Write a C program where a parent process controls a child process using signals: SIGSTOP 
(suspend), SIGCONT (resume), and SIGTERM (terminate). The parent takes user input (s, r and q) to 
send the respective signals, handles invalid inputs, and ensures proper child termination. 
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
int main(){
    pid_t child;
    char ch;
    setbuf(stdout, NULL);

    child = fork();
    if (child == 0){
        while(1){
            printf("Child: Running...\n");
            sleep(1);
        }
    }else{
        while(1){
            printf("\nEnter s: Suspend, r: Resume, q: Quit: ");
            scanf(" %c", &ch);
            if(ch == 's'){
                kill(child, SIGSTOP);
                printf("Parent: Child suspended\n");
            }else if(ch == 'r'){
                kill(child, SIGCONT);
                printf("Parent: Child resumed\n");
            }else if(ch == 'q'){
                kill(child, SIGTERM);
                waitpid(child, NULL, 0);
                printf("Parent: Child terminated\n");
                break;
            }else{
                printf("Invalid choice\n");
            }
        }
    }
    return 0;
}