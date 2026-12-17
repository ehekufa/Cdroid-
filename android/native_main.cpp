#include <android/input.h>
#include <android/log.h>
#include <android_native_app_glue.h>
#include <android/native_window.h>
#include <android/native_window_jni.h>

#include "cdroid/canvas.hpp"
#include "cdroid/font.hpp"
#include "cdroid/view.hpp"

#include <algorithm>
#include <cstring>
#include <string>

namespace {
constexpr const char* kTag = "Cdroid";
struct State {
    cdroid::View count_button;
    cdroid::View theme_button;
    cdroid::Font* font{nullptr};
    int presses{0};
    bool dark{false};
    int width{0}, height{0};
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
    const bool count_handled = state->count_button.dispatch_pointer(pointer);
    const bool theme_handled = state->theme_button.dispatch_pointer(pointer);
    return count_handled || theme_handled ? 1 : 0;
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
    const int card_w = std::min(560, state.width - 40);
    const int left = (state.width - card_w) / 2;
    const int top = std::max(32, state.height / 4 - 90);
    state.count_button.layout(left + 24, top + 220, left + card_w - 24, top + 276);
    state.theme_button.layout(left + 24, top + 292, left + card_w - 24, top + 348);

    cdroid::SoftwareCanvas canvas(state.width, state.height);
    canvas.clear(bg);
    canvas.fill_round_rect({left, top, left + card_w, top + 380}, 28, surface);
    canvas.draw_text(*state.font, "Cdroid native demo", left + 28, top + 38, 28, primary);
    canvas.draw_text(*state.font, "C++ UI without JVM or JNI", left + 28, top + 76, 16, ink);
    canvas.draw_text(*state.font, "Button presses: " + std::to_string(state.presses), left + 28, top + 142, 20, ink);
    canvas.fill_round_rect({state.count_button.bounds().left, state.count_button.bounds().top,
        state.count_button.bounds().right, state.count_button.bounds().bottom}, 24,
        state.count_button.interaction_state() == cdroid::InteractionState::Pressed ?
            cdroid::Color{79,55,132,255} : primary);
    canvas.draw_text(*state.font, "Tap to increment", left + 80, top + 254, 16,
        state.dark ? cdroid::Color{56,46,78,255} : cdroid::Color{255,255,255,255});
    canvas.fill_round_rect({state.theme_button.bounds().left, state.theme_button.bounds().top,
        state.theme_button.bounds().right, state.theme_button.bounds().bottom}, 24, surface);
    canvas.draw_text(*state.font, state.dark ? "Switch to light theme" : "Switch to dark theme",
        left + 72, top + 326, 16, ink);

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
        state.count_button.set_on_click([&] { ++state.presses; });
        state.theme_button.set_on_click([&] { state.dark = !state.dark; });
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
