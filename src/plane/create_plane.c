/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** create_plane
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>
#include <math.h>

static sfRectangleShape *create_plane_hitbox(sfVector2f start_pos, float angle)
{
    sfRectangleShape *rect = sfRectangleShape_create();
    sfVector2f size;
    sfVector2f origin;

    size.x = 20;
    size.y = 20;
    origin.x = size.x / 2;
    origin.y = size.y / 2;
    sfRectangleShape_setOrigin(rect, origin);
    sfRectangleShape_setPosition(rect, start_pos);
    sfRectangleShape_setSize(rect, size);
    sfRectangleShape_setOutlineThickness(rect, 2);
    sfRectangleShape_setOutlineColor(rect, sfGreen);
    sfRectangleShape_setFillColor(rect, sfTransparent);
    return rect;
}

static void create_plane_sprite(plane_t *plane)
{
    sfVector2f origin;
    sfVector2f scale;

    plane->sprite = sfSprite_create();
    sfSprite_setTexture(plane->sprite, plane->texture, sfTrue);
    origin.x = sfTexture_getSize(plane->texture).x / 2;
    origin.y = sfTexture_getSize(plane->texture).y / 2;
    sfSprite_setOrigin(plane->sprite, origin);
    sfSprite_setPosition(plane->sprite, plane->start_pos);
    scale.x = 0.2;
    scale.y = 0.2;
    sfSprite_setScale(plane->sprite, scale);
    sfSprite_setRotation(plane->sprite, plane->angle * (180 / 3.14));
}

static sfVector2f create_direction(sfVector2f start_pos, sfVector2f end_pos)
{
    sfVector2f direction;
    float norme;

    direction.x = end_pos.x - start_pos.x;
    direction.y = end_pos.y - start_pos.y;
    norme = (direction.x * direction.x) + (direction.y * direction.y);
    norme = sqrtf(norme);
    direction.x = direction.x / norme;
    direction.y = direction.y / norme;
    return direction;
}

void create_plane(simulation_t *simu, sfVector2f start_pos, sfVector2f end_pos,
    int speed)
{
    plane_t *plane = malloc(sizeof(plane_t));

    plane->start_pos = start_pos;
    plane->end_pos = end_pos;
    plane->speed = speed;
    plane->direction = create_direction(plane->start_pos, plane->end_pos);
    plane->angle = atan2(plane->direction.y, plane->direction.x);
    plane->hitbox = create_plane_hitbox(plane->start_pos, plane->angle);
    plane->texture = sfTexture_createFromFile("assets/plane.png", NULL);
    plane->id = simu->id_plane;
    simu->id_plane += 1;
    plane->alive = 1;
    create_plane_sprite(plane);
    push_to_list(&simu->planes, plane);
}
