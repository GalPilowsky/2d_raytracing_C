#ifndef APP_H
#define APP_H

#include <SDL.h>
#include "render.h"
#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720
#define SUN_R 50
#define MOON_X (SCREEN_WIDTH/2)
#define MOON_Y (SCREEN_HEIGHT/2)
#define MOON_R 20
#define MOON_DX 1
#define MOON_DY 3
#define RAY_COUNT 600
#define MAX_OBSTACLES 16


typedef struct{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int running;
    Circle sun;
    Obstacle obstacles[MAX_OBSTACLES];
    int obstacles_count;
} AppState;

void initSDL(AppState* state);
void cleanupSDL(AppState* state);
void frameStep(void* arg);

#endif