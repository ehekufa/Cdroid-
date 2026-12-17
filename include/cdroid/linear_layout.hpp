#pragma once

#include "cdroid/view.hpp"
#include <vector>

namespace cdroid {

enum class Orientation : std::uint8_t { Horizontal, Vertical };

// Non-owning linear container. Children must outlive the layout.
class LinearLayout : public View {
public:
    explicit LinearLayout(Orientation orientation) : orientation_(orientation) {}
    void add_child(View& child);
    void clear_children();
    void set_padding(std::int32_t left, std::int32_t top,
                     std::int32_t right, std::int32_t bottom);
    void set_gap(std::int32_t gap);
    const std::vector<View*>& children() const noexcept { return children_; }
    bool dispatch_pointer(const PointerEvent& event) override;
protected:
    void on_measure(MeasureSpec width, MeasureSpec height) override;
    void on_layout(const Rect& bounds) override;
    void on_draw(Canvas& canvas) override;
private:
    Orientation orientation_;
    std::vector<View*> children_;
    std::int32_t left_{0}, top_{0}, right_{0}, bottom_{0}, gap_{0};
};

} // namespace cdroid
