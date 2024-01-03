/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** destroy_tower
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>

void destroy_tower(tower_t *tower)
{
    sfSprite_destroy(tower->sprite);
    sfTexture_destroy(tower->texture);
    sfCircleShape_destroy(tower->area);
    free(tower);
}

void destroy_tower_list(linked_list_t *towers)
{
    linked_list_t *current = towers;
    linked_list_t *next;
    tower_t *tower;

    while (current != NULL){
        next = current->next;
        tower = (tower_t *)current->data;
        destroy_tower(tower);
        delete_node(&towers, NULL, next);
        current = current->next;
        }
    towers = NULL;
}
