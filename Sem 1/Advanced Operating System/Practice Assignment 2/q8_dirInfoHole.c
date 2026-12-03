/*
Write a C program to read the current directory and display names, size, and type of files. 
Display the total number of files in the current directory. Also create a file with a hole in the current directory
*/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>

int main(){
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    int count = 0, fd;
    
    dir = opendir(".");
    if(dir == NULL){
        printf("Directory opening failed\n");
        return 1;
    }
    
    printf("Filename\tSize\tType\n");
    while((entry = readdir(dir)) != NULL){
        if (stat(entry->d_name, &st) == -1)
            continue;
        printf("%s\t%ld bytes\t", entry->d_name, (long)st.st_size);
        if(S_ISREG(st.st_mode)){
            printf("Regular File");
            count++;
        }else if (S_ISDIR(st.st_mode))
            printf("Directory");
        else
            printf("Other");
        printf("\n");
    }
    printf("\nTotal files: %d\n", count);
    closedir(dir);
    
    fd = open("hole.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if(fd == -1){
        printf("File creation failed\n");
        return 1;
    }
    write(fd, "ABC", 3);
    lseek(fd, 5, SEEK_CUR);
    write(fd, "XYZ", 3);
    close(fd);
    printf("\nSparse file created successfully\n");
    return 0;
}