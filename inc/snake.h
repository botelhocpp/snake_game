// Copyright 2025

#ifndef SNAKE_H
#define SNAKE_H

#include <stdint.h>
#include <stdbool.h>

#include <SDL2/SDL.h>

#include "resources.h"
#include "input.h"
#include "map.h"

#define SNAKE_INITIAL_SPEED   (TILE_SIZE)
#define SNAKE_INITIAL_SIZE    (3)
#define SNAKE_MAX_SIZE        (99)

typedef enum snake_check_head {
     SNAKE_DONT_CHECK_HEAD,
     SNAKE_CHECK_HEAD
} snake_check_head;

typedef struct pos_t {
     int x;
     int y;
     user_input direction;
} pos_t;

typedef struct snake_t {
     uint32_t h;
     uint32_t w;
     pos_t pos[SNAKE_MAX_SIZE];
     float vel_x;
     float vel_y;
     float speed;
     uint32_t size;
} snake_t;

snake_t *SnakeInit(void);

void SnakeStart(snake_t * snake);

void SnakeRender(snake_t *snake, game_settings_t *game_settings);

void SnakeMove(snake_t *snake, user_input input);

bool SnakeCheckFoodCollision(snake_t *snake, int food_x, int food_y);

bool SnakeCheckCollision(snake_t *snake, int x, int y, snake_check_head check_head);

bool SnakeCheckSelfCollision(snake_t *snake);

bool SnakeCheckMapCollision(snake_t *snake, tile_map_t map);

void SnakeClean(snake_t *snake);

#endif // SNAKE_H
