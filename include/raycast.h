#ifndef RAYCAST_H
#define RAYCAST_H
#include "render.h"
#include "vec2.h"

typedef struct{
    Vec2 origin;
    Vec2 dir;
}Ray;

int ray_hit_circle(Ray const* ray, Obstacle const* obs, double* t);

double ray_hit_bounds(const Ray *ray, double w, double h);
#endif