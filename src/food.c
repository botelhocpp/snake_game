#include "food.h"

static void FoodGeneratePos(food_t *food) {
    int x_base = (rand() % WINDOW_WIDTH) / TILE_SIZE;
    int y_base = (rand() % WINDOW_HEIGHT) / TILE_SIZE;

    food->x = x_base * TILE_SIZE;
    food->y = y_base * TILE_SIZE;
}

food_t *FoodInit(snake_t *snake, tile_map_t map) {
    food_t *food = (food_t *) malloc(sizeof(food_t));
     
    food->w = TILE_SIZE;
    food->h = TILE_SIZE;

    FoodMove(food, snake, map);

    return food;
}

void FoodMove(food_t *food, snake_t *snake, tile_map_t map) {
    while(true) {
        FoodGeneratePos(food);
        if(
            !MapCheckCollision(map, food->x, food->y) &&
            !SnakeCheckCollision(snake, food->x, food->y, SNAKE_CHECK_HEAD)
        ) {
            break;
        }
    }
}

void FoodRender(food_t *food, game_settings_t *game_settings) {
    SDL_RenderCopy(
        game_settings->renderer,
        game_settings->resources->food_texture,
        NULL,
        food
    );
}

void FoodDestroy(food_t *food) {
    free(food);
}
