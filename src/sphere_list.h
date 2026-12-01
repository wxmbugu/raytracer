#ifndef HITTABLE_LIST_H
#define HITTABLE_LIST_H

#include "hittable.h"
#include "interval.h"
#include "sphere.h"
#include <stdio.h>
#include <stdlib.h>
typedef struct {
    size_t size;
    size_t capacity;
    sphere *objects;
} SphereList;

static inline SphereList spherelist_init(size_t cap) {
    SphereList list = {
        .capacity = cap,
    };

    sphere *temp = (sphere *)realloc(list.objects, cap * sizeof(*list.objects));
    if (temp == NULL) {
        fprintf(stderr, "realloc failed");
    }

    list.objects = temp;
    return list;
}

static inline void spherelist_push(SphereList *list, sphere object) {
    if (list->size >= list->capacity) {
        size_t new_capacity = list->capacity ? list->capacity * 2 : 1;
        sphere *temp = (sphere *)realloc(list->objects,
                                         new_capacity * sizeof(*list->objects));
        if (temp == NULL) {
            fprintf(stderr, "realloc failed");
        }
        list->objects = temp;
        list->capacity = new_capacity;
    }
    list->objects[list->size++] = object;
}
static inline void spherelist_free(SphereList *list) {
    list->size = 0;
    list->capacity = 0;
    free(list->objects);
}
static inline bool spherelist_hit(SphereList list, ray r, interval ray_t,
                                  hit_record *rec) {
    hit_record temp_rec;
    bool hit_anything = false;
    double closest_so_far = ray_t.max;
    for (size_t i = 0; i < list.size; i++) {
        if (sphere_hit(list.objects[i], r, INTERVAL(ray_t.min, closest_so_far),
                       &temp_rec)) {
            hit_anything = true;
            closest_so_far = temp_rec.t;
            *rec = temp_rec;
        }
    }
    return hit_anything;
}
#endif
