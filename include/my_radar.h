/*
** EPITECH PROJECT, 2023
** bsRadar
** File description:
** radar
*/

#ifndef RADAR_H_
    #define RADAR_H_

    #define WINDOW_LENGTH 1920
    #define WINDOW_HEIGTH 1080

typedef struct background {
    sfTexture *texture;
    sfSprite *sprite;
}background_t;

typedef struct plane {
    int id;
    sfTexture *texture;
    sfSprite *sprite;
    sfRectangleShape *hitbox;
    sfVector2f start_pos;
    sfVector2f end_pos;
    sfVector2f direction;
    int speed;
    float angle;
    int alive;
}plane_t;

typedef struct plane_b {
    sfVector2f start_pos;
    sfVector2f end_pos;
    int speed;
    int start_time;
}plane_blueprint_t;

typedef struct tower {
    int id;
    sfTexture *texture;
    sfSprite *sprite;
    sfCircleShape *area;
    sfVector2f pos;
}tower_t;

typedef struct simu {
    linked_list_t *planes;
    linked_list_t *towers;
    linked_list_t *blueprint_planes;
    sfClock *clock;
    int show_hitboxes;
    int show_sprites;
    int id_plane;
}simulation_t;

typedef struct rectangle {
    float x;
    float y;
    float width;
    float height;
}rectangle_t;

int main_loop(sfRenderWindow *window, sfEvent *event, sfSprite *bg,
    simulation_t *simu);
simulation_t create_simulation(void);
int do_simulation(char *filepath);
void destroy_simulation(background_t *bg, simulation_t *simu);
int simulation_loop(sfRenderWindow *window, sfEvent *event, sfSprite *bg,
    simulation_t *simu);
char *get_file_buff(char *file_path);
int create_entities(char *file_buff, simulation_t *simu);

void create_blueprint_plane(simulation_t *simu, plane_blueprint_t temp_plane);
void blueprint_to_plane(simulation_t *simu,
    linked_list_t **blueprint_planes);

void create_plane(simulation_t *simu, sfVector2f start_pos, sfVector2f end_pos,
    int speed);
void destroy_plane(plane_t *plane);
void destroy_plane_list(linked_list_t *planes);
void destroy_plane_by_id(linked_list_t **planes, int id);
void destroy_dead_planes(linked_list_t **planes);
void update_planes(sfRenderWindow *window, simulation_t *simu);
void draw_plane(sfRenderWindow *window, plane_t *plane,
    simulation_t *simu);
void planes_has_arrived(linked_list_t **planes);
void planes_collision(linked_list_t **planes, linked_list_t **towers);

void create_tower(simulation_t *simu, sfVector2f pos, int radius);
void destroy_tower(tower_t *tower);
void destroy_tower_list(linked_list_t *towers);
void update_towers(sfRenderWindow *window, simulation_t *simu);

sfVector2f sfvector2f_create(float x, float y);

#endif /* !RADAR_H_ */
