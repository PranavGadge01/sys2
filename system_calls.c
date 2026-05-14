// Q3 - SET A: Copy File Using System Calls Only (open/read/write/close)

#include <stdio.h>
#include <fcntl.h>       // open() flags
#include <unistd.h>      // read(), write(), close()
#include <sys/stat.h>    // stat() for file size

int main_setA_Q3() {     // rename to main() when running

    int src, dst;                    // file descriptors
    char buf[1024];                  // read buffer
    int bytes;                       // bytes read each time

    // open source file for reading
    src = open("source.txt", O_RDONLY);
    if (src < 0) {                   // open failed
        perror("Error opening source");
        return 1;
    }

    // create destination file (or overwrite)
    dst = open("dest.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dst < 0) {                   // open failed
        perror("Error opening dest");
        close(src);                  // close source before exit
        return 1;
    }

    // read chunks and write to dest
    while ((bytes = read(src, buf, sizeof(buf))) > 0) {
        if (write(dst, buf, bytes) != bytes) {   // write failed
            perror("Error writing");
            close(src);
            close(dst);
            return 1;
        }
    }

    if (bytes < 0) perror("Error reading");  // read error

    close(src);   // close source
    close(dst);   // close destination

    // verify copy using stat()
    struct stat s1, s2;
    stat("source.txt", &s1);         // get source size
    stat("dest.txt",   &s2);         // get dest size

    if (s1.st_size == s2.st_size)    // sizes match
        printf("Copy successful. Size: %ld bytes\n", s1.st_size);
    else
        printf("Copy mismatch! src=%ld dst=%ld\n", s1.st_size, s2.st_size);

    return 0;
}































































// Q3 - SET B: Parent & Child Write to File Using fork()


#include <stdio.h>
#include <unistd.h>      // fork(), getpid(), getppid()
#include <fcntl.h>       // open()
#include <sys/wait.h>    // wait()
#include <string.h>      // strlen()

int main_setB_Q3() {     // rename to main() when running

    int fd;              // file descriptor
    pid_t pid;           // process id

    pid = fork();        // create child process

    if (pid < 0) {                       // fork failed
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // --- child process ---
        printf("Child PID: %d, Parent PID: %d\n", getpid(), getppid());

        fd = open("attend.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (fd < 0) { perror("child open"); return 1; }

        char *msg = "Child attended\n";
        write(fd, msg, strlen(msg));     // child writes entry
        close(fd);                       // close file
    }
    else {
        // --- parent process ---
        wait(NULL);                      // wait for child to finish

        printf("Parent PID: %d\n", getpid());

        fd = open("attend.txt", O_WRONLY | O_CREAT | O_APPEND, 0644);
        if (fd < 0) { perror("parent open"); return 1; }

        char *msg = "Parent attended\n";
        write(fd, msg, strlen(msg));     // parent writes entry
        close(fd);                       // close file
    }

    return 0;
}




// =============================================================
// Q3 - SET C: Pipe Between Parent & Child, Child Uppercases Message
// =============================================================

#include <stdio.h>
#include <unistd.h>      // pipe(), fork(), read(), write()
#include <ctype.h>       // toupper()
#include <string.h>      // strlen()

int main_setC_Q3() {     // rename to main() when running

    int fd[2];           // fd[0]=read end, fd[1]=write end
    pid_t pid;
    char msg[] = "Hello from parent";   // message to send
    char buf[100];                       // receive buffer

    if (pipe(fd) < 0) {                  // create pipe
        perror("pipe failed");
        return 1;
    }

    pid = fork();        // create child

    if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (pid == 0) {
        // --- child: read and uppercase ---
        close(fd[1]);                    // child closes write end
        int n = read(fd[0], buf, sizeof(buf));  // read from pipe
        close(fd[0]);                    // close read end

        // convert each char to uppercase
        for (int i = 0; i < n; i++)
            buf[i] = toupper(buf[i]);    // uppercase each char

        printf("Child received: %s\n", buf);   // print result
    }
    else {
        // --- parent: write to pipe ---
        close(fd[0]);                    // parent closes read end
        write(fd[1], msg, strlen(msg));  // write message
        close(fd[1]);                    // close write end (signals EOF)
    }

    return 0;
}










































































// =============================================================
// EXPLANATION
// =============================================================
/*
SET A - File Copy with System Calls:
  open() opens a file and returns a file descriptor (small integer).
  read() reads bytes from fd into a buffer; returns count of bytes read.
  write() writes bytes from buffer to fd.
  close() releases the file descriptor.
  stat() fills a struct with file info — we use st_size to compare sizes.
  We loop read/write until read() returns 0 (EOF) or <0 (error).

SET B - fork() with File Writing:
  fork() creates a copy of the current process. Returns 0 in child, child's PID in parent.
  getpid() = current process ID. getppid() = parent's process ID.
  wait(NULL) in parent blocks until child finishes — avoids race on the file.
  O_APPEND ensures both writes go to end of file without overwriting.

SET C - Pipe + Uppercase:
  pipe(fd) creates a one-way channel: write to fd[1], read from fd[0].
  After fork(), each process closes the end it doesn't use — good practice.
  The parent writes the string into fd[1].
  Child reads from fd[0], loops through each byte and applies toupper().
  Closing fd[1] in parent sends EOF so child's read() knows to stop.
*/
