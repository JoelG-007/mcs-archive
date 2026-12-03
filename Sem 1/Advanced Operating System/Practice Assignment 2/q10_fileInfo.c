/*
Write a C program to demonstrate the use of stat(), fstat(), link(), unlink() and 
getcwd() to retrieve file information, create and remove a hard link, and display the current working 
directory.
*/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
int main(){
    int fd;
    struct stat st;
    char cwd[100];

    fd = open("demo.txt", O_RDWR | O_CREAT, 0644);
    write(fd, "UNIX\n", 5);
    stat("demo.txt", &st);
    
    printf("File size using stat: %ld\n", (long)st.st_size);
    fstat(fd, &st);
    
    printf("File size using fstat: %ld\n", (long)st.st_size);
    link("demo.txt", "demo-hard");
    
    printf("Hard link created\n");
    unlink("demo-hard");
    printf("Hard link removed\n");
    
    getcwd(cwd, sizeof(cwd));
    printf("Current working directory: %s\n", cwd);
    close(fd);
    
    return 0;
}