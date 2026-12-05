#include "spacesim/platform/input.hpp"

#include <cstdlib>
#include <iostream>

int main() {
    using spacesim::platform::InputState;
    using spacesim::platform::Key;
    using spacesim::platform::MouseButton;

    InputState input;
    input.begin_frame();
    input.set_key(Key::W, true);
    input.set_mouse_button(MouseButton::Left, true);
    input.set_mouse_position(120.0F, 80.0F);
    input.add_mouse_motion(4.0F, -2.0F);

    if (!input.is_down(Key::W) || !input.was_pressed(Key::W)) {
        std::cerr << "Keyboard press transition was not recorded.\n";
        return EXIT_FAILURE;
    }
    if (!input.is_down(MouseButton::Left) ||
        !input.was_pressed(MouseButton::Left)) {
        std::cerr << "Mouse button press transition was not recorded.\n";
        return EXIT_FAILURE;
    }
    if (input.mouse_x() != 120.0F || input.mouse_y() != 80.0F ||
        input.mouse_delta_x() != 4.0F || input.mouse_delta_y() != -2.0F) {
        std::cerr << "Mouse position or motion was not recorded.\n";
        return EXIT_FAILURE;
    }

    input.begin_frame();
    if (input.was_pressed(Key::W) || input.was_pressed(MouseButton::Left)) {
        std::cerr << "Per-frame press transitions were not cleared.\n";
        return EXIT_FAILURE;
    }

    input.set_key(Key::W, false);
    input.set_mouse_button(MouseButton::Left, false);
    if (!input.was_released(Key::W) ||
        !input.was_released(MouseButton::Left)) {
        std::cerr << "Release transition was not recorded.\n";
        return EXIT_FAILURE;
    }

    input.set_key(Key::A, true);
    input.set_mouse_button(MouseButton::Right, true);
    input.release_all();
    if (input.is_down(Key::A) || input.is_down(MouseButton::Right)) {
        std::cerr << "Focus-loss release did not clear held input.\n";
        return EXIT_FAILURE;
    }

    std::cout << "Input state tests passed.\n";
    return EXIT_SUCCESS;
}
