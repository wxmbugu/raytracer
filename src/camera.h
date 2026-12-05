#ifndef CAMERA_H
#define CAMERA_H

#include "rtweekend.h"
#include "sphere_list.h"
#include "vec3.h"

typedef struct camera {
    int image_width, image_height, samples_per_pixel, max_depth;
    double aspect_ratio, pixel_samples_scale;
    point3 center, pixel00_loc;
    // pixel_delta_u offset to pixel to the right
    // pixel_delta_v offset to pixel below
    vec3 pixel_delta_u, pixel_delta_v;
} camera;

static void _camera_initialize(camera *c);
static ray _get_ray(camera c, int i, int j);
static vec3 _sample_square();
static inline camera camera_init(int image_width, double aspect_ratio,
                                 int samples_per_pixel, int max_depth) {
    return (camera){.image_width = image_width,
                    .samples_per_pixel = samples_per_pixel,
                    .max_depth = max_depth,
                    .aspect_ratio = aspect_ratio};
}
static inline void camera_render(camera c, SphereList *world) {
    _camera_initialize(&c);
    printf("P3\n%d %d\n255\n", c.image_width, c.image_height);
    for (int j = 0; j < c.image_height; j++) {
        /* printf("\rScanlines remaining: %d ", (image_height - j)); */
        for (int i = 0; i < c.image_width; i++) {
            color pixel_color = VEC3(0, 0, 0);
            for (int sample = 0; sample < c.samples_per_pixel; sample++) {
                ray r = _get_ray(c, i, j);
                pixel_color =
                    vec3_add(pixel_color, ray_color(r, c.max_depth, world));
            }
            write_color(vec3_scalar(pixel_color, c.pixel_samples_scale));
        }
    }
};

static void _camera_initialize(camera *c) {
    int image_height = (int)(c->image_width / c->aspect_ratio);
    c->image_height = (image_height < 1) ? 1 : image_height;
    c->pixel_samples_scale = 1.0 / c->samples_per_pixel;
    c->center = VEC3(0, 0, 0);
    double focal_length = 1.0;
    double viewport_height = 2.0;
    double viewport_width =
        viewport_height * (double)(c->image_width) / c->image_height;
    vec3 viewport_u = VEC3(viewport_width, 0, 0);
    vec3 viewport_v = VEC3(0, -viewport_height, 0);
    // calculate the horizontal and vertical delta vectors from pixel to pixel.
    c->pixel_delta_u = vec3_div(viewport_u, c->image_width);
    c->pixel_delta_v = vec3_div(viewport_v, c->image_height);
    // calculate the location of the upper left pixel.
    vec3 viewport_upper_left =
        vec3_sub(vec3_sub(vec3_sub(c->center, VEC3(0, 0, focal_length)),
                          vec3_div(viewport_u, 2)),
                 vec3_div(viewport_v, 2));
    c->pixel00_loc = vec3_add(
        viewport_upper_left,
        (vec3_scalar(vec3_add(c->pixel_delta_u, c->pixel_delta_v), 0.5)));
};

static ray _get_ray(camera c, int i, int j) {
    vec3 offset = _sample_square();
    vec3 pixel_sample = vec3_add(
        c.pixel00_loc, vec3_add(vec3_scalar(c.pixel_delta_u, i + offset.x),
                                vec3_scalar(c.pixel_delta_v, j + offset.y)));
    point3 ray_origin = c.center;
    vec3 ray_direction = vec3_sub(pixel_sample, ray_origin);
    return (ray){.dir = ray_direction, .orig = ray_origin};
}

static vec3 _sample_square() {
    return VEC3(random_double() - 0.5, random_double() - 0.5, 0);
}

#endif
