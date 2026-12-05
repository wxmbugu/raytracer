#include "src/camera.h"
#include "src/sphere.h"
#include "src/sphere_list.h"

#define ASPECT_RATIO (16.0 / 9.0)

int main() {
    SphereList world = spherelist_init(12);
    camera cam = camera_init(400, ASPECT_RATIO,100,50);
    sphere sph_1 = {.center = VEC3(0, 0, -1), .radius = 0.5};
    sphere sph_2 = {.center = VEC3(0, -100.5, -1), .radius = 100};
    spherelist_push(&world, sph_1);
    spherelist_push(&world, sph_2);
    camera_render(cam, &world);
    spherelist_free(&world);
    return 0;
}
