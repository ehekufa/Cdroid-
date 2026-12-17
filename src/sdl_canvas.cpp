#include "cdroid/sdl_canvas.hpp"
#include "cdroid/font.hpp"

#include <algorithm>
#include <stdexcept>

namespace cdroid {
namespace {
CanvasRect intersect_rect(CanvasRect a, CanvasRect b) {
    return {std::max(a.left, b.left), std::max(a.top, b.top),
            std::min(a.right, b.right), std::min(a.bottom, b.bottom)};
}
}

SdlCanvas::SdlCanvas(SDL_Renderer* renderer) : renderer_(renderer) {
    if (!renderer_) throw std::invalid_argument("SdlCanvas requires a renderer");
    int width = 0, height = 0;
    if (SDL_GetRendererOutputSize(renderer_, &width, &height) != 0)
        throw std::runtime_error(SDL_GetError());
    clips_.push_back({0, 0, width, height});
    SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
}

void SdlCanvas::clear(Color color) {
    SDL_SetRenderDrawColor(renderer_, color.red, color.green, color.blue, color.alpha);
    SDL_RenderClear(renderer_);
}

void SdlCanvas::fill_rect(CanvasRect rect, Color color) {
    const auto area = intersect_rect(rect, clips_.back());
    if (area.right <= area.left || area.bottom <= area.top) return;
    SDL_Rect native{area.left, area.top, area.right - area.left, area.bottom - area.top};
    SDL_SetRenderDrawColor(renderer_, color.red, color.green, color.blue, color.alpha);
    SDL_RenderFillRect(renderer_, &native);
}

void SdlCanvas::fill_round_rect(CanvasRect rect, float radius, Color color) {
    const float max_radius = std::max(0.0f, std::min(rect.right - rect.left, rect.bottom - rect.top) / 2.0f);
    radius = std::max(0.0f, std::min(radius, max_radius));
    SDL_SetRenderDrawColor(renderer_, color.red, color.green, color.blue, color.alpha);
    const auto clipped = intersect_rect(rect, clips_.back());
    const float r2 = radius * radius;
    for (int y = clipped.top; y < clipped.bottom; ++y) {
        for (int x = clipped.left; x < clipped.right; ++x) {
            const float cx = std::max(static_cast<float>(rect.left) + radius,
                std::min(static_cast<float>(rect.right) - radius, x + 0.5f));
            const float cy = std::max(static_cast<float>(rect.top) + radius,
                std::min(static_cast<float>(rect.bottom) - radius, y + 0.5f));
            const float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
            if (radius == 0.0f || dx * dx + dy * dy <= r2) SDL_RenderDrawPoint(renderer_, x, y);
        }
    }
}

void SdlCanvas::draw_text(const Font& font, std::string_view text, std::int32_t x,
                          std::int32_t baseline, float height, Color color) {
    for (const auto cp : decode_utf8(text)) {
        const auto glyph = font.rasterize(cp, height);
        for (int gy = 0; gy < glyph.height; ++gy) {
            for (int gx = 0; gx < glyph.width; ++gx) {
                const int px = x + glyph.offset_x + gx;
                const int py = baseline + glyph.offset_y + gy;
                if (px < clips_.back().left || py < clips_.back().top ||
                    px >= clips_.back().right || py >= clips_.back().bottom) continue;
                const auto alpha = static_cast<std::uint8_t>(glyph.alpha[static_cast<std::size_t>(gy) * glyph.width + gx] * color.alpha / 255);
                if (!alpha) continue;
                SDL_SetRenderDrawColor(renderer_, color.red, color.green, color.blue, alpha);
                SDL_RenderDrawPoint(renderer_, px, py);
            }
        }
        x += glyph.advance;
    }
}

void SdlCanvas::push_clip(CanvasRect rect) {
    const auto area = intersect_rect(clips_.back(), rect);
    clips_.push_back(area);
    SDL_Rect native{area.left, area.top, std::max(0, area.right - area.left),
                    std::max(0, area.bottom - area.top)};
    SDL_RenderSetClipRect(renderer_, &native);
}

void SdlCanvas::pop_clip() {
    if (clips_.size() <= 1) return;
    clips_.pop_back();
    const auto& area = clips_.back();
    SDL_Rect native{area.left, area.top, area.right - area.left, area.bottom - area.top};
    SDL_RenderSetClipRect(renderer_, &native);
}

} // namespace cdroid
