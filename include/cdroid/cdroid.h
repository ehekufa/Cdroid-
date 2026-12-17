#ifndef CDROID_CDROID_H
#define CDROID_CDROID_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct cdroid_view cdroid_view;
typedef enum cdroid_visibility {
    CDROID_VISIBLE = 0,
    CDROID_INVISIBLE = 1,
    CDROID_GONE = 2
} cdroid_visibility;
typedef enum cdroid_measure_mode {
    CDROID_UNSPECIFIED = 0,
    CDROID_EXACTLY = 1,
    CDROID_AT_MOST = 2
} cdroid_measure_mode;
typedef void (*cdroid_invalidate_fn)(cdroid_view* view, void* user_data);

cdroid_view* cdroid_view_create(void);
void cdroid_view_destroy(cdroid_view* view);
void cdroid_view_set_visibility(cdroid_view* view, cdroid_visibility visibility);
cdroid_visibility cdroid_view_get_visibility(const cdroid_view* view);
void cdroid_view_measure(cdroid_view* view, cdroid_measure_mode width_mode,
                         int32_t width_size, cdroid_measure_mode height_mode,
                         int32_t height_size);
int32_t cdroid_view_get_measured_width(const cdroid_view* view);
int32_t cdroid_view_get_measured_height(const cdroid_view* view);
void cdroid_view_layout(cdroid_view* view, int32_t left, int32_t top,
                        int32_t right, int32_t bottom);
void cdroid_view_get_bounds(const cdroid_view* view, int32_t* left, int32_t* top,
                            int32_t* right, int32_t* bottom);
void cdroid_view_set_invalidate_callback(cdroid_view* view,
                                         cdroid_invalidate_fn callback,
                                         void* user_data);

#ifdef __cplusplus
}
#endif
#endif
