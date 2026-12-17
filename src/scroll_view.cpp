#include "cdroid/scroll_view.hpp"
#include "cdroid/canvas.hpp"

#include <algorithm>
#include <cmath>

namespace cdroid {

void ScrollView::set_content(View* content) { content_ = content; scroll_y_ = 0; invalidate(); }
void ScrollView::scroll_to(std::int32_t y) {
    const auto old = scroll_y_;
    scroll_y_ = y;
    clamp_scroll();
    if (old != scroll_y_) {
        if (content_) on_layout(bounds());
        invalidate();
    }
}
void ScrollView::clamp_scroll() {
    const int content_height = content_ ? content_->measured_height() : 0;
    scroll_y_ = std::max(0, std::min(scroll_y_, std::max(0, content_height - bounds().height())));
}

void ScrollView::on_measure(MeasureSpec width, MeasureSpec height) {
    const int available_width = width.mode == MeasureMode::Unspecified ? 0 : std::max(0, width.size);
    if (content_) content_->measure({MeasureMode::Exactly, available_width}, {MeasureMode::Unspecified, 0});
    const int desired_height = height.mode == MeasureMode::Unspecified ?
        (content_ ? content_->measured_height() : 0) : height.size;
    View::on_measure({MeasureMode::Exactly, resolve_size(available_width, width)},
                     {MeasureMode::Exactly, resolve_size(desired_height, height)});
}

void ScrollView::on_layout(const Rect& b) {
    clamp_scroll();
    if (!content_) return;
    content_->layout(b.left, b.top - scroll_y_, b.right, b.top - scroll_y_ + content_->measured_height());
}

void ScrollView::on_draw(Canvas& canvas) {
    if (!content_) return;
    const auto& b = bounds();
    canvas.push_clip({b.left, b.top, b.right, b.bottom});
    content_->draw(canvas);
    canvas.pop_clip();
}

bool ScrollView::dispatch_pointer(const PointerEvent& event) {
    const auto& b = bounds();
    const bool inside = event.x >= b.left && event.x < b.right && event.y >= b.top && event.y < b.bottom;
    if (event.action == PointerAction::Scroll) {
        if (!inside) return false;
        scroll_to(scroll_y_ - static_cast<int>(event.delta_y));
        return true;
    }
    if (event.action == PointerAction::Down) {
        if (!inside) return false;
        down_y_ = last_y_ = event.y;
        pointer_active_ = true;
        dragging_ = false;
        child_cancelled_ = false;
        return content_ ? content_->dispatch_pointer(event) : true;
    }
    if (event.action == PointerAction::Move) {
        if (!pointer_active_) return false;
        const float distance = event.y - down_y_;
        if (!dragging_ && std::abs(distance) > 6.0f) {
            dragging_ = true;
            if (content_) content_->dispatch_pointer({PointerAction::Cancel, event.x, event.y});
            child_cancelled_ = true;
        }
        if (dragging_) {
            scroll_to(scroll_y_ + static_cast<int>(last_y_ - event.y));
            last_y_ = event.y;
            return true;
        }
        return content_ && content_->dispatch_pointer(event);
    }
    if (event.action == PointerAction::Up || event.action == PointerAction::Cancel) {
        if (!child_cancelled_ && content_) content_->dispatch_pointer(event);
        const bool consumed = dragging_ || inside;
        pointer_active_ = false;
        dragging_ = false;
        child_cancelled_ = false;
        down_y_ = last_y_ = 0;
        return consumed;
    }
    return false;
}

} // namespace cdroid
