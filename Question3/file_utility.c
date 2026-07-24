#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define RECORD_SIZE 100
#define FILENAME "employees.dat"

// Function to create a file and write initial records
void create_and_write() {
    // open() creates the file if it doesn't exist, truncates it if it does, and opens for writing
    int fd = open(FILENAME, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd < 0) {
        perror("Error creating file");
        exit(1);
    }
    
    // Fixed-size records allow for easy calculation of offsets later
    char record1[RECORD_SIZE] = "ID: 101, Name: Alice Smith, Dept: Engineering   \n";
    char record2[RECORD_SIZE] = "ID: 102, Name: Bob Jones, Dept: Marketing       \n";
    char record3[RECORD_SIZE] = "ID: 103, Name: Charlie Brown, Dept: Sales       \n";
    
    // write() system call writes the exact number of bytes
    write(fd, record1, RECORD_SIZE);
    write(fd, record2, RECORD_SIZE);
    write(fd, record3, RECORD_SIZE);
    
    close(fd); // Always close the file descriptor when done
    printf("Successfully created and populated %s.\n", FILENAME);
}

// Function to retrieve a record from any location efficiently
void read_record(int record_index) {
    // open() for reading only
    int fd = open(FILENAME, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file for reading");
        return;
    }
    
    // lseek() moves the file pointer to the exact byte offset of the desired record
    // offset = index * RECORD_SIZE. SEEK_SET means relative to the beginning of the file.
    off_t offset = lseek(fd, record_index * RECORD_SIZE, SEEK_SET);
    if (offset < 0) {
        perror("Error seeking");
        close(fd);
        return;
    }
    
    char buffer[RECORD_SIZE + 1];
    memset(buffer, 0, sizeof(buffer));
    
    // read() fetches exactly one record's worth of data from the new pointer location
    ssize_t bytes_read = read(fd, buffer, RECORD_SIZE);
    if (bytes_read > 0) {
        printf("Retrieved Record %d: %s", record_index, buffer);
    } else {
        printf("Failed to retrieve Record %d (EOF or error).\n", record_index);
    }
    
    close(fd);
}

// Function to update a specific record without rewriting the entire file
void update_record(int record_index, const char *new_data) {
    // open() for writing without O_TRUNC (so we don't erase existing data)
    int fd = open(FILENAME, O_WRONLY);
    if (fd < 0) {
        perror("Error opening file for writing");
        return;
    }
    
    // lseek() to the exact location of the record we want to overwrite
    if (lseek(fd, record_index * RECORD_SIZE, SEEK_SET) < 0) {
        perror("Error seeking");
        close(fd);
        return;
    }
    
    char buffer[RECORD_SIZE];
    memset(buffer, ' ', RECORD_SIZE - 1); // Pad with spaces to maintain fixed size
    buffer[RECORD_SIZE - 1] = '\n';
    
    // Copy the new string into our fixed-size buffer
    strncpy(buffer, new_data, strlen(new_data) < RECORD_SIZE - 1 ? strlen(new_data) : RECORD_SIZE - 1);
    
    // write() will overwrite the existing bytes starting at the lseek offset
    if (write(fd, buffer, RECORD_SIZE) != RECORD_SIZE) {
        perror("Error writing updated record");
    } else {
        printf("Successfully updated Record %d.\n", record_index);
    }
    
    close(fd);
}

int main() {
    printf("--- 1. Creating File and Writing Records ---\n");
    create_and_write();
    
    printf("\n--- 2. Retrieving Specific Records (Random Access) ---\n");
    read_record(0);
    read_record(2);
    
    printf("\n--- 3. Updating Record 1 ---\n");
    update_record(1, "ID: 102, Name: Bob Jones, Dept: Human Resources");
    
    printf("\n--- 4. Retrieving Updated Record ---\n");
    read_record(1);
    
    return 0;
}
