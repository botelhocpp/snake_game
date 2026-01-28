// Copyright 2025

#ifndef MAP_H
#define MAP_H

#include <stdbool.h>

#include <SDL2/SDL.h>

#include "game.h"
#include "resources.h"

#define NUM_MAPS (4)

/* 15 x 20 tile map */
typedef bool (tile_map_t)[MAP_ROWS][MAP_COLS];

extern tile_map_t TileMap01;
extern tile_map_t TileMap02;
extern tile_map_t TileMap03;
extern tile_map_t TileMap04;

void MapRender(SDL_Renderer *renderer, resources_t *resources, tile_map_t map);

bool MapCheckCollision(tile_map_t map, int x, int y);

#endif // MAP_H
