#pragma once

#include "cdroid/canvas.hpp"
#include "cdroid/font.hpp"
#include "cdroid/view.hpp"
#include <string>

namespace cdroid {

class TextView : public View {
public:
    explicit TextView(const Font& font, std::string text = {});
    void set_text(std::string text);
    const std::string& text() const noexcept { return text_; }
    void set_text_color(Color color);
    void set_text_size(float pixels);
protected:
    void on_measure(MeasureSpec width, MeasureSpec height) override;
    void on_draw(Canvas& canvas) override;
private:
    const Font* font_;
    std::string text_;
    Color color_{0x1D, 0x1B, 0x20, 0xFF};
    float size_{16.0f};
};

} // namespace cdroid
