/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** destroy_simulation
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>

void destroy_simulation(background_t *bg, simulation_t *simu)
{
    sfTexture_destroy(bg->texture);
    sfSprite_destroy(bg->sprite);
    destroy_plane_list(simu->planes);
    destroy_tower_list(simu->towers);
    sfClock_destroy(simu->clock);
    free(bg);
}
