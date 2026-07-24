# Question 3 Explanation

**Command Executed:** `gcc file_utility.c -o file_utility && ./file_utility`

**Observation:**
The C program successfully utilized low-level Linux system calls instead of standard C library functions (`fopen`, `fread`, etc.). It created a file `employees.dat`, wrote 3 fixed-size records, used random access to jump to and read specific records, updated a record in the middle of the file without touching the others, and successfully read the updated data back.

**How the System Calls Contribute to the Solution:**
- **`open()`:** Used with specific flags (`O_CREAT | O_WRONLY | O_TRUNC` for creation, `O_RDONLY` for reading, `O_WRONLY` for updating) to obtain a file descriptor. It provides fine-grained control over file access modes at the kernel level.
- **`write()`:** Takes the file descriptor and a memory buffer, writing a precise number of bytes (fixed `RECORD_SIZE`) directly to the file. This predictability allows structured storage.
- **`read()`:** Fetches a precise number of bytes from the current file pointer location into a buffer.
- **`lseek()`:** This is the core of the efficiency. Instead of parsing the entire file line-by-line, `lseek()` adjusts the file descriptor's read/write offset directly (using `index * RECORD_SIZE`). This allows instant O(1) random access to any record to both retrieve and update data.
- **`close()`:** Releases the file descriptor back to the kernel, ensuring buffers are flushed and resources are properly freed after operations.
