#pragma once

#include "cdroid/linear_layout.hpp"
#include "cdroid/text_view.hpp"

namespace cdroid {

class MaterialButton final : public TextView {
public:
    MaterialButton(const Font& font, std::string label = {});
    void set_theme(Color primary, Color pressed, Color on_primary);
    void set_corner_radius(float radius);
protected:
    void on_draw(Canvas& canvas) override;
private:
    Color primary_{0x67, 0x50, 0xA4, 0xFF};
    Color pressed_{0x4F, 0x37, 0x84, 0xFF};
    Color on_primary_{0xFF, 0xFF, 0xFF, 0xFF};
    float radius_{20.0f};
};

class CardView : public LinearLayout {
public:
    explicit CardView(Orientation orientation);
    void set_surface(Color color);
    void set_corner_radius(float radius);
protected:
    void on_draw(Canvas& canvas) override;
private:
    Color surface_{0xF3, 0xED, 0xF7, 0xFF};
    float radius_{24.0f};
};

} // namespace cdroid
