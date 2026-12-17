#include "cdroid/view.hpp"
#include "cdroid/canvas.hpp"

#include <algorithm>
#include <utility>

namespace cdroid {

void View::set_visibility(Visibility value) {
    if (visibility_ == value) return;
    visibility_ = value;
    invalidate();
}

void View::measure(MeasureSpec width, MeasureSpec height) {
    on_measure(width, height);
    measured_width_ = std::max<std::int32_t>(0, measured_width_);
    measured_height_ = std::max<std::int32_t>(0, measured_height_);
}

void View::layout(std::int32_t left, std::int32_t top,
                  std::int32_t right, std::int32_t bottom) {
    if (right < left) right = left;
    if (bottom < top) bottom = top;
    const Rect next{left, top, right, bottom};
    if (next.left == bounds_.left && next.top == bounds_.top &&
        next.right == bounds_.right && next.bottom == bounds_.bottom) return;
    bounds_ = next;
    on_layout(bounds_);
    invalidate();
}

void View::set_invalidate_callback(InvalidateCallback callback) {
    invalidate_callback_ = std::move(callback);
}

void View::invalidate() {
    if (invalidate_callback_) invalidate_callback_(*this);
}

void View::set_on_click(std::function<void()> callback) {
    click_callback_ = std::move(callback);
}

bool View::dispatch_pointer(const PointerEvent& event) {
    const bool inside = event.x >= bounds_.left && event.x < bounds_.right &&
                        event.y >= bounds_.top && event.y < bounds_.bottom;
    const auto old_state = interaction_state_;
    bool handled = false;
    switch (event.action) {
    case PointerAction::Down:
        pointer_captured_ = inside;
        interaction_state_ = inside ? InteractionState::Pressed : InteractionState::Normal;
        handled = inside;
        break;
    case PointerAction::Move:
        interaction_state_ = pointer_captured_ ? (inside ? InteractionState::Pressed : InteractionState::Hovered)
                                               : (inside ? InteractionState::Hovered : InteractionState::Normal);
        handled = pointer_captured_ || inside;
        break;
    case PointerAction::Up:
        handled = pointer_captured_ || inside;
        if (pointer_captured_ && inside && click_callback_) click_callback_();
        pointer_captured_ = false;
        interaction_state_ = inside ? InteractionState::Hovered : InteractionState::Normal;
        break;
    case PointerAction::Scroll:
        handled = false;
        break;
    case PointerAction::Cancel:
        handled = pointer_captured_;
        pointer_captured_ = false;
        interaction_state_ = InteractionState::Normal;
        break;
    }
    if (old_state != interaction_state_) invalidate();
    if (handled) {
        on_pointer_event(event);
        return true;
    }
    return false;
}

void View::draw(Canvas& canvas) {
    if (visibility_ == Visibility::Visible) on_draw(canvas);
}

bool View::on_pointer_event(const PointerEvent&) { return false; }
void View::on_draw(Canvas&) {}

void View::on_measure(MeasureSpec width, MeasureSpec height) {
    measured_width_ = resolve_size(0, width);
    measured_height_ = resolve_size(0, height);
}

void View::on_layout(const Rect&) {}

std::int32_t View::resolve_size(std::int32_t desired, MeasureSpec spec) noexcept {
    desired = std::max<std::int32_t>(0, desired);
    const auto limit = std::max<std::int32_t>(0, spec.size);
    switch (spec.mode) {
    case MeasureMode::Exactly: return limit;
    case MeasureMode::AtMost: return std::min(desired, limit);
    case MeasureMode::Unspecified: return desired;
    }
    return desired;
}

} // namespace cdroid
