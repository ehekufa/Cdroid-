#include <android/input.h>
#include <android/log.h>
#include <android_native_app_glue.h>
#include <android/native_window.h>

#include "cdroid/canvas.hpp"
#include "cdroid/font.hpp"
#include "cdroid/view.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <string>

namespace {
constexpr const char* kTag = "Cdroid";
struct State {
    cdroid::View count_button, theme_button, smaller_text_button, larger_text_button;
    cdroid::Font* font{nullptr};
    int presses{0};
    bool dark{false};
    float density{1.0f};
    float text_scale{1.0f};
    int width{0}, height{0};
    int px(float dp) const { return static_cast<int>(std::lround(dp * density)); }
};

int32_t on_input(android_app* app, AInputEvent* event) {
    auto* state = static_cast<State*>(app->userData);
    if (!state || AInputEvent_getType(event) != AINPUT_EVENT_TYPE_MOTION) return 0;
    const int action = AMotionEvent_getAction(event) & AMOTION_EVENT_ACTION_MASK;
    const float x = AMotionEvent_getX(event, 0), y = AMotionEvent_getY(event, 0);
    cdroid::PointerAction pointer_action;
    if (action == AMOTION_EVENT_ACTION_DOWN) pointer_action = cdroid::PointerAction::Down;
    else if (action == AMOTION_EVENT_ACTION_MOVE) pointer_action = cdroid::PointerAction::Move;
    else if (action == AMOTION_EVENT_ACTION_UP) pointer_action = cdroid::PointerAction::Up;
    else if (action == AMOTION_EVENT_ACTION_CANCEL) pointer_action = cdroid::PointerAction::Cancel;
    else return 0;
    const cdroid::PointerEvent pointer{pointer_action, x, y};
    const bool a = state->count_button.dispatch_pointer(pointer);
    const bool b = state->theme_button.dispatch_pointer(pointer);
    const bool c = state->smaller_text_button.dispatch_pointer(pointer);
    const bool d = state->larger_text_button.dispatch_pointer(pointer);
    return (a || b || c || d) ? 1 : 0;
}

void draw(android_app* app, State& state) {
    ANativeWindow* window = app->window;
    if (!window) return;
    state.width = ANativeWindow_getWidth(window);
    state.height = ANativeWindow_getHeight(window);
    ANativeWindow_setBuffersGeometry(window, state.width, state.height, WINDOW_FORMAT_RGBA_8888);

    const cdroid::Color bg = state.dark ? cdroid::Color{20,18,24,255} : cdroid::Color{254,247,255,255};
    const cdroid::Color surface = state.dark ? cdroid::Color{33,31,38,255} : cdroid::Color{243,237,247,255};
    const cdroid::Color ink = state.dark ? cdroid::Color{230,224,233,255} : cdroid::Color{29,27,32,255};
    const cdroid::Color primary = state.dark ? cdroid::Color{208,188,255,255} : cdroid::Color{103,80,164,255};
    const int margin = state.px(24);
    const int card_w = std::max(state.px(240), std::min(state.px(560), state.width - state.px(40)));
    const int left = (state.width - card_w) / 2;
    const int top = std::max(state.px(24), state.height / 4 - state.px(90));
    const int button_h = state.px(56);
    state.count_button.layout(left + margin, top + state.px(208), left + card_w - margin, top + state.px(208) + button_h);
    state.theme_button.layout(left + margin, top + state.px(280), left + card_w - margin, top + state.px(280) + button_h);
    const int gap = state.px(12);
    const int half = (card_w - 2 * margin - gap) / 2;
    state.smaller_text_button.layout(left + margin, top + state.px(352), left + margin + half, top + state.px(352) + button_h);
    state.larger_text_button.layout(left + margin + half + gap, top + state.px(352), left + card_w - margin, top + state.px(352) + button_h);

    cdroid::SoftwareCanvas canvas(state.width, state.height);
    canvas.clear(bg);
    canvas.fill_round_rect({left, top, left + card_w, top + state.px(432)}, state.px(28), surface);
    canvas.draw_text(*state.font, "Cdroid native demo", left + margin, top + state.px(40), state.px(28) * state.text_scale, primary);
    canvas.draw_text(*state.font, "C++ UI without JVM or JNI", left + margin, top + state.px(78), state.px(16) * state.text_scale, ink);
    canvas.draw_text(*state.font, "Button presses: " + std::to_string(state.presses), left + margin, top + state.px(142), state.px(20) * state.text_scale, ink);
    canvas.draw_text(*state.font, "Text size: " + std::to_string(static_cast<int>(state.text_scale * 100)) + "%",
        left + margin, top + state.px(184), state.px(14) * state.text_scale, ink);

    const auto button_color = state.count_button.interaction_state() == cdroid::InteractionState::Pressed ?
        (state.dark ? cdroid::Color{168,145,208,255} : cdroid::Color{79,55,132,255}) : primary;
    const auto& count = state.count_button.bounds();
    canvas.fill_round_rect({count.left,count.top,count.right,count.bottom}, button_h / 2.0f, button_color);
    canvas.draw_text(*state.font, "Tap to increment", count.left + state.px(24), count.top + button_h / 2 + state.px(5),
        state.px(16) * state.text_scale, state.dark ? cdroid::Color{56,46,78,255} : cdroid::Color{255,255,255,255});
    const auto& theme = state.theme_button.bounds();
    canvas.fill_round_rect({theme.left,theme.top,theme.right,theme.bottom}, button_h / 2.0f, surface);
    canvas.draw_text(*state.font, state.dark ? "Switch to light theme" : "Switch to dark theme",
        theme.left + state.px(24), theme.top + button_h / 2 + state.px(5), state.px(16) * state.text_scale, ink);
    const auto& smaller = state.smaller_text_button.bounds();
    const auto& larger = state.larger_text_button.bounds();
    canvas.fill_round_rect({smaller.left,smaller.top,smaller.right,smaller.bottom}, button_h / 2.0f, surface);
    canvas.fill_round_rect({larger.left,larger.top,larger.right,larger.bottom}, button_h / 2.0f, surface);
    canvas.draw_text(*state.font, "A−", smaller.left + state.px(24), smaller.top + button_h / 2 + state.px(5), state.px(18) * state.text_scale, ink);
    canvas.draw_text(*state.font, "A+", larger.left + state.px(24), larger.top + button_h / 2 + state.px(5), state.px(18) * state.text_scale, ink);
    ANativeWindow_Buffer buffer{};
    if (ANativeWindow_lock(window, &buffer, nullptr) != 0) return;
    auto* destination = static_cast<std::uint8_t*>(buffer.bits);
    const auto& pixels = canvas.pixels();
    const int copy_w = std::min(state.width, buffer.width);
    const int copy_h = std::min(state.height, buffer.height);
    for (int y = 0; y < copy_h; ++y) {
        std::memcpy(destination + static_cast<std::size_t>(y) * buffer.stride * 4,
                    pixels.data() + static_cast<std::size_t>(y) * state.width * 4,
                    static_cast<std::size_t>(copy_w) * 4);
    }
    ANativeWindow_unlockAndPost(window);
}

void on_command(android_app* app, int32_t command) {
    if (command == APP_CMD_INIT_WINDOW && app->window) {
        auto* state = static_cast<State*>(app->userData);
        if (state) draw(app, *state);
    }
}
}

