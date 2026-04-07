#include "../include/util.h"

// Setup for compression.
int setup(char *file)
{
    int buff, fd;
    fd = open(file, O_RDONLY , 0644);
    if (fd < 0) {
        fprintf(stderr, "%s: ", file);
        perror("open");
        return errno;
    }
    int freq[T_CHARS];
    memset(freq, 0, sizeof(freq));

    if (read(fd, &buff, sizeof(char)) != 1) {
        perror("read");
        return errno;
    }
    freq[buff]++;
    return 0;
}

// Compress the contents of the file with huffman algo.
int compress(char *cfile)
{
    int fd;
    if (cfile) {
        fd = open(cfile, O_CREAT | O_WRONLY, 0644);

        // Perform compression.
        char *msg = "hello, world\n";
        if (write(fd, msg, strlen(msg) * sizeof(char)) != strlen(msg)) {
            close(fd);
            return WRITE_ERR;
        }
        close(fd);
        return SUCCESS;
    }
    return FILE_NULL;
}

