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

static char *get_file_buff(char *file_path)
{
    int fd;
    char *buff;
    int size;
    int read_return;

    fd = open(file_path, O_RDONLY);
    if (fd < 0) {
        buff = malloc(1);
        buff[0] = '\0';
        return buff;
    }
    buff = malloc(size + 1);
    read_return = read(fd, buff, size);
    buff[read_return] = '\0';
    close(fd);
    return buff;
}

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
    sfVector2f start_pos;
    sfVector2f end_pos;
    int speed;

    if (*i + 6 >= word_array_length){
        return 84;
    }
    start_pos.x = my_getnbr(word_array[*i + 1]);
    start_pos.y = my_getnbr(word_array[*i + 2]);
    end_pos.x = my_getnbr(word_array[*i + 3]);
    end_pos.y = my_getnbr(word_array[*i + 4]);
    speed = my_getnbr(word_array[*i + 5]);
    *i += 7;
    create_plane(simu, start_pos, end_pos, speed);
    return 0;
}

static int create_start_tower(char **word_array, int *i, simulation_t *simu,
    int word_array_length)
{
    sfVector2f pos;
    int radius;

    if (*i + 3 >= word_array_length){
        return 84;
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

int create_entities(char *filepath, simulation_t *simu)
{
    int rv = 0;
    char **word_array = my_str_to_word_array(get_file_buff(filepath));
    int word_array_length = get_length_word_array(word_array);
    int i = 0;

    while (i < word_array_length) {
        if (my_strcmp(word_array[i], "A") != 0 &&
            my_strcmp(word_array[i], "T") != 0) {
            return 84;
        }
        if (my_strcmp(word_array[i], "A") == 0)
            rv = create_start_plane(word_array, &i, simu, word_array_length);
        if (my_strcmp(word_array[i], "T") == 0)
            rv = create_start_tower(word_array, &i, simu, word_array_length);
        if (rv != 0)
            break;
    }
    free_word_array(word_array);
    return rv;
}
