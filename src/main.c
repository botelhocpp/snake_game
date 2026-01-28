#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

#include <SDL2/SDL.h>
#include <SDL2/SDL_audio.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_image.h>

#include "map.h"
#include "game.h"
#include "food.h"
#include "font.h"
#include "input.h"
#include "snake.h"
#include "resources.h"

#define FOOD_TIMEOUT     (8000)

/* Private Functions Prototypes */

static void RenderMainScreen(game_settings_t *game_settings);

static void RenderGame(game_settings_t *game_settings, snake_t *snake, food_t *food, tile_map_t map); 

static Uint32 MoveFoodCallback(Uint32 interval, void *param);

static void RenderPointsText(game_settings_t *game_settings, uint32_t points);

static void RenderHearts(game_settings_t *game_settings);

/* Main Function */

int main(void) {
     game_settings_t *game_settings = GameInit();

     RenderMainScreen(game_settings);

     while(GetUserInput() != INPUT_START);

     resources_t *resources = game_settings->resources;

     snake_t *snake = SnakeInit();

     tile_map_t *map = &TileMap01;

     food_t *food = FoodInit(snake, *map);

     bool timer_called = false;

     SDL_TimerID timer_id = SDL_AddTimer(FOOD_TIMEOUT, MoveFoodCallback, (void *) &timer_called);

     int level = 1;

     user_input input = INPUT_NONE;
     while(true) {
          user_input next_input = GetUserInput();

          if(next_input == INPUT_EXIT) {
               break;
          }

          if(snake->size == 15) {
               level++;
               char number_buffer[256];
               SDL_itoa(level, number_buffer, 10);
               char file_path[256] = "resources/bg";
               SDL_strlcat(file_path, number_buffer, 256);
               SDL_strlcat(file_path, ".png", 256);
               SDL_DestroyTexture(game_settings->resources->bg_texture);
               game_settings->resources->bg_texture = ResourcesLoadFile(game_settings->renderer, file_path);
               SnakeStart(snake);
               input = INPUT_NONE;

               switch(level) {
                    case 1:
                         map = &TileMap01;
                         break;
                    case 2:
                         map = &TileMap02;
                         break;
                    case 3:
                         map = &TileMap03;
                         break;
                    case 4:
                         map = &TileMap04;
                         break;
                    default:
                         break;
               }

               continue;
          }

          if(
               (next_input != INPUT_NONE) &&
               !(input == INPUT_UP && next_input == INPUT_DOWN) &&
               !(input == INPUT_DOWN && next_input == INPUT_UP) &&
               !(input == INPUT_RIGHT && next_input == INPUT_LEFT) &&
               !(input == INPUT_LEFT && next_input == INPUT_RIGHT)
          ) {
               input = next_input;
          }
          
          if(input != INPUT_NONE) {
               SnakeMove(snake, input);
          }

          if(timer_called) {
               FoodMove(food, snake, *map);
               timer_called = false;
          }
          else if(SnakeCheckFoodCollision(snake, food->x, food->y)) {
               SDL_RemoveTimer(timer_id);
               timer_id = SDL_AddTimer(FOOD_TIMEOUT, &MoveFoodCallback, (void *) &timer_called);
               FoodMove(food, snake, *map);
          }

          if(
               SnakeCheckMapCollision(snake, *map) ||
               SnakeCheckSelfCollision(snake)
          ) {
               SnakeStart(snake);
               input = INPUT_NONE;
               game_settings->num_lifes--;
          }
          
          RenderGame(game_settings, snake, food, *map);
     } 

     SnakeClean(snake);

     exit(EXIT_SUCCESS);
}

/* Private Functions Implementation */

