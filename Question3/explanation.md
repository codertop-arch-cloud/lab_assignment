**Commands used:**
`gcc file_utility.c -o file_utility`
`./file_utility`

**What I did and observed:**
I wrote a program using Linux system calls instead of standard libraries. I used `open()` with flags like `O_CREAT` and `O_WRONLY` to make the file and get a file descriptor, and `write()` to insert some fixed-size text. I found that by using fixed sizes for records, I could use `lseek()` to jump straight to a specific byte offset. This makes it really efficient because I didn't have to read the whole file to find a record; I could just `read()` or `write()` exactly where the pointer was moved to. Finally, I made sure to `close()` the file descriptors when I was done.
