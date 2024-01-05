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

int main(int ac, char **av)
{
    int return_code = 84;

    if (ac == 2 && my_strcmp(av[1], "-h") == 0){
        put_description();
    }
    if (ac != 2){
        my_putstr_error("Error: Program take exactly one parameter\n");
        return 84;
    }
    return_code = do_simulation(av[1]);
    return return_code;
}
