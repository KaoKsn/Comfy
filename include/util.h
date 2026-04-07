#pragma once

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define T_CHARS 26

#define SUCCESS 0
#define FILE_NULL 1
#define CREAT_ERR 2
#define WRITE_ERR 3

int setup(char *file);
int compress(char *cfile);




