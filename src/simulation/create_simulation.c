/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** create_simulation
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"

simulation_t create_simulation(void)
{
    simulation_t simu;

    simu.planes = NULL;
    simu.blueprint_planes = NULL;
    simu.towers = NULL;
    simu.clock = sfClock_create();
    simu.show_hitboxes = 1;
    simu.show_sprites = 1;
    simu.id_plane = 0;
    return simu;
}
