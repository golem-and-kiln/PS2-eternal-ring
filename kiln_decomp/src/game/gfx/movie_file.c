/* Movie IOP module loading and host/CD file size helpers. */
#include "gfx/movie.h"
#include <eekernel.h>
#include <sifdev.h>
#include <sifrpc.h>
#include <stdio.h>

void Movie_LoadModule(const char *path) {
    if (sceSifLoadModule(path, 0, movie_empty_arg) < 0) {
        printf("Cannot load '%s'\n", path);
        Exit(1);
    }
    printf("load '%s'\n", path);
}

int Movie_OpenFileWithSize(char *path, int *size) {
    int file_fd = sceOpen((u8 *)path, 1);

    if (file_fd < 0) {
        printf("Cannot open '%s'\n", path);
        return file_fd;
    }
    *size = sceLseek(file_fd, 0, 2);
    if (*size < 0) {
        printf("sceLseek() fails (%s): %d\n", path, *size);
        sceClose(file_fd);
        return -1;
    }
    if (sceLseek(file_fd, 0, 0) < 0) {
        printf("sceLseek() fails (%s)\n", path);
        sceClose(file_fd);
        return -1;
    }
    return file_fd;
}

char movie_empty_arg[8] = "";
