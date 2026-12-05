#include "spacesim/platform/input.hpp"

namespace spacesim::platform {
namespace {

template <typename Enum>
constexpr std::size_t to_index(const Enum value) noexcept {
    return static_cast<std::size_t>(value);
}

} // namespace

void InputState::begin_frame() noexcept {
    pressed_keys_.fill(false);
    released_keys_.fill(false);
    pressed_mouse_buttons_.fill(false);
    released_mouse_buttons_.fill(false);
    mouse_delta_x_ = 0.0F;
    mouse_delta_y_ = 0.0F;
}

void InputState::set_key(const Key key, const bool down) noexcept {
    const auto index = to_index(key);
    if (index >= key_count) {
        return;
    }
    if (keys_[index] == down) {
        return;
    }
    keys_[index] = down;
    (down ? pressed_keys_ : released_keys_)[index] = true;
}

void InputState::set_mouse_button(
    const MouseButton button,
    const bool down) noexcept {
    const auto index = to_index(button);
    if (index >= mouse_button_count) {
        return;
    }
    if (mouse_buttons_[index] == down) {
        return;
    }
    mouse_buttons_[index] = down;
    (down ? pressed_mouse_buttons_ : released_mouse_buttons_)[index] = true;
}

void InputState::set_mouse_position(const float x, const float y) noexcept {
    mouse_x_ = x;
    mouse_y_ = y;
}

void InputState::add_mouse_motion(const float x, const float y) noexcept {
    mouse_delta_x_ += x;
    mouse_delta_y_ += y;
}

void InputState::release_all() noexcept {
    for (std::size_t index = 0; index < key_count; ++index) {
        set_key(static_cast<Key>(index), false);
    }
    for (std::size_t index = 0; index < mouse_button_count; ++index) {
        set_mouse_button(static_cast<MouseButton>(index), false);
    }
}

bool InputState::is_down(const Key key) const noexcept {
    const auto index = to_index(key);
    return index < key_count && keys_[index];
}

bool InputState::was_pressed(const Key key) const noexcept {
    const auto index = to_index(key);
    return index < key_count && pressed_keys_[index];
}

bool InputState::was_released(const Key key) const noexcept {
    const auto index = to_index(key);
    return index < key_count && released_keys_[index];
}

bool InputState::is_down(const MouseButton button) const noexcept {
    const auto index = to_index(button);
    return index < mouse_button_count && mouse_buttons_[index];
}

bool InputState::was_pressed(const MouseButton button) const noexcept {
    const auto index = to_index(button);
    return index < mouse_button_count && pressed_mouse_buttons_[index];
}

bool InputState::was_released(const MouseButton button) const noexcept {
    const auto index = to_index(button);
    return index < mouse_button_count && released_mouse_buttons_[index];
}

float InputState::mouse_x() const noexcept {
    return mouse_x_;
}

float InputState::mouse_y() const noexcept {
    return mouse_y_;
}

float InputState::mouse_delta_x() const noexcept {
    return mouse_delta_x_;
}

float InputState::mouse_delta_y() const noexcept {
    return mouse_delta_y_;
}

} // namespace spacesim::platform
