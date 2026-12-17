#include "cdroid/linear_layout.hpp"
#include "cdroid/canvas.hpp"

#include <algorithm>
#include <cstdint>

namespace cdroid {

void LinearLayout::add_child(View& child) {
    if (std::find(children_.begin(), children_.end(), &child) == children_.end()) {
        children_.push_back(&child);
        invalidate();
    }
}
void LinearLayout::clear_children() { children_.clear(); invalidate(); }
void LinearLayout::set_padding(std::int32_t l, std::int32_t t, std::int32_t r, std::int32_t b) {
    left_ = std::max(0, l); top_ = std::max(0, t);
    right_ = std::max(0, r); bottom_ = std::max(0, b);
    invalidate();
}
void LinearLayout::set_gap(std::int32_t value) { gap_ = std::max(0, value); invalidate(); }

void LinearLayout::on_measure(MeasureSpec width, MeasureSpec height) {
    std::int64_t main = 0, cross = 0;
    std::size_t count = 0;
    for (auto* child : children_) {
        if (!child || child->visibility() == Visibility::Gone) continue;
        child->measure({MeasureMode::Unspecified, 0}, {MeasureMode::Unspecified, 0});
        const auto cw = child->measured_width(), ch = child->measured_height();
        main += orientation_ == Orientation::Vertical ? ch : cw;
        cross = std::max<std::int64_t>(cross, orientation_ == Orientation::Vertical ? cw : ch);
        ++count;
    }
    if (count > 1) main += static_cast<std::int64_t>(count - 1) * gap_;
    const auto content_w = (orientation_ == Orientation::Vertical ? cross : main) + left_ + right_;
    const auto content_h = (orientation_ == Orientation::Vertical ? main : cross) + top_ + bottom_;
    struct Resolver : View { using View::resolve_size; };
    // Store resolved values via the base measurement behavior, then constraints are applied below.
    View::on_measure({MeasureMode::Exactly, Resolver::resolve_size(static_cast<std::int32_t>(content_w), width)},
                     {MeasureMode::Exactly, Resolver::resolve_size(static_cast<std::int32_t>(content_h), height)});
}

void LinearLayout::on_layout(const Rect& bounds) {
    std::int32_t cursor = orientation_ == Orientation::Vertical ? bounds.top + top_ : bounds.left + left_;
    const auto content_right = std::max(bounds.left + left_, bounds.right - right_);
    const auto content_bottom = std::max(bounds.top + top_, bounds.bottom - bottom_);
    bool first = true;
    for (auto* child : children_) {
        if (!child || child->visibility() == Visibility::Gone) continue;
        if (!first) cursor += gap_;
        first = false;
        auto w = std::min(child->measured_width(), content_right - (bounds.left + left_));
        auto h = std::min(child->measured_height(), content_bottom - (bounds.top + top_));
        if (orientation_ == Orientation::Vertical) {
            child->layout(bounds.left + left_, cursor, bounds.left + left_ + std::max(0, w), cursor + std::max(0, h));
            cursor += std::max(0, h);
        } else {
            child->layout(cursor, bounds.top + top_, cursor + std::max(0, w), bounds.top + top_ + std::max(0, h));
            cursor += std::max(0, w);
        }
    }
}

bool LinearLayout::dispatch_pointer(const PointerEvent& event) {
    for (auto it = children_.rbegin(); it != children_.rend(); ++it) {
        if (*it && (*it)->dispatch_pointer(event)) return true;
    }
    return View::dispatch_pointer(event);
}

void LinearLayout::on_draw(Canvas& canvas) {
    for (auto* child : children_) if (child) child->draw(canvas);
}

} // namespace cdroid
