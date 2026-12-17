#include "cdroid/canvas.hpp"
#include "cdroid/font.hpp"

#include <algorithm>
#include <limits>
#include <stdexcept>

namespace cdroid {
namespace {
CanvasRect intersect(CanvasRect a, CanvasRect b) {
    return {std::max(a.left, b.left), std::max(a.top, b.top),
            std::min(a.right, b.right), std::min(a.bottom, b.bottom)};
}
}

SoftwareCanvas::SoftwareCanvas(std::int32_t width, std::int32_t height)
    : width_(width), height_(height) {
    if (width < 0 || height < 0 ||
        static_cast<std::uint64_t>(width) * static_cast<std::uint64_t>(height) >
            std::numeric_limits<std::size_t>::max() / 4)
        throw std::invalid_argument("invalid canvas dimensions");
    pixels_.resize(static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * 4);
    clips_.push_back({0, 0, width, height});
}

void SoftwareCanvas::clear(Color c) {
    for (std::size_t i = 0; i < pixels_.size(); i += 4) {
        pixels_[i] = c.red; pixels_[i + 1] = c.green;
        pixels_[i + 2] = c.blue; pixels_[i + 3] = c.alpha;
    }
}

void SoftwareCanvas::fill_rect(CanvasRect rect, Color c) {
    auto area = intersect(intersect(rect, clips_.back()), {0, 0, width_, height_});
    if (area.right <= area.left || area.bottom <= area.top) return;
    for (auto y = area.top; y < area.bottom; ++y) {
        for (auto x = area.left; x < area.right; ++x) {
            const auto i = (static_cast<std::size_t>(y) * width_ + x) * 4;
            pixels_[i] = c.red; pixels_[i + 1] = c.green;
            pixels_[i + 2] = c.blue; pixels_[i + 3] = c.alpha;
        }
    }
}

void SoftwareCanvas::fill_round_rect(CanvasRect rect, float radius, Color color) {
    const float max_radius = std::max(0.0f, std::min(rect.right - rect.left, rect.bottom - rect.top) / 2.0f);
    radius = std::max(0.0f, std::min(radius, max_radius));
    if (radius == 0.0f) {
        fill_rect(rect, color);
        return;
    }
    const float squared = radius * radius;
    for (std::int32_t y = rect.top; y < rect.bottom; ++y) {
        for (std::int32_t x = rect.left; x < rect.right; ++x) {
            const float cx = std::max(static_cast<float>(rect.left) + radius,
                std::min(static_cast<float>(rect.right) - radius, x + 0.5f));
            const float cy = std::max(static_cast<float>(rect.top) + radius,
                std::min(static_cast<float>(rect.bottom) - radius, y + 0.5f));
            const float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
            if (dx * dx + dy * dy <= squared) fill_rect({x, y, x + 1, y + 1}, color);
        }
    }
}

void SoftwareCanvas::draw_text(const Font& font, std::string_view text, std::int32_t x,
                                std::int32_t baseline, float height, Color color) {
    const auto codes = decode_utf8(text);
    int previous = 0;
    for (const auto cp : codes) {
        const auto glyph = font.rasterize(cp, height);
        const int left = x + glyph.offset_x;
        const int top = baseline + glyph.offset_y;
        for (int gy = 0; gy < glyph.height; ++gy) {
            for (int gx = 0; gx < glyph.width; ++gx) {
                const int px = left + gx, py = top + gy;
                if (px < 0 || py < 0 || px >= width_ || py >= height_ ||
                    px < clips_.back().left || py < clips_.back().top ||
                    px >= clips_.back().right || py >= clips_.back().bottom) continue;
                const auto coverage = glyph.alpha[static_cast<std::size_t>(gy) * glyph.width + gx];
                const unsigned sa = static_cast<unsigned>(coverage) * color.alpha / 255;
                const auto idx = (static_cast<std::size_t>(py) * width_ + px) * 4;
                const unsigned da = pixels_[idx + 3];
                const unsigned oa = sa + da * (255 - sa) / 255;
                if (oa == 0) continue;
                for (int channel = 0; channel < 3; ++channel) {
                    const unsigned sc = channel == 0 ? color.red : channel == 1 ? color.green : color.blue;
                    const unsigned dc = pixels_[idx + channel];
                    pixels_[idx + channel] = static_cast<std::uint8_t>((sc * sa + dc * da * (255 - sa) / 255) / oa);
                }
                pixels_[idx + 3] = static_cast<std::uint8_t>(oa);
            }
        }
        x += glyph.advance;
        (void)previous;
    }
}

void SoftwareCanvas::push_clip(CanvasRect rect) {
    clips_.push_back(intersect(clips_.back(), rect));
}

void SoftwareCanvas::pop_clip() {
    if (clips_.size() > 1) clips_.pop_back();
}

} // namespace cdroid
