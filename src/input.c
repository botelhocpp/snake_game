// Copyright 2025

#include "input.h"

#include <SDL2/SDL.h>

user_input GetUserInput(void) {
     user_input input = INPUT_NONE;

     SDL_Event event;
     while (SDL_PollEvent(&event)) {
          switch (event.type) {
          case SDL_QUIT:
               input = INPUT_EXIT;
          case SDL_KEYDOWN:
               switch (event.key.keysym.scancode) {
               case SDL_SCANCODE_W:
               case SDL_SCANCODE_UP:
                    input = INPUT_UP;
                    break;
               case SDL_SCANCODE_S:
               case SDL_SCANCODE_DOWN:
                    input = INPUT_DOWN;
                    break;
               case SDL_SCANCODE_A:
               case SDL_SCANCODE_LEFT:
                    input = INPUT_LEFT;
                    break;
               case SDL_SCANCODE_D:
               case SDL_SCANCODE_RIGHT:
                    input = INPUT_RIGHT;
                    break;
               case SDL_SCANCODE_ESCAPE:
                    input = INPUT_EXIT;
                    break;
               case SDL_SCANCODE_RETURN:
               case SDL_SCANCODE_KP_ENTER:
                    input = INPUT_START;
                    break;
               }
               break;
          default:
               break;
          }
     }

     return input;
}
