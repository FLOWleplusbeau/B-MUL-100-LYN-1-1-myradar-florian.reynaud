/*
** EPITECH PROJECT, 2023
** B-CPE-110-LYN-1-1-bsorganized-florian.reynaud
** File description:
** linked_list
*/

#include "../include/my.h"
#include "../include/mylist.h"
#include <stddef.h>
#include <stdlib.h>

void push_to_list(linked_list_t **begin, void *data)
{
    linked_list_t *new_node = malloc(sizeof(linked_list_t));

    new_node->data = data;
    new_node->next = *begin;
    *begin = new_node;
}

void display_list(linked_list_t *begin, void (*disp_fct)())
{
    linked_list_t *tmp = begin;

    while (tmp != NULL){
        disp_fct(tmp->data);
        tmp = tmp->next;
    }
    my_putchar('\n');
}

void delete_node(linked_list_t **begin,
    linked_list_t *prev, linked_list_t *next)
{
    if (prev == NULL){
        *begin = next;
    } else {
        prev->next = next;
    }
}

void delete_in_list(linked_list_t **begin, void const *ref, int (*cmp_fct)())
{
    linked_list_t *current = *begin;
    linked_list_t *next;
    linked_list_t *prev = NULL;

    while (current != NULL){
        next = current->next;
        if ((*cmp_fct)(current->data, ref)){
            free(current);
            delete_node(begin, prev, next);
        } else {
            prev = current;
        }
        current = next;
    }
}
