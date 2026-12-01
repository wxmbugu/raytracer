// #include "src/hittable_list.h"
// #include <assert.h>
// #include <stdio.h>
// #include <stdlib.h>
//
// typedef int *array;
// size_t size = 0;
// size_t capacity = 256;
// typedef struct arr_Header {
//   size_t el_size;
//   size_t size;
//   size_t capacity;
// } Array_Hdr;
//
//
//
// #define array_hdr_init(cap, element, size_el)                                  \
//   ({                                                                           \
//     assert(element == NULL);                                                   \
//     Array_Hdr header = {                                                       \
//         .capacity = (cap),                                                     \
//         .el_size = (size_el),                                                  \
//     };                                                                         \
//     (element) = realloc((element), (cap) * (size_el));                         \
//     if ((element) == NULL) {                                                   \
//       fprintf(stderr, "realloc failed");                                       \
//       exit(EXIT_FAILURE);                                                      \
//     }                                                                          \
//     header;                                                                    \
//   })
//
// #define array_hdr_push(hdr, element, value)                                    \
//   do {                                                                         \
//     if ((hdr)->size >= (hdr)->capacity) {                                      \
//       size_t new_capacity = (hdr)->capacity ? (hdr)->capacity * 2 : 1;         \
//       void *temp = realloc(element, new_capacity * ((hdr)->el_size));          \
//       if (temp == NULL) {                                                      \
//         fprintf(stderr, "realloc failed");                                     \
//         break;                                                                 \
//       }                                                                        \
//       (element) = temp;                                                        \
//       (hdr)->capacity = new_capacity;                                          \
//     }                                                                          \
//     (element)[(hdr)->size++] = (value);                                        \
//   } while (0)
//
// #define array_hdr_free(hdr, element)                                           \
//   ({                                                                           \
//     free(element);                                                             \
//     (hdr)->capacity = 0;                                                       \
//     (hdr)->size = 0;                                                           \
//     (hdr)->el_size = 0;                                                        \
//   })
//
// int main(void) {
//     hittable_list records = record_arr_init(256, NULL);
//
//     for (size_t i = 0; i < 256 * 4; ++i) {
//         hit_record hr = {0};  /* Replace with a real record if needed. */
//         record_list_push(&records, hr);
//     }
//
//     printf("size = %zu, capacity = %zu\n",
//            records.size, records.capacity);
//
//
//     free(records.record);
//     return 0;
// }
//