void RenderMainScreen(game_settings_t *game_settings) {
     const SDL_Color black_font_color = {
          .a = 255, 
          .r = 0, 
          .g = 0, 
          .b = 0
     };     
     const SDL_Color white_font_color = {
          .a = 255, 
          .r = 255, 
          .g = 255, 
          .b = 255
     };

     SDL_Texture *bg_texture = ResourcesLoadFile(game_settings->renderer, "resources/title.png");

     SDL_Rect title_text_rect = {0};
     SDL_Rect subtitle_text_rect = {0};
     SDL_Rect footer_text_rect = {0};

     TTF_Font *big_font = FontInit(TITLE_FONT_SIZE);
     TTF_Font *medium_font = FontInit(SUBTITLE_FONT_SIZE);
     TTF_Font *little_font = FontInit(FOOTER_FONT_SIZE);

     SDL_Texture *title_text_texture = FontLoadText(
          game_settings->renderer, 
          big_font, 
          GAME_TITLE_TEXT, 
          black_font_color,
          &title_text_rect
     );
     title_text_rect.x = WINDOW_CENTRALIZE_X(title_text_rect.w);
     title_text_rect.y = WINDOW_CENTRALIZE_Y(title_text_rect.h) - 100;

     SDL_Texture *subtitle_text_texture = FontLoadText(
          game_settings->renderer, 
          medium_font, 
          GAME_SUBTITLE_TEXT, 
          black_font_color,
          &subtitle_text_rect
     );
     subtitle_text_rect.x = WINDOW_CENTRALIZE_X(subtitle_text_rect.w);
     subtitle_text_rect.y = WINDOW_CENTRALIZE_Y(subtitle_text_rect.h) + 35;

     SDL_Texture *footer_text_texture = FontLoadText(
          game_settings->renderer, 
          little_font, 
          GAME_FOOTER_TEXT, 
          white_font_color,
          &footer_text_rect
     );
     footer_text_rect.x = WINDOW_CENTRALIZE_X(footer_text_rect.w);
     footer_text_rect.y = WINDOW_CENTRALIZE_Y(footer_text_rect.h) + 210;

     SDL_RenderClear(game_settings->renderer);

     SDL_RenderCopy(
          game_settings->renderer, 
          bg_texture, 
          NULL, 
          NULL
     );

     SDL_RenderCopy(
          game_settings->renderer, 
          title_text_texture, 
          NULL,
          &title_text_rect
     );

     SDL_RenderCopy(
          game_settings->renderer, 
          subtitle_text_texture, 
          NULL,
          &subtitle_text_rect
     );

     SDL_RenderCopy(
          game_settings->renderer, 
          footer_text_texture, 
          NULL,
          &footer_text_rect
     );
     
     SDL_RenderPresent(game_settings->renderer);

     SDL_DestroyTexture(bg_texture);
     SDL_DestroyTexture(title_text_texture);
     SDL_DestroyTexture(subtitle_text_texture);
     SDL_DestroyTexture(footer_text_texture);

     FontDestroy(big_font);
     FontDestroy(medium_font);
     FontDestroy(little_font);
}

void RenderGame(game_settings_t *game_settings, snake_t *snake, food_t *food, tile_map_t map) {
     SDL_RenderClear(game_settings->renderer);

     /* Render each tile */
     MapRender(game_settings->renderer, game_settings->resources, map);

     /* Render the snake, move it and check colisions */
     SnakeRender(snake, game_settings);

     FoodRender(food, game_settings);

     const int points = (snake->size - SNAKE_INITIAL_SIZE)*100;
     RenderPointsText(game_settings, points);

     RenderHearts(game_settings);

     SDL_RenderPresent(game_settings->renderer);

     SDL_Delay(WINDOW_FRAME_DURATION);
}

Uint32 MoveFoodCallback(Uint32 interval, void *param) {
     bool *timer_called = (bool *) param;

     *timer_called = true;

     return FOOD_TIMEOUT;
}

void RenderPointsText(game_settings_t *game_settings, uint32_t points) {
     static char buffer[256];

     SDL_itoa(points, buffer, 10);

     const SDL_Color black_font_color = {
          .a = 255, 
          .r = 255, 
          .g = 255, 
          .b = 255
     };

     SDL_Rect dst_rect = {0};

     /* Get Points Text texture */
     SDL_Texture *pts_font_texture = FontLoadText(
          game_settings->renderer, 
          game_settings->resources->font, 
          buffer, 
          black_font_color,
          &dst_rect
     );

     dst_rect.x = WINDOW_WIDTH - dst_rect.w - TILE_SIZE;

     SDL_RenderCopy(
          game_settings->renderer, 
          pts_font_texture, 
          NULL,
          &dst_rect
     );
}

void RenderHearts(game_settings_t *game_settings) {
     SDL_Rect dst_rect = {0};

     SDL_QueryTexture(
          game_settings->resources->heart_texture, 
          NULL, 
          NULL, 
          &dst_rect.w, 
          &dst_rect.h
     );

     for(int i = 0; i < game_settings->num_lifes; i++) {
          dst_rect.x = (i + 1) * TILE_SIZE + i * TILE_SIZE/8;

          SDL_RenderCopy(
               game_settings->renderer, 
               game_settings->resources->heart_texture, 
               NULL,
               &dst_rect
          );  
     } 
}
