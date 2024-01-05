/*
** EPITECH PROJECT, 2024
** B-MUL-100-LYN-1-1-myradar-florian.reynaud
** File description:
** read_file
*/

#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

char *get_file_buff(char *file_path)
{
    int fd;
    char *buff;
    struct stat sb;
    int size;
    int read_return;

    fd = open(file_path, O_RDONLY);
    if (fd < 0 || stat(file_path, &sb) < 0) {
        buff = malloc(1);
        buff[0] = '\0';
        return buff;
    }
    size = sb.st_size;
    buff = malloc(size + 1);
    read_return = read(fd, buff, size);
    buff[read_return] = '\0';
    close(fd);
    return buff;
}
