#include "header.h"

void red_error(int fd, char *str)
{
    if (fd != -1)
        close(fd);
    perror(str);
    exit(1);
}