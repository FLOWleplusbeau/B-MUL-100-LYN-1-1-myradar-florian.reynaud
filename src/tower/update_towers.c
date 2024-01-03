/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** update_towers
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>

static void draw_tower(sfRenderWindow *window, tower_t *tower,
    simulation_t *simu)
{
    if (simu->show_sprites)
        sfRenderWindow_drawSprite(window, tower->sprite, NULL);
    if (simu->show_hitboxes)
        sfRenderWindow_drawCircleShape(window, tower->area, NULL);
}

void update_towers(sfRenderWindow *window, simulation_t *simu)
{
    tower_t *tower;
    linked_list_t *towers = simu->towers;

    while (towers != NULL) {
        tower = (tower_t *)towers->data;
        draw_tower(window, tower, simu);
        towers = towers->next;
    }
}