extern "C" void android_main(android_app* app) {
    try {
        cdroid::Font font("/system/fonts/Roboto-Regular.ttf");
        State state;
        state.font = &font;
        const int density = AConfiguration_getDensity(app->config);
        if (density > 0 && density != ACONFIGURATION_DENSITY_NONE) state.density = density / 160.0f;
        state.count_button.set_on_click([&] { ++state.presses; });
        state.theme_button.set_on_click([&] { state.dark = !state.dark; });
        state.smaller_text_button.set_on_click([&] { state.text_scale = std::max(0.8f, state.text_scale - 0.1f); });
        state.larger_text_button.set_on_click([&] { state.text_scale = std::min(2.0f, state.text_scale + 0.1f); });
        app->userData = &state;
        app->onAppCmd = on_command;
        app->onInputEvent = on_input;
        while (!app->destroyRequested) {
            android_poll_source* source = nullptr;
            const int timeout = app->window ? 16 : -1;
            while (ALooper_pollOnce(timeout, nullptr, nullptr, reinterpret_cast<void**>(&source)) >= 0) {
                if (source) source->process(app, source);
                if (app->destroyRequested) break;
                if (timeout == 16) break;
            }
            if (app->window && !app->destroyRequested) draw(app, state);
        }
    } catch (const std::exception& error) {
        __android_log_print(ANDROID_LOG_ERROR, kTag, "%s", error.what());
    }
}
