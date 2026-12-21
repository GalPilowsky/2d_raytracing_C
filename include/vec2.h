#ifndef VEC2_H
#define VEC2_H

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

typedef struct{
    double x;
    double y;
} Vec2;

Vec2 vec2_add(Vec2 v1, Vec2 v2);
Vec2 vec2_sub(Vec2 v1, Vec2 v2);
Vec2 vec2_scale(Vec2 v, double s);
double vec2_dot(Vec2 v1, Vec2 v2);
double vec2_len_sq(Vec2 v);

#endif