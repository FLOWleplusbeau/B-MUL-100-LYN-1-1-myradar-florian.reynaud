/*
** EPITECH PROJECT, 2024
** B-MUL-100-LYN-1-1-myradar-florian.reynaud
** File description:
** create_entities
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

static int get_length_word_array(char **word_array)
{
    int length = 0;

    while (word_array[length] != NULL) {
        length++;
    }
    return length;
}

static int create_start_plane(char **word_array, int *i, simulation_t *simu,
    int word_array_length)
{
    plane_blueprint_t plane;

    if (*i + 6 >= word_array_length)
        return 84;
    for (int j = 1; j < 7; j++){
        if (!my_str_isnum(word_array[*i + j])) {
            return 84;
        }
    }
    plane.start_pos.x = my_getnbr(word_array[*i + 1]);
    plane.start_pos.y = my_getnbr(word_array[*i + 2]);
    plane.end_pos.x = my_getnbr(word_array[*i + 3]);
    plane.end_pos.y = my_getnbr(word_array[*i + 4]);
    plane.speed = my_getnbr(word_array[*i + 5]);
    plane.start_time = my_getnbr(word_array[*i + 6]);
    *i += 7;
    create_blueprint_plane(simu, plane);
    return 0;
}

static int create_start_tower(char **word_array, int *i, simulation_t *simu,
    int word_array_length)
{
    sfVector2f pos;
    int radius;

    if (*i + 3 >= word_array_length)
        return 84;
    for (int j = 1; j < 4; j++){
        if (!my_str_isnum(word_array[*i + j])) {
            return 84;
        }
    }
    pos.x = my_getnbr(word_array[*i + 1]);
    pos.y = my_getnbr(word_array[*i + 2]);
    radius = my_getnbr(word_array[*i + 3]);
    *i += 4;
    create_tower(simu, pos, radius);
    return 0;
}

static void free_word_array(char **word_array)
{
    for (int i = 0; word_array[i] != NULL; i++) {
        free(word_array[i]);
    }
    free(word_array);
}

static int create_entitie(char **word_array, int *i, simulation_t *simu,
    int word_array_length)
{
    if (my_strcmp(word_array[*i], "A") == 0)
        return create_start_plane(word_array, i, simu, word_array_length);
    if (my_strcmp(word_array[*i], "T") == 0)
        return create_start_tower(word_array, i, simu, word_array_length);
}

int create_entities(char *file_buff, simulation_t *simu)
{
    int rv = 0;
    char **word_array = my_str_to_word_array(file_buff);
    int word_array_length = get_length_word_array(word_array);
    int i = 0;

    while (i < word_array_length && rv == 0) {
        if (my_strcmp(word_array[i], "A") != 0 &&
            my_strcmp(word_array[i], "T") != 0) {
            return 84;
        }
        rv = create_entitie(word_array, &i, simu, word_array_length);
    }
    free_word_array(word_array);
    return rv;
}
