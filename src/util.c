#include "../include/util.h"

// Setup for compression.
node_t **setup(char *file)
{
    int ch = 0, fd;
    fd = open(file, O_RDONLY , 0644);
    if (fd < 0) {
        fprintf(stderr, "%s: ", file);
        perror("open");
        return NULL;
    }
    // Create the character frequency map.
    node_t **freqmap = calloc(MAP_SIZE, sizeof(node_t *));
    if (freqmap == NULL)
        return NULL;
    for (int i = 0; i < MAP_SIZE; i++) {
        freqmap[i] = get_node(i);
        if (freqmap[i] == NULL) {
            for (int j = 0; j < i; j++)
                free(freqmap[j]);
            free(freqmap);
            return NULL;
        }
    }
    // Populate the character frequency map.
    while (read(fd, &ch, sizeof(char)) == sizeof(char))
        freqmap[ch]->freq++;
    return freqmap;
}

// Compress the contents of the file with huffman algo.
int compress(char *cfile)
{
    int fd;
    if (cfile) {
        fd = open(cfile, O_CREAT | O_WRONLY, 0644);

        // Perform compression.
        char *msg = "hello, world\n";
        if ((size_t)write(fd, msg, strlen(msg) * sizeof(char)) != strlen(msg)) {
            close(fd);
            return WRITE_ERR;
        }
        close(fd);
        return SUCCESS;
    }
    return FILE_NULL;
}

