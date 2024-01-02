/*
** EPITECH PROJECT, 2023
** B-MUL-100-LYN-1-1-myhunter-florian.reynaud
** File description:
** main
*/
#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../include/my.h"
#include "../include/mylist.h"
#include "../include/my_radar.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

static void put_description(void)
{
    my_putstr("HUNTER\n");
    my_putstr("\n");
    my_putstr("kill the most amount of ducks\n");
    my_putstr("\n");
    my_putstr("COMMANDS:\n");
    my_putstr("    -Right click = SHOOT\n");
    my_putstr("    -Left click / R = RELOAD\n");
    my_putstr("    -Enter = CONTINUE\n");
}

char *get_file_buff(char *file_path)
{
    int fd;
    struct stat sb;
    char *buff;
    int size;
    int read_return;

    fd = open(file_path, O_RDONLY);
    if (fd < 0 || lstat(file_path, &sb) < 0){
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

int main(int ac, char **av)
{
    int return_code = 84;

    if (ac == 2 && my_strcmp(av[1], "-h") == 0){
        put_description();
    } else if (ac == 2){
        return_code = do_simulation();
    }
    return return_code;
}
