#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../include/util.h"
#include "../include/bt.h"

#define EXTENSION ".cz"

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "Usage: %s file <file>..\n", argv[0]);
    }
    int err_code = 0, size = MAP_SIZE;
    char *file;
    for (int i = 1; i < argc; i++) {
        file = argv[i];
        if (strlen(file) == PATH_MAX - strlen(EXTENSION) - 1) {
            fprintf(stderr, "Path length exceeded!\n");
            continue;
        }
        // Setup the frequency map by reading the file.
        node_t **freqmap = setup(file);
        if (freqmap == NULL) {
            fprintf(stderr, "Frequency Map Init Failed!\n");
            if (i == argc - 1)
                return 1;
            continue;
        }
        // Create the huffman tree.
        node_t *bt_root = create_bt(&freqmap, &size);
        if (bt_root == NULL) {
            fprintf(stderr, "Huffman Tree Creation Failed!\n");
            free(freqmap);
            continue;
        }
        // Compressing the file
        char *cmf = calloc(PATH_MAX, sizeof(char));
        if (cmf == NULL) {
            // NOTE: Stack alloc.
            fprintf(stderr, "Mem Alloc Failed!\n");
            continue;
        }
        strncat(cmf, file, PATH_MAX - 1);
        strncat(cmf, EXTENSION, PATH_MAX - strlen(cmf) - 1);

        err_code = compress(cmf);
        switch (err_code) {
            case SUCCESS:
                printf("Compressed %s -> %s\n", file, cmf);
                break;
            case FILE_NULL:
                fprintf(stderr, "file name string is NULL!\n");
                break;
            case CREAT_ERR:
                perror("open");
                break;
            case WRITE_ERR:
                perror("write");
                break;
            default:
                fprintf(stderr, "Compression of %s failed with %d\n", file, err_code);
        }
        // Free resources.
        free(cmf);
        freetree(bt_root);
        free(freqmap);
    }
    return 0;
}
