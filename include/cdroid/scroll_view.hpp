#pragma once

#include "cdroid/view.hpp"

namespace cdroid {

// Single-child vertical scroller. The child is non-owning and must outlive this view.
class ScrollView final : public View {
public:
    void set_content(View* content);
    View* content() const noexcept { return content_; }
    std::int32_t scroll_y() const noexcept { return scroll_y_; }
    void scroll_to(std::int32_t y);
    bool dispatch_pointer(const PointerEvent& event) override;
protected:
    void on_measure(MeasureSpec width, MeasureSpec height) override;
    void on_layout(const Rect& bounds) override;
    void on_draw(Canvas& canvas) override;
private:
    void clamp_scroll();
    View* content_{nullptr};
    std::int32_t scroll_y_{0};
    float last_y_{0};
    float down_y_{0};
    bool pointer_active_{false};
    bool dragging_{false};
    bool child_cancelled_{false};
};

} // namespace cdroid
