#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "interval.h"
#include "ray.h"
#include "vec3.h"
#include <math.h>

typedef struct sphere {
    point3 center;
    double radius;
} sphere;

static inline sphere sphere_create(point3 center, double radius) {
    return (sphere){.center = center, .radius = fmax(0.0, radius)};
}
static inline bool sphere_hit(sphere sp, ray r, interval ray_t,
                              hit_record *rec) {
    vec3 oc = vec3_sub(sp.center, r.orig);
    double a = vec3_length_squared(r.dir);
    double h = vec3_dot(r.dir, oc);
    double c = vec3_length_squared(oc) - (sp.radius * sp.radius);
    double discriminant = h * h - a * c;
    if (discriminant < 0)
        return false;
    double sqrtd = sqrt(discriminant);
    // find the nearest root that lies in the acceptable range.
    double root = (h - sqrtd) / a;

    if (!interval_surrounds(ray_t, root)) {
        root = (h + sqrtd) / a;
        if (!interval_surrounds(ray_t, root))
            return false;
    }
    rec->t = root;
    rec->p = ray_at(r, rec->t);
    vec3 outward_normal = vec3_div(vec3_sub(rec->p, sp.center), sp.radius);
    hit_record_set_face_normal(rec, r, outward_normal);
    return true;
}

#endif
