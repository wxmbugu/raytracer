#include "ray.h"

point3 ray_at(ray r, double t) {
    return vec3_add(r.orig, (vec3_scalar(r.dir, t)));
}
ray ray_create(vec3 origin, vec3 direction) {
    return (ray){.orig = origin, .dir = direction};
}
