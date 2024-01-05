/*
** EPITECH PROJECT, 2024
** B-MUL-100-LYN-1-1-myradar-florian.reynaud
** File description:
** planes_has_arrived
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>
#include <math.h>

static int arrived_x(plane_t *plane, sfVector2f pos)
{
    if (plane->direction.x < 0 && pos.x <= plane->end_pos.x)
        return 1;
    if (plane->direction.x > 0 && pos.x >= plane->end_pos.x)
        return 1;
    if (plane->direction.x == 0)
        return 1;
    return 0;
}

static int arrived_y(plane_t *plane, sfVector2f pos)
{
    if (plane->direction.y < 0 && pos.y <= plane->end_pos.y)
        return 1;
    if (plane->direction.y > 0 && pos.y >= plane->end_pos.y)
        return 1;
    if (plane->direction.y == 0)
        return 1;
    return 0;
}

int plane_has_arrived(plane_t *plane)
{
    sfVector2f plane_pos = sfSprite_getPosition(plane->sprite);

    if (arrived_x(plane, plane_pos) && arrived_y(plane, plane_pos))
        return 1;
    return 0;
}

void planes_has_arrived(linked_list_t **planes)
{
    linked_list_t *current = *planes;
    linked_list_t *next;
    linked_list_t *prev = NULL;
    plane_t *plane;

    while (current != NULL){
        next = current->next;
        plane = (plane_t *)current->data;
        if (plane_has_arrived(plane)){
            destroy_plane(plane);
            free(current);
            delete_node(planes, prev, next);
        } else {
            prev = current;
        }
        current = next;
    }
}
