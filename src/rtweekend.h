#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>

// Constants

static const double infinity = INFINITY;
static const double pi = 3.1415926535897932385;

// Utility Functions

static inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

static inline double random_double() { return rand() / (RAND_MAX + 1.0); }

static inline double random_double_args(double min,double max){
 return min + (max-min) * random_double();
}

// Common Headers
#include "interval.h"
#include "ray.h"
#include "sphere_list.h"
#include "vec3.h"

typedef vec3 color;
static inline void write_color(color pixel_color) {
    double r = pixel_color.x;
    double g = pixel_color.y;
    double b = pixel_color.z;
    const interval intensity = INTERVAL(0.000,0.999);
    int rbyte = (int)(256 * interval_clamp(intensity,r));
    int gbyte = (int)(256 * interval_clamp(intensity,g));
    int bbyte = (int)(256 * interval_clamp(intensity,b));
    fprintf(stdout, "%d %d %d\n", rbyte, gbyte, bbyte);
}

static inline color ray_color(ray r, SphereList *world) {
    hit_record rec;
    if (spherelist_hit(*world, r, INTERVAL(0, INFINITY), &rec)) {
        return vec3_scalar(vec3_add(rec.normal, (color)VEC3(1, 1, 1)), 0.5);
    }
    vec3 unit_direction = vec3_unit(r.dir);
    double a = 0.5 * (unit_direction.y + 1.0);
    color white = VEC3(1.0, 1.0, 1.0);
    color blue = VEC3(0.5, 0.7, 1.0);
    // linear interpolation for forming blends usecases = color gradients
    //  blendedValue = (1-a).startValue + a.endValue
    // startValue and endValue represent the colors you want in the gradient.
    return vec3_add(vec3_scalar(white, (1.0 - a)), vec3_scalar(blue, a));
}

#endif
