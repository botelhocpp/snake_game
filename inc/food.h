// Copyright 2025

#ifndef FOOD_H
#define FOOD_H

#include <SDL2/SDL.h>

#include "map.h"
#include "game.h"
#include "snake.h"

typedef SDL_Rect food_t;

food_t *FoodInit(snake_t *snake, tile_map_t map);

void FoodMove(food_t *food, snake_t *snake, tile_map_t map);

void FoodRender(food_t *food, game_settings_t *game_settings);

void FoodDestroy(food_t *food);

#endif // FOOD_H
