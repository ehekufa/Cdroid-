#pragma once

#include <cstdint>
#include <functional>

namespace cdroid {

class Canvas;

enum class Visibility : std::uint8_t { Visible, Invisible, Gone };
enum class PointerAction : std::uint8_t { Down, Move, Up, Cancel, Scroll };
enum class InteractionState : std::uint8_t { Normal, Hovered, Pressed };
struct PointerEvent { PointerAction action; float x; float y; float delta_x{0}; float delta_y{0}; };
enum class MeasureMode : std::uint8_t { Unspecified, Exactly, AtMost };

struct MeasureSpec {
    MeasureMode mode{MeasureMode::Unspecified};
    std::int32_t size{0};
};

struct Rect {
    std::int32_t left{0};
    std::int32_t top{0};
    std::int32_t right{0};
    std::int32_t bottom{0};

    constexpr std::int32_t width() const noexcept { return right - left; }
    constexpr std::int32_t height() const noexcept { return bottom - top; }
};

// Platform-neutral base for a Cdroid UI element.
class View {
public:
    using InvalidateCallback = std::function<void(View&)>;

    virtual ~View() = default;

    Visibility visibility() const noexcept { return visibility_; }
    void set_visibility(Visibility value);

    std::int32_t measured_width() const noexcept { return measured_width_; }
    std::int32_t measured_height() const noexcept { return measured_height_; }
    const Rect& bounds() const noexcept { return bounds_; }

    void measure(MeasureSpec width, MeasureSpec height);
    void layout(std::int32_t left, std::int32_t top,
                std::int32_t right, std::int32_t bottom);

    void set_invalidate_callback(InvalidateCallback callback);
    void invalidate();
    InteractionState interaction_state() const noexcept { return interaction_state_; }
    void set_on_click(std::function<void()> callback);
    virtual bool dispatch_pointer(const PointerEvent& event);
    void draw(Canvas& canvas);

protected:
    virtual void on_measure(MeasureSpec width, MeasureSpec height);
    virtual void on_layout(const Rect& bounds);
    virtual void on_draw(Canvas& canvas);
    virtual bool on_pointer_event(const PointerEvent& event);
    static std::int32_t resolve_size(std::int32_t desired, MeasureSpec spec) noexcept;

private:
    Visibility visibility_{Visibility::Visible};
    std::int32_t measured_width_{0};
    std::int32_t measured_height_{0};
    Rect bounds_{};
    InvalidateCallback invalidate_callback_{};
    std::function<void()> click_callback_{};
    InteractionState interaction_state_{InteractionState::Normal};
    bool pointer_captured_{false};
};

} // namespace cdroid
