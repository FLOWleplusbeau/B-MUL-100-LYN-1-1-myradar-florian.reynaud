/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** simulation_loop
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"
#include <stdlib.h>

static void show_hitboxes_switch(simulation_t *simu)
{
    if (simu->show_hitboxes == 1) {
        simu->show_hitboxes = 0;
    } else {
        simu->show_hitboxes = 1;
    }
}

static void show_sprites_switch(simulation_t *simu)
{
    if (simu->show_sprites == 1) {
        simu->show_sprites = 0;
    } else {
        simu->show_sprites = 1;
    }
}

static void do_key_pressed(sfRenderWindow *window, sfEvent *event,
    simulation_t *simu)
{
    switch (event->key.code){
        case sfKeyEscape:
            sfRenderWindow_close(window);
            break;
        case sfKeyL:
            show_hitboxes_switch(simu);
            break;
        case sfKeyS:
            show_sprites_switch(simu);
            break;
    }
}

static int do_event(sfRenderWindow *window, sfEvent *event, simulation_t *simu)
{
    while (sfRenderWindow_pollEvent(window, event)) {
        if (event->type == sfEvtClosed)
            sfRenderWindow_close(window);
        if (event->type == sfEvtKeyPressed){
            do_key_pressed(window, event, simu);
        }
    }
}

int simulation_loop(sfRenderWindow *window, sfEvent *event, sfSprite *bg,
    simulation_t *simu)
{
    while (sfRenderWindow_isOpen(window) &&
        (simu->planes != NULL || simu->blueprint_planes != NULL)) {
        sfRenderWindow_clear(window, sfBlack);
        blueprint_to_plane(simu, &simu->blueprint_planes);
        do_event(window, event, simu);
        sfRenderWindow_drawSprite(window, bg, NULL);
        update_planes(window, simu);
        update_towers(window, simu);
        planes_has_arrived(&simu->planes);
        planes_collision(&simu->planes, &simu->towers);
        destroy_dead_planes(&simu->planes);
        sfRenderWindow_display(window);
    }
}
