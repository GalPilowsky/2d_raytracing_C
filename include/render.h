#ifndef RENDER_H
#define RENDER_H
#include "SDL_render.h"
#include "vec2.h"

enum{
    MOTION_ORBIT,
    MOTION_BOUNCE
};

typedef struct{
    Vec2 pos;
    double r;
} Circle;

typedef struct{
    Vec2 pos;
    double r;
    Vec2 velocity;
    int type;
    double orbit_rx;
    double orbit_ry;
    double angle;
    double angular_speed;
} Obstacle;


void draw_filled_circle(SDL_Renderer* renderer, Vec2 center, double r);
void draw_rays(SDL_Renderer* renderer, Vec2 sun, const Obstacle* obstacales, int obstacales_count);

#endif