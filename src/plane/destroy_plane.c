/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** destroy_plane
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>

void destroy_plane(plane_t *plane)
{
    sfSprite_destroy(plane->sprite);
    sfTexture_destroy(plane->texture);
    sfRectangleShape_destroy(plane->hitbox);
    free(plane);
}

void destroy_plane_list(linked_list_t *planes)
{
    linked_list_t *current = planes;
    linked_list_t *next;
    plane_t *plane;

    while (current != NULL){
        next = current->next;
        plane = (plane_t *)current->data;
        destroy_plane(plane);
        delete_node(&planes, NULL, next);
        current = current->next;
        }
    planes = NULL;
}

void destroy_plane_by_id(linked_list_t **planes, int id)
{
    linked_list_t *current = *planes;
    linked_list_t *next;
    linked_list_t *prev = NULL;
    plane_t *plane;

    while (current != NULL){
        next = current->next;
        plane = (plane_t *)current->data;
        if (plane->id == id){
            destroy_plane(plane);
            free(current);
            delete_node(planes, prev, next);
        } else {
            prev = current;
        }
        current = next;
    }
}

void destroy_dead_planes(linked_list_t **planes)
{
    linked_list_t *current = *planes;
    linked_list_t *next;
    linked_list_t *prev = NULL;
    plane_t *plane;

    while (current != NULL){
        next = current->next;
        plane = (plane_t *)current->data;
        if (plane->alive == 0){
            destroy_plane(plane);
            free(current);
            delete_node(planes, prev, next);
        } else {
            prev = current;
        }
        current = next;
    }
}
