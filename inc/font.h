// Copyright 2025

#ifndef FONT_H
#define FONT_H

#include <SDL2/SDL.h>
#include "SDL2/SDL_ttf.h"

#define POINTS_FONT_SIZE        (32)
#define TITLE_FONT_SIZE         (90)
#define SUBTITLE_FONT_SIZE      (40)
#define FOOTER_FONT_SIZE        (30)

TTF_Font *FontInit(int font_size);

SDL_Texture *FontLoadText(SDL_Renderer *renderer, TTF_Font *font, const char *text, SDL_Color color, SDL_Rect *rect);

void FontDestroy(TTF_Font *font);

#endif // FONT_H
