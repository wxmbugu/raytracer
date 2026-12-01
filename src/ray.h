#ifndef RAY_H
#define RAY_H
#include "vec3.h"
typedef vec3 point3;
typedef struct ray {
    vec3 dir;
    point3 orig;
} ray;

point3 ray_at(ray r, double t);
ray ray_create(vec3 origin, vec3 direction);
#endif
