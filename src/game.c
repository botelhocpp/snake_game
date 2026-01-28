#include "game.h"

#include <time.h>
#include <stdlib.h>

#include "resources.h"

static game_settings_t game_settings;

static void GameClean(void) {
     if(game_settings.resources) ResourcesDestroy(game_settings.resources);

     if(game_settings.renderer) SDL_DestroyRenderer(game_settings.renderer);

     if(game_settings.window) SDL_DestroyWindow(game_settings.window);
     
     SDL_Quit();
}

game_settings_t *GameInit(void) {
     game_settings.window = NULL;
     game_settings.renderer = NULL;
     game_settings.resources = NULL;
     game_settings.num_lifes = NUM_LIFES;

     atexit(&GameClean);

     if(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0) {
          fprintf(stderr, "error: unable to initialize SDL.\n%s\n", SDL_GetError());
          exit(EXIT_FAILURE);
     }

     game_settings.window = SDL_CreateWindow("Snake alpha v0.1", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
     if(!game_settings.window) {
          fprintf(stderr, "error: unable to create window.\n%s\n", SDL_GetError());
          exit(EXIT_FAILURE);
     }

     game_settings.renderer = SDL_CreateRenderer(game_settings.window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
     if(!game_settings.renderer) {
          fprintf(stderr, "error: unable to create renderer.\n%s\n", SDL_GetError());
          exit(EXIT_FAILURE);
     }

     game_settings.resources = ResourcesLoad(game_settings.renderer);
     if(!game_settings.resources) {
          fprintf(stderr, "error: unable to load resources.\n%s\n", SDL_GetError());
          exit(EXIT_FAILURE);
     }

     /* Set seed */
     srand(time(NULL));

     return &game_settings;
}
