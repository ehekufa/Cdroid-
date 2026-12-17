#pragma once

#include "cdroid/canvas.hpp"
#include <SDL.h>
#include <vector>

namespace cdroid {

// SDL2 adapter. The SDL_Renderer is owned by the caller and must outlive this object.
class SdlCanvas final : public Canvas {
public:
    explicit SdlCanvas(SDL_Renderer* renderer);
    void clear(Color color) override;
    void fill_rect(CanvasRect rect, Color color) override;
    void fill_round_rect(CanvasRect rect, float radius, Color color) override;
    void draw_text(const Font& font, std::string_view utf8, std::int32_t x,
                   std::int32_t baseline_y, float pixel_height, Color color) override;
    void push_clip(CanvasRect rect) override;
    void pop_clip() override;
private:
    SDL_Renderer* renderer_;
    std::vector<CanvasRect> clips_;
};

} // namespace cdroid
