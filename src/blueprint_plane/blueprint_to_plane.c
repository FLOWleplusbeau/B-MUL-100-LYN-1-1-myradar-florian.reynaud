/*
** EPITECH PROJECT, 2024
** B-MUL-100-LYN-1-1-myradar-florian.reynaud
** File description:
** blueprint_to_plane
*/
#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>
#include <math.h>

void blueprint_to_plane(simulation_t *simu,
    linked_list_t **blueprint_planes)
{
    linked_list_t *current = *blueprint_planes;
    linked_list_t *next;
    linked_list_t *prev = NULL;
    plane_blueprint_t *plane;
    int time = (int)sfTime_asSeconds(sfClock_getElapsedTime(simu->clock));

    while (current != NULL){
        next = current->next;
        plane = (plane_blueprint_t *)current->data;
        if (plane->start_time <= time){
            create_plane(simu, plane->start_pos, plane->end_pos, plane->speed);
            free(current);
            delete_node(blueprint_planes, prev, next);
        } else {
            prev = current;
        }
        current = next;
    }
}
