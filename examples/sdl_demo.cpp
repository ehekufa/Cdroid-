#include "cdroid/material_widgets.hpp"
#include "cdroid/sdl_canvas.hpp"

#include <SDL.h>
#include <array>
#include <iostream>
#include <memory>
#include <string>

namespace {
cdroid::Font load_font(const char* requested) {
    if (requested) return cdroid::Font(requested);
    constexpr std::array<const char*, 5> candidates{
        "/system/fonts/Roboto-Regular.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation2/LiberationSans-Regular.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf"};
    for (const auto* path : candidates) {
        try { return cdroid::Font(path); } catch (const std::exception&) {}
    }
    throw std::runtime_error("No TTF font found. Pass a .ttf path as the first argument.");
}
}

int main(int argc, char** argv) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init: " << SDL_GetError() << '\n';
        return 1;
    }
    SDL_Window* window = SDL_CreateWindow("Cdroid · Material 3 demo", SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED, 720, 520, SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!window) { std::cerr << SDL_GetError() << '\n'; SDL_Quit(); return 1; }
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) { std::cerr << SDL_GetError() << '\n'; SDL_DestroyWindow(window); SDL_Quit(); return 1; }

    int result = 0;
    try {
        auto font = load_font(argc > 1 ? argv[1] : nullptr);
        cdroid::TextView title(font, "Cdroid UI");
        title.set_text_size(28);
        cdroid::TextView subtitle(font, "Native C++ · Material 3 · SDL2");
        subtitle.set_text_size(15);
        cdroid::CardView card(cdroid::Orientation::Vertical);
        card.set_padding(24, 24, 24, 24);
        card.set_gap(14);
        cdroid::TextView status(font, "A tiny UI, no JVM required.");
        status.set_text_size(18);
        cdroid::TextView counter(font, "Button presses: 0");
        counter.set_text_size(16);
        cdroid::MaterialButton count_button(font, "Tap me");
        cdroid::MaterialButton theme_button(font, "Switch to dark theme");
        count_button.set_text_size(16);
        theme_button.set_text_size(16);

        int clicks = 0;
        bool dark = false;
        auto apply_theme = [&] {
            const cdroid::Color background = dark ? cdroid::Color{0x14,0x12,0x18,0xFF} : cdroid::Color{0xFE,0xF7,0xFF,0xFF};
            const cdroid::Color surface = dark ? cdroid::Color{0x21,0x1F,0x26,0xFF} : cdroid::Color{0xF3,0xED,0xF7,0xFF};
            const cdroid::Color ink = dark ? cdroid::Color{0xE6,0xE0,0xE9,0xFF} : cdroid::Color{0x1D,0x1B,0x20,0xFF};
            const cdroid::Color primary = dark ? cdroid::Color{0xD0,0xBC,0xFF,0xFF} : cdroid::Color{0x67,0x50,0xA4,0xFF};
            const cdroid::Color pressed = dark ? cdroid::Color{0xA8,0x91,0xD0,0xFF} : cdroid::Color{0x4F,0x37,0x84,0xFF};
            title.set_text_color(primary);
            subtitle.set_text_color(ink);
            status.set_text_color(ink);
            counter.set_text_color(ink);
            card.set_surface(surface);
            count_button.set_theme(primary, pressed, dark ? cdroid::Color{0x38,0x2E,0x4E,0xFF} : cdroid::Color{0xFF,0xFF,0xFF,0xFF});
            theme_button.set_theme(surface, primary, ink);
            theme_button.set_text(dark ? "Switch to light theme" : "Switch to dark theme");
        };
        count_button.set_on_click([&] { ++clicks; counter.set_text("Button presses: " + std::to_string(clicks)); });
        theme_button.set_on_click([&] { dark = !dark; apply_theme(); });
        card.add_child(status);
        card.add_child(counter);
        card.add_child(count_button);
        card.add_child(theme_button);
        apply_theme();

        bool running = true;
        while (running) {
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT || (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) running = false;
                else if (event.type == SDL_MOUSEMOTION)
                    card.dispatch_pointer({cdroid::PointerAction::Move, static_cast<float>(event.motion.x), static_cast<float>(event.motion.y)});
                else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
                    card.dispatch_pointer({cdroid::PointerAction::Down, static_cast<float>(event.button.x), static_cast<float>(event.button.y)});
                else if (event.type == SDL_MOUSEBUTTONUP && event.button.button == SDL_BUTTON_LEFT)
                    card.dispatch_pointer({cdroid::PointerAction::Up, static_cast<float>(event.button.x), static_cast<float>(event.button.y)});
                else if (event.type == SDL_FINGERDOWN || event.type == SDL_FINGERMOTION || event.type == SDL_FINGERUP) {
                    int w = 0, h = 0; SDL_GetRendererOutputSize(renderer, &w, &h);
                    const auto action = event.type == SDL_FINGERDOWN ? cdroid::PointerAction::Down :
                        event.type == SDL_FINGERUP ? cdroid::PointerAction::Up : cdroid::PointerAction::Move;
                    card.dispatch_pointer({action, event.tfinger.x * w, event.tfinger.y * h});
                }
            }
            int w = 0, h = 0; SDL_GetRendererOutputSize(renderer, &w, &h);
            cdroid::SdlCanvas canvas(renderer);
            const cdroid::Color background = dark ? cdroid::Color{0x14,0x12,0x18,0xFF} : cdroid::Color{0xFE,0xF7,0xFF,0xFF};
            canvas.clear(background);
            const int card_width = std::min(560, std::max(260, w - 48));
            const int left = (w - card_width) / 2;
            title.measure({cdroid::MeasureMode::Unspecified,0}, {cdroid::MeasureMode::Unspecified,0});
            subtitle.measure({cdroid::MeasureMode::Unspecified,0}, {cdroid::MeasureMode::Unspecified,0});
            title.layout(left, 34, left + card_width, 72);
            subtitle.layout(left, 76, left + card_width, 104);
            card.measure({cdroid::MeasureMode::Exactly, card_width}, {cdroid::MeasureMode::Unspecified,0});
            card.layout(left, 130, left + card_width, 130 + card.measured_height());
            count_button.layout(left + 24, card.bounds().bottom - 122, left + card_width - 24, card.bounds().bottom - 74);
            theme_button.layout(left + 24, card.bounds().bottom - 60, left + card_width - 24, card.bounds().bottom - 12);
            title.draw(canvas); subtitle.draw(canvas); card.draw(canvas);
            SDL_RenderPresent(renderer);
        }
    } catch (const std::exception& e) {
        std::cerr << "Cdroid demo: " << e.what() << '\n';
        result = 1;
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return result;
}
