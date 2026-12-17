#include "cdroid/cdroid.h"
#include "cdroid/canvas.hpp"
#include "cdroid/material3.hpp"
#include "cdroid/linear_layout.hpp"
#include "cdroid/font.hpp"
#include "cdroid/scroll_view.hpp"
#include "cdroid/view.hpp"

#include <cassert>

class FixedSizeView : public cdroid::View {
protected:
    void on_measure(cdroid::MeasureSpec, cdroid::MeasureSpec) override {
        cdroid::View::on_measure({cdroid::MeasureMode::Exactly, 40},
                                 {cdroid::MeasureMode::Exactly, 20});
    }
};

class MeasuredView : public cdroid::View {
public:
    int invalidations{0};
protected:
    void on_measure(cdroid::MeasureSpec w, cdroid::MeasureSpec h) override {
        // Base view's intrinsic size is zero; Exactly constraints remain useful from C.
        cdroid::View::on_measure(w, h);
    }
};

int main() {
    const auto utf8 = cdroid::decode_utf8("Привет");
    assert(utf8.size() == 6 && utf8.front() == 0x41F);
    cdroid::SoftwareCanvas canvas(4, 3);
    canvas.clear({0, 0, 0, 255});
    canvas.push_clip({1, 1, 3, 3});
    canvas.fill_rect({0, 0, 4, 3}, {255, 20, 10, 255});
    canvas.pop_clip();
    const auto& px = canvas.pixels();
    assert(px[0] == 0 && px[3] == 255);
    assert(px[(1 * 4 + 1) * 4] == 255);
    assert(px[(1 * 4 + 3) * 4] == 0);
    cdroid::SoftwareCanvas rounded(8, 8);
    rounded.fill_round_rect({1, 1, 7, 7}, 3.0f, cdroid::material3::primary);
    assert(rounded.pixels()[(1 * 8 + 1) * 4] == 0);
    assert(rounded.pixels()[(3 * 8 + 3) * 4] == cdroid::material3::primary.red);
    cdroid_view* raw = cdroid_view_create();
    assert(raw);
    cdroid_view_measure(raw, CDROID_EXACTLY, 120, CDROID_AT_MOST, 80);
    assert(cdroid_view_get_measured_width(raw) == 120);
    assert(cdroid_view_get_measured_height(raw) == 0);
    cdroid_view_set_visibility(raw, CDROID_INVISIBLE);
    assert(cdroid_view_get_visibility(raw) == CDROID_INVISIBLE);
    cdroid_view_layout(raw, 2, 3, 40, 50);
    int l = 0, t = 0, r = 0, b = 0;
    cdroid_view_get_bounds(raw, &l, &t, &r, &b);
    assert(l == 2 && t == 3 && r == 40 && b == 50);
    cdroid_view_destroy(raw);

    FixedSizeView first, second;
    cdroid::LinearLayout column(cdroid::Orientation::Vertical);
    column.set_padding(4, 5, 4, 5);
    column.set_gap(3);
    column.add_child(first);
    column.add_child(second);
    column.measure({cdroid::MeasureMode::Unspecified, 0}, {cdroid::MeasureMode::Unspecified, 0});
    assert(column.measured_width() == 48 && column.measured_height() == 53);
    column.layout(0, 0, 48, 53);
    assert(first.bounds().left == 4 && first.bounds().top == 5);
    assert(second.bounds().top == 28);
    int clicks = 0;
    first.set_on_click([&] { ++clicks; });
    assert(column.dispatch_pointer({cdroid::PointerAction::Down, 10, 10}));
    assert(first.interaction_state() == cdroid::InteractionState::Pressed);
    assert(column.dispatch_pointer({cdroid::PointerAction::Up, 10, 10}));
    assert(clicks == 1 && first.interaction_state() == cdroid::InteractionState::Hovered);

    FixedSizeView row_one, row_two, row_three;
    cdroid::LinearLayout content(cdroid::Orientation::Vertical);
    content.add_child(row_one); content.add_child(row_two); content.add_child(row_three);
    cdroid::ScrollView scroller;
    scroller.set_content(&content);
    scroller.measure({cdroid::MeasureMode::Exactly, 40}, {cdroid::MeasureMode::Exactly, 25});
    scroller.layout(0, 0, 40, 25);
    assert(content.measured_height() == 60);
    scroller.scroll_to(12);
    assert(scroller.scroll_y() == 12 && row_one.bounds().top == -12);
    scroller.dispatch_pointer({cdroid::PointerAction::Scroll, 10, 10, 0, -8});
    assert(scroller.scroll_y() == 20);
    scroller.dispatch_pointer({cdroid::PointerAction::Down, 10, 20});
    scroller.dispatch_pointer({cdroid::PointerAction::Move, 10, 5});
    scroller.dispatch_pointer({cdroid::PointerAction::Up, 10, 5});
    assert(scroller.scroll_y() == 35);

    MeasuredView view;
    int calls = 0;
    view.set_invalidate_callback([&](cdroid::View&) { ++calls; });
    view.set_visibility(cdroid::Visibility::Gone);
    view.layout(0, 0, 10, 12);
    assert(calls == 2);
    view.measure({cdroid::MeasureMode::Exactly, 25}, {cdroid::MeasureMode::AtMost, 30});
    assert(view.measured_width() == 25 && view.measured_height() == 0);
}
