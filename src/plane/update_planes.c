/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** update_planes
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>

void draw_plane(sfRenderWindow *window, plane_t *plane,
    simulation_t *simu)
{
    if (simu->show_sprites)
        sfRenderWindow_drawSprite(window, plane->sprite, NULL);
    if (simu->show_hitboxes)
        sfRenderWindow_drawRectangleShape(window, plane->hitbox, NULL);
}

void update_plane(plane_t *plane)
{
    sfVector2f offset;
    sfVector2f pos;

    offset.x = plane->direction.x * plane->speed;
    offset.y = plane->direction.y * plane->speed;
    sfSprite_move(plane->sprite, offset);
    sfRectangleShape_move(plane->hitbox, offset);
    pos = sfSprite_getPosition(plane->sprite);
}

void update_planes(sfRenderWindow *window, simulation_t *simu)
{
    plane_t *plane;
    linked_list_t *planes = simu->planes;

    while (planes != NULL) {
        plane = (plane_t *)planes->data;
        update_plane(plane);
        draw_plane(window, plane, simu);
        planes = planes->next;
    }
}
