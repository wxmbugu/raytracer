#ifndef CAMERA_H
#define CAMERA_H

#include "rtweekend.h"
#include "sphere_list.h"

typedef struct camera {
    int image_width, image_height;
    double aspect_ratio;
    point3 center, pixel00_loc;
    vec3 pixel_delta_u, pixel_delta_v;
} camera;

static void camera_private_initialize(camera *c);
static inline camera camera_init(int image_width, double aspect_ratio) {
    return (camera){.image_width = image_width, .aspect_ratio = aspect_ratio};
}
static inline void camera_render(camera c, SphereList *world) {
    camera_private_initialize(&c);
    printf("P3\n%d %d\n255\n", c.image_width, c.image_height);
    for (int j = 0; j < c.image_height; j++) {
        /* printf("\rScanlines remaining: %d ", (image_height - j)); */
        for (int i = 0; i < c.image_width; i++) {
            vec3 pixel_center = vec3_add(
                c.pixel00_loc, vec3_add(vec3_scalar(c.pixel_delta_u, i),
                                        (vec3_scalar(c.pixel_delta_v, j))));
            vec3 ray_direction = vec3_sub(pixel_center, c.center);
            ray r = ray_create(c.center, ray_direction);
            color pixel_color = ray_color(r, world);
            write_color(pixel_color);
        }
    }
};

static void camera_private_initialize(camera *c) {
    int image_height = (int)(c->image_width / c->aspect_ratio);
    c->image_height = (image_height < 1) ? 1 : image_height;
    c->center = VEC3(0, 0, 0);
    double focal_length = 1.0;
    double viewport_height = 2.0;
    double viewport_width =
        viewport_height * (double)(c->image_width) / image_height;
    vec3 viewport_u = VEC3(viewport_width, 0, 0);
    vec3 viewport_v = VEC3(0, -viewport_height, 0);
    // calculate the horizontal and vertical delta vectors from pixel to pixel.
    c->pixel_delta_u = vec3_div(viewport_u, c->image_width);
    c->pixel_delta_v = vec3_div(viewport_v, image_height);
    // calculate the location of the upper left pixel.
    vec3 viewport_upper_left =
        vec3_sub(vec3_sub(vec3_sub(c->center, VEC3(0, 0, focal_length)),
                          vec3_div(viewport_u, 2)),
                 vec3_div(viewport_v, 2));
    c->pixel00_loc = vec3_add(
        viewport_upper_left,
        (vec3_scalar(vec3_add(c->pixel_delta_u, c->pixel_delta_v), 0.5)));
};

#endif
