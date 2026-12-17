#include "cdroid/material_widgets.hpp"

#include <algorithm>

namespace cdroid {

MaterialButton::MaterialButton(const Font& font, std::string label) : TextView(font, std::move(label)) {
    set_text_color(on_primary_);
}
void MaterialButton::set_theme(Color primary, Color pressed, Color on_primary) {
    primary_ = primary; pressed_ = pressed; on_primary_ = on_primary;
    set_text_color(on_primary_);
    invalidate();
}
void MaterialButton::set_corner_radius(float radius) { radius_ = std::max(0.0f, radius); invalidate(); }
void MaterialButton::on_draw(Canvas& canvas) {
    const auto color = interaction_state() == InteractionState::Pressed ? pressed_ : primary_;
    const auto& b = bounds();
    canvas.fill_round_rect({b.left, b.top, b.right, b.bottom}, radius_, color);
    TextView::on_draw(canvas);
}

CardView::CardView(Orientation orientation) : LinearLayout(orientation) {}
void CardView::set_surface(Color color) { surface_ = color; invalidate(); }
void CardView::set_corner_radius(float radius) { radius_ = std::max(0.0f, radius); invalidate(); }
void CardView::on_draw(Canvas& canvas) {
    const auto& b = bounds();
    canvas.fill_round_rect({b.left, b.top, b.right, b.bottom}, radius_, surface_);
    LinearLayout::on_draw(canvas);
}

} // namespace cdroid
