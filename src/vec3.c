#include "vec3.h"
#include "rtweekend.h"
#include <assert.h>
#include <math.h>

/* calculate the magnitude or length of a vector. */
double vec3_magnitude(vec3 vec3) { return sqrt(vec3_length_squared(vec3)); }
/* calculate the dot product of two vectors. */
double vec3_dot(vec3 u, vec3 v) { return (u.x * v.x + u.y * v.y + u.z * v.z); }

vec3 vec3_scalar(vec3 u, double t) {
    return (vec3){(t * u.x), (t * u.y), (t * u.z)};
}

vec3 vec3_div(vec3 u, double t) {
    assert(t != 0.0);
    return vec3_scalar(u, (1 / t));
}

vec3 vec3_add(vec3 u, vec3 v) {
    return (vec3){(u.x + v.x), (u.y + v.y), (u.z + v.z)};
}

vec3 vec3_unit(vec3 u) {
    double magnitude = vec3_magnitude(u);
    assert(magnitude != 0.0);
    return vec3_div(u, magnitude);
}
vec3 vec3_sub(vec3 u, vec3 v) {
    return (vec3){(u.x - v.x), (u.y - v.y), (u.z - v.z)};
}

vec3 vec3_mult(vec3 u, vec3 v) {
    return (vec3){(u.x * v.x), (u.y * v.y), (u.z * v.z)};
}

vec3 vec3_cross(vec3 u, vec3 v) {
    return (vec3){(u.y * v.z - v.y * u.z), (v.x * u.z - u.x * v.z),
                  (u.x * v.y - v.x * u.y)};
}

vec3 vec3_random() {
    return VEC3(random_double(), random_double(), random_double());
}
vec3 vec3_random_args(double min, double max) {
    return VEC3(random_double_args(min, max), random_double_args(min, max),
                random_double_args(min, max));
}
vec3 vec3_random_unit_vector() {
    while (true) {
        vec3 p = vec3_random_args(-1, 1);
        double lensq = vec3_length_squared(p);
        if (1e-160 < lensq && lensq <= 1)
            return vec3_div(p, sqrt(lensq));
    }
}
vec3 vec3_random_on_hempisphere(vec3 normal) {
    vec3 on_unit_sphere = vec3_random_unit_vector();
    if (vec3_dot(on_unit_sphere, normal) > 0.0)
        return on_unit_sphere;
    else
        return vec3_scalar(on_unit_sphere,-1);
}
double vec3_length_squared(vec3 v) { return vec3_dot(v, v); }
