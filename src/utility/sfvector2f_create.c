/*
** EPITECH PROJECT, 2024
** B-MUL-100-LYN-1-1-myradar-florian.reynaud
** File description:
** sfVector2f_create
*/

#include <SFML/Audio.h>
#include <SFML/Graphics.h>
#include "../../include/my.h"
#include "../../include/mylist.h"
#include "../../include/my_radar.h"

sfVector2f sfvector2f_create(float x, float y)
{
    sfVector2f vector;

    vector.x = x;
    vector.y = y;
    return vector;
}
