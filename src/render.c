#include "render.h"
#include <SDL.h>
#include <math.h>
#include <app.h>
#include "raycast.h"
#include "vec2.h"

void draw_filled_circle(SDL_Renderer* renderer, Vec2 center, double r){
    double cx = center.x;
    double cy = center.y;
    double dy, dx;

    for (dy = r; dy >= -r; dy--){
        dx = sqrt(r*r - dy*dy);
        SDL_RenderDrawLine(renderer, cx-dx, cy+dy, cx+dx, cy+dy);
    }
}

void draw_rays(SDL_Renderer* renderer, Vec2 sun, const Obstacle* obstacales, int obstacales_count){
    SDL_SetRenderDrawColor(renderer, 255, 212, 59, 255);

    for(int i = 0; i<RAY_COUNT; ++i){
        double angle = (2.0 * M_PI *i)/RAY_COUNT;
        Ray ray = {sun, (Vec2){cos(angle), sin(angle)}};
        double best_t = ray_hit_bounds(&ray, SCREEN_WIDTH, SCREEN_HEIGHT);
        double t =INFINITY;
        for(int j = 0; j< obstacales_count; ++j){
            if(ray_hit_circle(&ray, &obstacales[j], &t) && t<best_t){
                best_t = t;
            }

        }


        Vec2 hit = vec2_add(ray.origin, vec2_scale(ray.dir, best_t));

        SDL_RenderDrawLine(renderer, sun.x, sun.y, hit.x, hit.y);

    }

}