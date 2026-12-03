/*
 Write a C program that lists all files in the current directory, allows the user to create a file with 
specified content, reads and displays the file's content, and ensures proper handling of file operations.
*/

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <string.h>
int main(){
    DIR *dir;
    struct dirent *entry;
    int fd;
    char filename[100], content[200], buffer[200];
    int n;
    
    dir = opendir(".");
    if(dir == NULL){
        printf("Unable to open directory\n");
        return 1;
    }
    
    printf("Files in current directory:\n");
    while ((entry = readdir(dir)) != NULL)
        printf("%s\n", entry->d_name);
    closedir(dir);
    
    printf("\nEnter filename: ");
    scanf("%s", filename);
    getchar();
    
    printf("Enter file content: ");
    fgets(content, sizeof(content), stdin);
    fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    write(fd, content, strlen(content));
    close(fd);

    printf("\nFile created successfully\n");
    fd = open(filename, O_RDONLY);
    n = read(fd, buffer, sizeof(buffer) - 1);
    if(n >= 0){
        buffer[n] = '\0';
        printf("\nFile content:\n%s", buffer);
    }
    close(fd);
    return 0;
}