/*
** EPITECH PROJECT, 2024
** B-MUL-100-LYN-1-1-myradar-florian.reynaud
** File description:
** planes.collision
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

static rectangle_t create_rect_from_plane(plane_t *plane)
{
    rectangle_t rect;

    rect.width = sfRectangleShape_getSize(plane->hitbox).x;
    rect.height = sfRectangleShape_getSize(plane->hitbox).y;
    rect.x = sfRectangleShape_getPosition(plane->hitbox).x - (rect.width / 2);
    rect.y = sfRectangleShape_getPosition(plane->hitbox).y - (rect.height / 2);
    return rect;
}

static int are_planes_colliding(plane_t *plane1, plane_t *plane2)
{
    rectangle_t rect1 = create_rect_from_plane(plane1);
    rectangle_t rect2 = create_rect_from_plane(plane2);

    if ((rect1.x + rect1.width) < rect2.x ||
        (rect2.x + rect2.width) < rect1.x) {
        return 0;
    }
    if ((rect1.y + rect1.height) < rect2.y ||
        (rect2.y + rect2.height) < rect1.y) {
        return 0;
    }
    return 1;
}

static float get_distance_plane_tower(plane_t *plane, tower_t *tower)
{
    sfVector2f p_pos = sfRectangleShape_getPosition(plane->hitbox);
    sfVector2f t_pos = sfCircleShape_getPosition(tower->area);

    return sqrt(pow(p_pos.x - t_pos.x, 2) + pow(p_pos.y - t_pos.y, 2));
}

static int is_plane_in_safe_area_step(plane_t *plane, tower_t *tower)
{
    float distance = get_distance_plane_tower(plane, tower);
    float radius = sfCircleShape_getRadius(tower->area);

    if (distance <= radius){
        return 1;
    }
    return 0;
}

int is_plane_in_safe_area(plane_t *plane, linked_list_t **towers)
{
    linked_list_t *current = *towers;
    linked_list_t *next;
    tower_t *tower;

    while (current != NULL){
        next = current->next;
        tower = (tower_t *)current->data;
        if (is_plane_in_safe_area_step(plane, tower))
            return 1;
        current = current->next;
    }
    return 0;
}

static int planes_collision_step(linked_list_t **planes,
    linked_list_t **towers, plane_t *plane1)
{
    linked_list_t *current = *planes;
    linked_list_t *next;
    plane_t *plane2;

    while (current != NULL){
        next = current->next;
        plane2 = (plane_t *)current->data;
        if (plane1->id != plane2->id &&
            !is_plane_in_safe_area(plane2, towers) &&
            are_planes_colliding(plane1, plane2)){
            plane2->alive = 0;
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void planes_collision(linked_list_t **planes, linked_list_t **towers)
{
    linked_list_t *current = *planes;
    linked_list_t *next;
    plane_t *plane;

    while (current != NULL){
        next = current->next;
        plane = (plane_t *)current->data;
        if (!is_plane_in_safe_area(plane, towers) &&
            planes_collision_step(planes, towers, plane))
            plane->alive = 0;
        current = current->next;
    }
}
