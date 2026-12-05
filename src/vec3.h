#ifndef VEC3_H
#define VEC3_H
typedef struct vec3 {
    double x, y, z;
} vec3;

#define VEC3(a, b, c) ((vec3){.x = (a), .y = (b), .z = (c)})
/* calculate the magnitude or length of a vector. */
double vec3_magnitude(vec3 vec3);
/* calculate the dot product of two vectors. */
double vec3_dot(vec3 u, vec3 v);
vec3 vec3_scalar(vec3 u, double t);
vec3 vec3_add(vec3 u, vec3 v);
vec3 vec3_sub(vec3 u, vec3 v);
vec3 vec3_mult(vec3 u, vec3 v);
vec3 vec3_div(vec3 u, double t);
vec3 vec3_unit(vec3 u);
vec3 vec3_random();
vec3 vec3_random_args(double min,double max);
double vec3_length_squared(vec3 u);
vec3 vec3_random_unit_vector();
vec3 vec3_random_on_hempisphere(vec3 normal);
vec3 vec3_cross(vec3 u, vec3 v);

#endif
