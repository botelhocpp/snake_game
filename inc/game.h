// Copyright 2025

#ifndef GAME_H
#define GAME_H

#include <SDL2/SDL.h>

#include "resources.h"

#define GAME_TITLE_TEXT                 ("Snake Game")
#define GAME_SUBTITLE_TEXT              ("Press ENTER to start!")
#define GAME_FOOTER_TEXT                ("Pedro Botelho @ 2026")
#define WINDOW_WIDTH               (640)
#define WINDOW_HEIGHT              (480)
#define WINDOW_SCROLL_SPEED        (200)
#define WINDOW_FRAME_PER_SECOND    (5)
#define WINDOW_FRAME_DURATION      ((1000)/(WINDOW_FRAME_PER_SECOND))
#define WINDOW_CENTRALIZE_X(w)     ((WINDOW_WIDTH - w)/2)
#define WINDOW_CENTRALIZE_Y(h)     ((WINDOW_HEIGHT - h)/2)
#define MAP_COLS                   ((WINDOW_WIDTH)/(TILE_SIZE))
#define MAP_ROWS                   ((WINDOW_HEIGHT)/(TILE_SIZE))
#define TILE_SIZE                  (32)
#define NUM_LIFES                  (3)

typedef struct game_settings_t {
     SDL_Window *window;
     SDL_Renderer *renderer;
     resources_t *resources;
     int num_lifes;
} game_settings_t;

game_settings_t *GameInit(void);

#endif // GAME_H

