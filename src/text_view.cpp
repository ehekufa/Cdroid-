#include "cdroid/text_view.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace cdroid {

TextView::TextView(const Font& font, std::string text) : font_(&font), text_(std::move(text)) {}
void TextView::set_text(std::string text) { if (text_ != text) { text_ = std::move(text); invalidate(); } }
void TextView::set_text_color(Color color) { color_ = color; invalidate(); }
void TextView::set_text_size(float pixels) { size_ = std::max(1.0f, pixels); invalidate(); }

void TextView::on_measure(MeasureSpec width, MeasureSpec height) {
    const auto desired_w = font_->measure_text(text_, size_);
    const auto desired_h = font_->line_height(size_);
    struct Resolver : View { using View::resolve_size; };
    View::on_measure({MeasureMode::Exactly, Resolver::resolve_size(desired_w, width)},
                     {MeasureMode::Exactly, Resolver::resolve_size(desired_h, height)});
}

void TextView::on_draw(Canvas& canvas) {
    const auto text_width = font_->measure_text(text_, size_);
    const auto x = bounds().left + std::max(0, (bounds().width() - text_width) / 2);
    const auto y = bounds().top + (bounds().height() - font_->line_height(size_)) / 2;
    canvas.draw_text(*font_, text_, x, y, size_, color_);
}

} // namespace cdroid
