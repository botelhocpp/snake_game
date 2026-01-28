// Copyright 2025

#ifndef RESOURCES_H
#define RESOURCES_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

typedef struct resources_t {
    SDL_Texture *head_texture;
    SDL_Texture *body_texture;
    SDL_Texture *tail_texture;
    SDL_Texture *tile_texture;
    SDL_Texture *bg_texture;
    SDL_Texture *food_texture;
    SDL_Texture *heart_texture;
    TTF_Font *font;
} resources_t;

resources_t *ResourcesLoad(SDL_Renderer *renderer);

SDL_Texture *ResourcesLoadFile(SDL_Renderer *renderer, const char *file_path);

void ResourcesDestroy(resources_t *resources);

#endif // RESOURCES_H
