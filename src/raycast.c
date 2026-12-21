#include <math.h>
#include "raycast.h"
#include "vec2.h"


int ray_hit_circle(const Ray* ray, const Obstacle* obs, double* t){
    Vec2 circle_vec2 = obs->pos;
    Vec2 ray_vec2 = ray->origin;
    Vec2 ray_dir = ray->dir;

    // find t for which : (O + tD - C)(O + tD - C) = r^2
    // O-C = L
    Vec2 L = vec2_sub(ray_vec2, circle_vec2);
    // find t for which : (L + tD)(L + tD) = r^2
    // find t for which : t^2(D*D) + 2t(L*D) + L*L-r^2 = 0
    // L*L-r^2 = c
    double c = vec2_dot(L, L) - obs->r*obs->r;
    // find t for which : t^2(D*D) + 2t(L*D) + c = 0
    // D*D = 1 ----- L*D = h
    double h = vec2_dot(ray_dir, L);
    // find t for which : t^2 + 2th + c = 0
    // b = 2h
    double b = 2*h;
    // find t for which : t^2 + tb + c = 0


    double discriminant = b*b - 4*c;
    if (discriminant > 0){
        double t1 = (-b - sqrt(discriminant))/2;
        if(t1 >= 0){
            *t = t1;
            return 1;
        }else{
            t1 = (-b + sqrt(discriminant))/2;
            if(t1>=0){
                //ray starts inside obstacle
                *t=0;
                return 1;
            }else{
                return 0;
            }

        }
    } else{
        // no intersection
        return 0;
    }
}

double ray_hit_bounds(const Ray* ray, double w, double h){
    double best_t = INFINITY;
    if (fabs(ray->dir.x)>1e-9){
        // check t for side walls
        double wall_x = ray->dir.x > 0 ? w : 0.0;
        double tx = (wall_x - ray->origin.x) / ray->dir.x;
        if (tx>=0 && tx<best_t){
            best_t = tx;
        }
    }
    if (fabs(ray->dir.y)>1e-9){
        // check t for top and bottom walls
        double wall_y = ray->dir.y > 0 ? h : 0.0;
        double ty = (wall_y - ray->origin.y) / ray->dir.y;
        if (ty>=0 && ty<best_t){
            best_t = ty;
        }
    }
    return best_t < INFINITY ? best_t : 0;
}
