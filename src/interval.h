#ifndef INTERVAL_H
#define INTERVAL_H

typedef struct {
    double min, max;
} interval;

#define INTERVAL(a, b) ((interval){.min = (a), .max = (b)})
static inline double interval_size(interval i) { return i.max - i.min; }
static inline bool interval_contains(interval i, double x) {
    return i.min <= x && x <= i.max;
}
static inline bool interval_surrounds(interval i, double x) {
    return i.min < x && x < i.max;
}
static inline double interval_clamp(interval i, double x) {
    if (x < i.min)
        return i.min;
    if (x > i.max)
        return i.max;
    return x;
}

#endif
