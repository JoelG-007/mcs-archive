/*
Write a C program to create a file and write data into it using open() and write(). Change its 
permissions using fchmod(), create a hard link using link(), and rename the hard link using rename().
*/

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h>
int main(void){
    int fd = open("demo.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    write(fd, "UNIX\n", 5);
    fchmod(fd, 0600);
    close(fd);
    link("demo.txt", "demo-hard");
    rename("demo-hard", "demo-copy");
    return 0;
}