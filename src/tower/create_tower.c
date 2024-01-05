/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** create_tower
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>

sfCircleShape *create_tower_area(sfVector2f pos, int radius)
{
    sfCircleShape *area = sfCircleShape_create();
    sfVector2f origin;

    radius = radius * WINDOW_LENGTH / 100;
    origin.x = radius;
    origin.y = radius;
    sfCircleShape_setOrigin(area, origin);
    sfCircleShape_setPosition(area, pos);
    sfCircleShape_setRadius(area, radius);
    sfCircleShape_setOutlineThickness(area, 2);
    sfCircleShape_setOutlineColor(area, sfBlue);
    sfCircleShape_setFillColor(area, sfTransparent);
    return area;
}

static void create_tower_sprite(tower_t *tower)
{
    sfVector2f origin;
    sfVector2f scale;

    tower->sprite = sfSprite_create();
    sfSprite_setTexture(tower->sprite, tower->texture, sfTrue);
    origin.x = sfTexture_getSize(tower->texture).x / 2;
    origin.y = sfTexture_getSize(tower->texture).y / 2;
    sfSprite_setOrigin(tower->sprite, origin);
    sfSprite_setPosition(tower->sprite, tower->pos);
    scale.x = 0.2;
    scale.y = 0.2;
    sfSprite_setScale(tower->sprite, scale);
}

void create_tower(simulation_t *simu, sfVector2f pos, int radius)
{
    tower_t *tower = malloc(sizeof(tower_t));

    tower->pos = pos;
    tower->area = create_tower_area(tower->pos, radius);
    tower->texture = sfTexture_createFromFile("assets/tower.png", NULL);
    create_tower_sprite(tower);
    push_to_list(&simu->towers, tower);
}
