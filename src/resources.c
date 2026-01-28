// Copyright 2025

#include "resources.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

#include "font.h"

#define BG_IMAGE_PATH         ("resources/bg1.png")
#define HEAD_IMAGE_PATH       ("resources/head.png")
#define BODY_IMAGE_PATH       ("resources/body.png")
#define TAIL_IMAGE_PATH       ("resources/tail.png")
#define TILE_IMAGE_PATH       ("resources/tile.png")
#define FOOD_IMAGE_PATH       ("resources/food.png")
#define HEART_IMAGE_PATH      ("resources/heart.png")

resources_t *ResourcesLoad(SDL_Renderer *renderer) {
     resources_t *resources = malloc(sizeof(resources_t));

     if(!(resources->bg_texture = ResourcesLoadFile(renderer, BG_IMAGE_PATH))) {
          return NULL;
     }

     if(!(resources->tile_texture = ResourcesLoadFile(renderer, TILE_IMAGE_PATH))) {
          return NULL;
     }

     if(!(resources->head_texture = ResourcesLoadFile(renderer, HEAD_IMAGE_PATH))) {
          return NULL;
     }

     if(!(resources->body_texture = ResourcesLoadFile(renderer, BODY_IMAGE_PATH))) {
          return NULL;
     }

     if(!(resources->tail_texture = ResourcesLoadFile(renderer, TAIL_IMAGE_PATH))) {
          return NULL;
     }

     if(!(resources->food_texture = ResourcesLoadFile(renderer, FOOD_IMAGE_PATH))) {
          return NULL;
     }

     if(!(resources->heart_texture = ResourcesLoadFile(renderer, HEART_IMAGE_PATH))) {
          return NULL;
     }

     if(!(resources->font = FontInit(POINTS_FONT_SIZE))) {
          return NULL;
     }

     return resources;
}

void ResourcesDestroy(resources_t *resources) { 
     SDL_DestroyTexture(resources->bg_texture);
     SDL_DestroyTexture(resources->tile_texture);
     SDL_DestroyTexture(resources->food_texture);
     SDL_DestroyTexture(resources->heart_texture);
     SDL_DestroyTexture(resources->head_texture);
     SDL_DestroyTexture(resources->body_texture);
     SDL_DestroyTexture(resources->tail_texture);
     FontDestroy(resources->font);

     free(resources);
}

SDL_Texture *ResourcesLoadFile(SDL_Renderer *renderer, const char *file_path) {
     SDL_Surface *surface = IMG_Load(file_path);
     if(!surface) {
          return NULL;
     }
          
     SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
     SDL_FreeSurface(surface);
     if(!texture) {
          return NULL;
     }

     return texture;
}
