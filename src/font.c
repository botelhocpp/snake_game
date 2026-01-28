#include "font.h"

#define FONT_RESOURCE   ("resources/font.ttf")

#include <SDL2/SDL_ttf.h>

TTF_Font *FontInit(int font_size) {
    if(TTF_Init() != 0) {
        return NULL;
    }

    TTF_Font *font = TTF_OpenFont(FONT_RESOURCE, font_size);
    if (!font) {
        return NULL;
    }

    return font;
}

SDL_Texture *FontLoadText(SDL_Renderer *renderer, TTF_Font *font, const char *text, SDL_Color color, SDL_Rect *rect) {
     SDL_Surface *surface = TTF_RenderText_Solid(font, text, color);
     if(!surface) {
          return NULL;
     }
          
     SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
     SDL_FreeSurface(surface);
     if(!texture) {
          return NULL;
     }

     rect->h = surface->h;
     rect->w = surface->w;

     return texture;
}

void FontDestroy(TTF_Font *font) {
    TTF_CloseFont(font);
}
