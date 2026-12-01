#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"
#include "vec3.h"

typedef struct hit_record {
    point3 p;
    vec3 normal;
    double t;
    bool front_face;
} hit_record;

static inline void hit_record_set_face_normal(hit_record *record, ray r,
                                              vec3 outward_normal) {
    // sets the hit record normal vector.
    // NOTE: the parameter `outward_normal` is assumed to have unit length.
    bool front_face = vec3_dot(r.dir, outward_normal) < 0;
    record->normal =
        front_face ? outward_normal : vec3_scalar(outward_normal, -1);
}

#endif // !HITTABLE_H
