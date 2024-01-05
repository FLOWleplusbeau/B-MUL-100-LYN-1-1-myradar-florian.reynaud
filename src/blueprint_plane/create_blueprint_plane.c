/*
** EPITECH PROJECT, 2024
** B-MUL-100-LYN-1-1-myradar-florian.reynaud
** File description:
** create_blueprint_plane
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>
#include <math.h>

void create_blueprint_plane(simulation_t *simu, plane_blueprint_t temp_plane)
{
    plane_blueprint_t *plane = malloc(sizeof(plane_blueprint_t));

    plane->start_pos = temp_plane.start_pos;
    plane->end_pos = temp_plane.end_pos;
    plane->speed = temp_plane.speed;
    plane->start_time = temp_plane.start_time;
    push_to_list(&simu->blueprint_planes, plane);
}
