// Copyright 2025

#include "snake.h"

#include "game.h"
#include "map.h"

#define HEAD_POS    (0)

snake_t *SnakeInit(void) {
     snake_t *snake = (snake_t *) malloc(sizeof(snake_t));

     snake->w = TILE_SIZE;
     snake->h = TILE_SIZE;
     snake->speed = SNAKE_INITIAL_SPEED;
     snake->size = SNAKE_INITIAL_SIZE;

     SnakeStart(snake);

     return snake;
}

void SnakeStart(snake_t * snake) {
     snake->size = SNAKE_INITIAL_SIZE;

     uint32_t initial_x_pos = WINDOW_CENTRALIZE_X(snake->w) - 16;
     uint32_t initial_y_pos = WINDOW_CENTRALIZE_Y(snake->h);
     for(uint32_t i = HEAD_POS; i < SNAKE_INITIAL_SIZE; i++) {
          snake->pos[i].x = initial_x_pos - i*TILE_SIZE;
          snake->pos[i].y = initial_y_pos;
          snake->pos[i].direction = INPUT_RIGHT;
     }
}

void SnakeRender(snake_t *snake, game_settings_t *game_settings) {
     SDL_Rect rect = {
          .h = snake->h,
          .w = snake->w,
     };
     
     for(uint32_t i = HEAD_POS; i < snake->size; i++) {
          rect.x = snake->pos[i].x;
          rect.y = snake->pos[i].y;
          
          SDL_Texture *texture = game_settings->resources->body_texture;
          if(i == HEAD_POS) {
               texture = game_settings->resources->head_texture;
          }
          else if(i == snake->size - 1) {
               texture = game_settings->resources->tail_texture;
          }

          float angle = snake->pos[i].direction * 90.0; 

          SDL_RenderCopyEx(
               game_settings->renderer,
               texture,
               NULL,
               &rect,
               angle,
               NULL,
               SDL_FLIP_NONE
          );
     }
} 

void SnakeMove(snake_t *snake, user_input input) {
     switch(input) {
     case INPUT_UP:
          snake->vel_y = -snake->speed;
          snake->vel_x = 0;
          break;
     case INPUT_DOWN:
          snake->vel_y = snake->speed;
          snake->vel_x = 0;
          break;
     case INPUT_LEFT:
          snake->vel_x = -snake->speed;
          snake->vel_y = 0;
          break;
     case INPUT_RIGHT:
          snake->vel_x = snake->speed;
          snake->vel_y = 0;
          break;
     }

     for(uint32_t i = snake->size - 1; i >= 1; i--) {
          snake->pos[i].x = snake->pos[i - 1].x;
          snake->pos[i].y = snake->pos[i - 1].y;
          snake->pos[i].direction = snake->pos[i - 1].direction;
     }

     /* Move snake */
     snake->pos[HEAD_POS].x += snake->vel_x;
     snake->pos[HEAD_POS].y += snake->vel_y;
     snake->pos[HEAD_POS].direction = input;
}

bool SnakeCheckFoodCollision(snake_t *snake, int food_x, int food_y) {
     bool collision = (snake->pos[HEAD_POS].x == food_x) && (snake->pos[HEAD_POS].y == food_y);

     if(collision) {
          snake->size++;
          snake->pos[snake->size - 1] = snake->pos[snake->size - 2];
     }

     return collision;
}

bool SnakeCheckCollision(snake_t *snake, int x, int y, snake_check_head check_head) {
     const int initial_index = (check_head == SNAKE_CHECK_HEAD) ? HEAD_POS : HEAD_POS + 1;
     
     for(int i = initial_index; i < snake->size; i++) {
          if((x == snake->pos[i].x) && (y == snake->pos[i].y)) {
               return true;
          }
     }

     return false;
}

bool SnakeCheckSelfCollision(snake_t *snake) {
     return SnakeCheckCollision(
          snake, snake->pos[HEAD_POS].x, 
          snake->pos[HEAD_POS].y, 
          SNAKE_DONT_CHECK_HEAD
     );
}

bool SnakeCheckMapCollision(snake_t *snake, tile_map_t map) {
     return MapCheckCollision(map, snake->pos[HEAD_POS].x, snake->pos[HEAD_POS].y);
}

void SnakeClean(snake_t *snake) {
     free(snake);
}
