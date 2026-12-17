#include "cdroid/cdroid.h"
#include "cdroid/view.hpp"

#include <new>

struct cdroid_view {
    cdroid::View value;
    cdroid_invalidate_fn callback{nullptr};
    void* user_data{nullptr};
};

namespace {
cdroid::MeasureMode to_mode(cdroid_measure_mode mode) {
    switch (mode) {
    case CDROID_EXACTLY: return cdroid::MeasureMode::Exactly;
    case CDROID_AT_MOST: return cdroid::MeasureMode::AtMost;
    default: return cdroid::MeasureMode::Unspecified;
    }
}
}

extern "C" {
cdroid_view* cdroid_view_create(void) {
    auto* view = new (std::nothrow) cdroid_view{};
    if (view) view->value.set_invalidate_callback([view](cdroid::View&) {
        if (view->callback) view->callback(view, view->user_data);
    });
    return view;
}
void cdroid_view_destroy(cdroid_view* view) { delete view; }
void cdroid_view_set_visibility(cdroid_view* view, cdroid_visibility visibility) {
    if (!view) return;
    const auto v = visibility == CDROID_INVISIBLE ? cdroid::Visibility::Invisible :
                   visibility == CDROID_GONE ? cdroid::Visibility::Gone : cdroid::Visibility::Visible;
    view->value.set_visibility(v);
}
cdroid_visibility cdroid_view_get_visibility(const cdroid_view* view) {
    if (!view) return CDROID_GONE;
    switch (view->value.visibility()) {
    case cdroid::Visibility::Invisible: return CDROID_INVISIBLE;
    case cdroid::Visibility::Gone: return CDROID_GONE;
    default: return CDROID_VISIBLE;
    }
}
void cdroid_view_measure(cdroid_view* view, cdroid_measure_mode wm, int32_t ws,
                         cdroid_measure_mode hm, int32_t hs) {
    if (view) view->value.measure({to_mode(wm), ws}, {to_mode(hm), hs});
}
int32_t cdroid_view_get_measured_width(const cdroid_view* view) { return view ? view->value.measured_width() : 0; }
int32_t cdroid_view_get_measured_height(const cdroid_view* view) { return view ? view->value.measured_height() : 0; }
void cdroid_view_layout(cdroid_view* view, int32_t l, int32_t t, int32_t r, int32_t b) {
    if (view) view->value.layout(l, t, r, b);
}
void cdroid_view_get_bounds(const cdroid_view* view, int32_t* l, int32_t* t, int32_t* r, int32_t* b) {
    if (!view) return;
    const auto& rect = view->value.bounds();
    if (l) *l = rect.left;
    if (t) *t = rect.top;
    if (r) *r = rect.right;
    if (b) *b = rect.bottom;
}
void cdroid_view_set_invalidate_callback(cdroid_view* view, cdroid_invalidate_fn cb, void* data) {
    if (!view) return;
    view->callback = cb;
    view->user_data = data;
}
}
