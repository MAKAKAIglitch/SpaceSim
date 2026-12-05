#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace spacesim::platform {

enum class Key : std::uint8_t {
    Escape,
    F1,
    W,
    A,
    S,
    D,
    Space,
    LeftShift,
    LeftControl,
    Count
};

enum class MouseButton : std::uint8_t {
    Left,
    Middle,
    Right,
    Extra1,
    Extra2,
    Count
};

class InputState final {
public:
    void begin_frame() noexcept;
    void set_key(Key key, bool down) noexcept;
    void set_mouse_button(MouseButton button, bool down) noexcept;
    void set_mouse_position(float x, float y) noexcept;
    void add_mouse_motion(float x, float y) noexcept;
    void release_all() noexcept;

    [[nodiscard]] bool is_down(Key key) const noexcept;
    [[nodiscard]] bool was_pressed(Key key) const noexcept;
    [[nodiscard]] bool was_released(Key key) const noexcept;

    [[nodiscard]] bool is_down(MouseButton button) const noexcept;
    [[nodiscard]] bool was_pressed(MouseButton button) const noexcept;
    [[nodiscard]] bool was_released(MouseButton button) const noexcept;

    [[nodiscard]] float mouse_x() const noexcept;
    [[nodiscard]] float mouse_y() const noexcept;
    [[nodiscard]] float mouse_delta_x() const noexcept;
    [[nodiscard]] float mouse_delta_y() const noexcept;

private:
    static constexpr std::size_t key_count =
        static_cast<std::size_t>(Key::Count);
    static constexpr std::size_t mouse_button_count =
        static_cast<std::size_t>(MouseButton::Count);

    std::array<bool, key_count> keys_{};
    std::array<bool, key_count> pressed_keys_{};
    std::array<bool, key_count> released_keys_{};
    std::array<bool, mouse_button_count> mouse_buttons_{};
    std::array<bool, mouse_button_count> pressed_mouse_buttons_{};
    std::array<bool, mouse_button_count> released_mouse_buttons_{};
    float mouse_x_{0.0F};
    float mouse_y_{0.0F};
    float mouse_delta_x_{0.0F};
    float mouse_delta_y_{0.0F};
};

} // namespace spacesim::platform
