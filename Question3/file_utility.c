#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define SIZE 64

int main() {
    int fd;
    char rec1[SIZE] = "ID: 1, Name: John, Dept: IT                                  \n";
    char rec2[SIZE] = "ID: 2, Name: Mary, Dept: HR                                  \n";
    
    // Create file
    fd = open("data.txt", O_CREAT | O_WRONLY | O_TRUNC, 0644);
    write(fd, rec1, SIZE);
    write(fd, rec2, SIZE);
    close(fd);
    
    // Read record 2
    fd = open("data.txt", O_RDONLY);
    lseek(fd, 1 * SIZE, SEEK_SET);
    char buf[SIZE + 1];
    memset(buf, 0, sizeof(buf));
    read(fd, buf, SIZE);
    printf("Read: %s", buf);
    close(fd);
    
    // Update record 1
    fd = open("data.txt", O_WRONLY);
    lseek(fd, 0 * SIZE, SEEK_SET);
    char new_rec[SIZE] = "ID: 1, Name: John, Dept: Finance                             \n";
    write(fd, new_rec, SIZE);
    close(fd);
    
    return 0;
}
