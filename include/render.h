#ifndef RENDER_H
#define RENDER_H
#include "SDL_render.h"
#include "vec2.h"

typedef struct{
    Vec2 pos;
    double r;
} Circle;

typedef struct{
    Vec2 pos;
    double r;
    Vec2 velocity;
} Obstacle;

void draw_filled_circle(SDL_Renderer* renderer, Vec2 center, double r);
void draw_rays(SDL_Renderer* renderer, Vec2 sun, Obstacle obs);

#endif