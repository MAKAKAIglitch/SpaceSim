#include "spacesim/platform/window.hpp"

#include <SDL3/SDL.h>

namespace spacesim::platform {
namespace {

Key translate_key(const SDL_Scancode code, bool& recognized) noexcept {
    recognized = true;
    switch (code) {
    case SDL_SCANCODE_ESCAPE:
        return Key::Escape;
    case SDL_SCANCODE_F1:
        return Key::F1;
    case SDL_SCANCODE_W:
        return Key::W;
    case SDL_SCANCODE_A:
        return Key::A;
    case SDL_SCANCODE_S:
        return Key::S;
    case SDL_SCANCODE_D:
        return Key::D;
    case SDL_SCANCODE_SPACE:
        return Key::Space;
    case SDL_SCANCODE_LSHIFT:
        return Key::LeftShift;
    case SDL_SCANCODE_LCTRL:
        return Key::LeftControl;
    default:
        recognized = false;
        return Key::Escape;
    }
}

MouseButton translate_mouse_button(const Uint8 button, bool& recognized) noexcept {
    recognized = true;
    switch (button) {
    case SDL_BUTTON_LEFT:
        return MouseButton::Left;
    case SDL_BUTTON_MIDDLE:
        return MouseButton::Middle;
    case SDL_BUTTON_RIGHT:
        return MouseButton::Right;
    case SDL_BUTTON_X1:
        return MouseButton::Extra1;
    case SDL_BUTTON_X2:
        return MouseButton::Extra2;
    default:
        recognized = false;
        return MouseButton::Left;
    }
}

} // namespace

Window::~Window() {
    if (handle_ != nullptr) {
        SDL_DestroyWindow(static_cast<SDL_Window*>(handle_));
    }
}

bool Window::create(const WindowConfig& config, std::string& error) {
    error.clear();
    if (handle_ != nullptr) {
        error = "Window has already been created.";
        return false;
    }
    if (config.width < 640 || config.height < 360) {
        error = "Window dimensions are below the supported minimum.";
        return false;
    }

    SDL_WindowFlags flags = SDL_WINDOW_HIGH_PIXEL_DENSITY;
    if (config.resizable) {
        flags |= SDL_WINDOW_RESIZABLE;
    }

    auto* window = SDL_CreateWindow(
        config.title.c_str(),
        config.width,
        config.height,
        flags);

    if (window == nullptr) {
        error = SDL_GetError();
        return false;
    }

    handle_ = window;
    SDL_SetWindowMinimumSize(window, 640, 360);
    SDL_GetWindowSize(window, &width_, &height_);
    SDL_GetWindowSizeInPixels(window, &pixel_width_, &pixel_height_);
    return true;
}

void Window::poll_events(InputState& input, bool& should_close) {
    SDL_Event event{};
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
        case SDL_EVENT_QUIT:
            should_close = true;
            break;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            if (handle_ == nullptr ||
                event.window.windowID == SDL_GetWindowID(
                    static_cast<SDL_Window*>(handle_))) {
                should_close = true;
            }
            break;
        case SDL_EVENT_KEY_DOWN:
        case SDL_EVENT_KEY_UP: {
            bool recognized = false;
            const auto key = translate_key(event.key.scancode, recognized);
            if (recognized && event.key.repeat == false) {
                input.set_key(key, event.type == SDL_EVENT_KEY_DOWN);
            }
            break;
        }
        case SDL_EVENT_MOUSE_MOTION:
            input.set_mouse_position(event.motion.x, event.motion.y);
            input.add_mouse_motion(event.motion.xrel, event.motion.yrel);
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP: {
            bool recognized = false;
            const auto button = translate_mouse_button(
                event.button.button, recognized);
            if (recognized) {
                input.set_mouse_button(
                    button,
                    event.type == SDL_EVENT_MOUSE_BUTTON_DOWN);
            }
            break;
        }
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            input.release_all();
            break;
        case SDL_EVENT_WINDOW_RESIZED:
            if (handle_ != nullptr &&
                event.window.windowID == SDL_GetWindowID(
                    static_cast<SDL_Window*>(handle_))) {
                SDL_GetWindowSize(static_cast<SDL_Window*>(handle_), &width_, &height_);
            }
            break;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            if (handle_ != nullptr &&
                event.window.windowID == SDL_GetWindowID(
                    static_cast<SDL_Window*>(handle_))) {
                SDL_GetWindowSizeInPixels(
                    static_cast<SDL_Window*>(handle_),
                    &pixel_width_,
                    &pixel_height_);
            }
            break;
        default:
            break;
        }
    }
}

void Window::set_title(const std::string_view title) {
    if (handle_ == nullptr) {
        return;
    }
    const std::string owned_title{title};
    SDL_SetWindowTitle(static_cast<SDL_Window*>(handle_), owned_title.c_str());
}

int Window::width() const noexcept {
    return width_;
}

int Window::height() const noexcept {
    return height_;
}

int Window::pixel_width() const noexcept {
    return pixel_width_;
}

int Window::pixel_height() const noexcept {
    return pixel_height_;
}

bool Window::is_open() const noexcept {
    return handle_ != nullptr;
}

} // namespace spacesim::platform
