#pragma once

#include "spacesim/platform/input.hpp"

#include <string>
#include <string_view>

namespace spacesim::platform {

struct WindowConfig final {
    std::string title{"SpaceSim"};
    int width{1280};
    int height{720};
    bool resizable{true};
};

class Window final {
public:
    Window() = default;
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
    Window(Window&&) = delete;
    Window& operator=(Window&&) = delete;

    [[nodiscard]] bool create(const WindowConfig& config, std::string& error);
    void poll_events(InputState& input, bool& should_close);
    void set_title(std::string_view title);
    [[nodiscard]] int width() const noexcept;
    [[nodiscard]] int height() const noexcept;
    [[nodiscard]] int pixel_width() const noexcept;
    [[nodiscard]] int pixel_height() const noexcept;
    [[nodiscard]] bool is_open() const noexcept;

private:
    void* handle_{nullptr};
    int width_{0};
    int height_{0};
    int pixel_width_{0};
    int pixel_height_{0};
};

} // namespace spacesim::platform
