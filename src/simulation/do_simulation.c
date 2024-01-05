/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** do_sim
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

static sfRenderWindow *create_window(void)
{
    sfVideoMode mode = {WINDOW_LENGTH, WINDOW_HEIGTH, 32};
    sfRenderWindow *window;
    sfVector2i pos;

    pos.x = 0;
    pos.y = 0;
    window = sfRenderWindow_create(mode, "bsRadar", sfClose | sfResize, 0);
    sfRenderWindow_setPosition(window, pos);
    sfRenderWindow_setFramerateLimit(window, 60);
    return window;
}

static background_t *create_background(void)
{
    background_t *bg = malloc(sizeof(background_t));

    bg->texture = sfTexture_createFromFile("assets/map.jpg", NULL);
    bg->sprite = sfSprite_create();
    sfSprite_setTexture(bg->sprite, bg->texture, sfTrue);
    return bg;
}

int do_simulation(char *filepath)
{
    sfRenderWindow *window = create_window();
    background_t *bg = create_background();
    sfEvent event;
    simulation_t simu = create_simulation();
    char *file_buff = get_file_buff(filepath);

    if (file_buff[0] == '\0'){
        my_putstr_error("Error: Could not read file\n");
        return 84;
    }
    if (create_entities(file_buff, &simu) != 0){
        my_putstr_error("Error: File is invalid\n");
        return 84;
    }
    free(file_buff);
    simulation_loop(window, &event, bg->sprite, &simu);
    destroy_simulation(bg, &simu);
    sfRenderWindow_destroy(window);
    return 0;
}
