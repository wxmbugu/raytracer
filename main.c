#include "src/sphere.h"
#include "src/rtweekend.h"
#include "src/sphere_list.h"

#define hittable NULL;

#define ASPECT_RATIO (16.0 / 9.0)
typedef vec3 color;
void write_color(color pixel_color) {
  double r = pixel_color.x;
  double g = pixel_color.y;
  double b = pixel_color.z;
  int rbyte = (int)(255.999 * r);
  int gbyte = (int)(255.999 * g);
  int bbyte = (int)(255.999 * b);
  fprintf(stdout, "%d %d %d\n", rbyte, gbyte, bbyte);
}

double hit_sphere(point3 center, double radius, ray r);

color ray_color(ray r, SphereList *world) {
  hit_record rec;
  if (spherelist_hit(*world, r,INTERVAL(0, INFINITY), &rec)) {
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

double hit_sphere(point3 center, double radius, ray r) {
  vec3 oc = vec3_sub(center, r.orig);
  double a = vec3_length_squared(r.dir);
  double h = vec3_dot(r.dir, oc);
  double c = vec3_length_squared(oc) - (radius * radius);
  double discriminant = h * h - a * c;
  if (discriminant < 0) {
    return -1.0;
  } else {
    return (h - sqrt(discriminant)) / a;
  }
}
int main() {
  // image width and height
  int image_width = 400;
  SphereList world = spherelist_init(12);
  // calculate the image height, and ensure that it's at least 1
  int image_height = (int)(image_width / ASPECT_RATIO);
  image_height = (image_height < 1) ? 1 : image_height;
  sphere sp_1 = {.center = VEC3(0, 0, -1), .radius = 0.5};
  sphere sp_2 = {.center = VEC3(0, -100.5, -1), .radius = 100};
  spherelist_push(&world, sp_1);
  spherelist_push(&world, sp_2);
  // Camera
  double focal_length = 1.0;
  double viewport_height = 2.0;
  double viewport_width =
      viewport_height * (double)(image_width) / image_height;
  point3 camera_center = VEC3(0, 0, 0);
  // calculate the vectors across the horizontal and down the vertical viewport
  // edges.
  vec3 viewport_u = VEC3(viewport_width, 0, 0);
  vec3 viewport_v = VEC3(0, -viewport_height, 0);
  // calculate the horizontal and vertical delta vectors from pixel to pixel.
  vec3 pixel_delta_u = vec3_div(viewport_u, image_width);
  vec3 pixel_delta_v = vec3_div(viewport_v, image_height);
  // calculate the location of the upper left pixel.
  vec3 viewport_upper_left =
      vec3_sub(vec3_sub(vec3_sub(camera_center, VEC3(0, 0, focal_length)),
                        vec3_div(viewport_u, 2)),
               vec3_div(viewport_v, 2));
  vec3 pixel00_loc =
      vec3_add(viewport_upper_left,
               (vec3_scalar(vec3_add(pixel_delta_u, pixel_delta_v), 0.5)));
  // Render
  printf("P3\n%d %d\n255\n", image_width, image_height);
  for (int j = 0; j < image_height; j++) {
    /* printf("\rScanlines remaining: %d ", (image_height - j)); */
    for (int i = 0; i < image_width; i++) {
      vec3 pixel_center =
          vec3_add(pixel00_loc, vec3_add(vec3_scalar(pixel_delta_u, i),
                                         (vec3_scalar(pixel_delta_v, j))));
      vec3 ray_direction = vec3_sub(pixel_center, camera_center);
      ray r = ray_create(camera_center, ray_direction);
      color pixel_color = ray_color(r,&world);
      write_color(pixel_color);
    }
  }

  /* printf("\rDone.               \n"); */
  return 0;
}
