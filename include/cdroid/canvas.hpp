#pragma once

#include <cstdint>
#include <vector>
#include <string_view>

namespace cdroid {

class Font;

struct Color {
    std::uint8_t red{0}, green{0}, blue{0}, alpha{255};
};
struct CanvasRect { std::int32_t left, top, right, bottom; };

// Renderer-neutral drawing API. Coordinates are integer pixels; colors are RGBA.
class Canvas {
public:
    virtual ~Canvas() = default;
    virtual void clear(Color color) = 0;
    virtual void fill_rect(CanvasRect rect, Color color) = 0;
    virtual void fill_round_rect(CanvasRect rect, float radius, Color color) = 0;
    virtual void draw_text(const Font& font, std::string_view utf8, std::int32_t x,
                           std::int32_t baseline_y, float pixel_height, Color color) = 0;
    virtual void push_clip(CanvasRect rect) = 0;
    virtual void pop_clip() = 0;
};

// Deterministic CPU backend intended for tests, headless use, and adapters.
class SoftwareCanvas final : public Canvas {
public:
    SoftwareCanvas(std::int32_t width, std::int32_t height);
    std::int32_t width() const noexcept { return width_; }
    std::int32_t height() const noexcept { return height_; }
    const std::vector<std::uint8_t>& pixels() const noexcept { return pixels_; }
    void clear(Color color) override;
    void fill_rect(CanvasRect rect, Color color) override;
    void fill_round_rect(CanvasRect rect, float radius, Color color) override;
    void draw_text(const Font& font, std::string_view utf8, std::int32_t x,
                   std::int32_t baseline_y, float pixel_height, Color color) override;
    void push_clip(CanvasRect rect) override;
    void pop_clip() override;
private:
    std::int32_t width_, height_;
    std::vector<std::uint8_t> pixels_;
    std::vector<CanvasRect> clips_;
};

} // namespace cdroid
