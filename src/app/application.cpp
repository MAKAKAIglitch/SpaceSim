#include "application.hpp"

#include "spacesim/core/logger.hpp"
#include "spacesim/core/settings.hpp"
#include "spacesim/core/version.hpp"
#include "spacesim/platform/input.hpp"
#include "spacesim/platform/window.hpp"

#include <SDL3/SDL.h>

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>

namespace spacesim::app {
namespace {

class SdlShutdown final {
public:
    ~SdlShutdown() {
        SDL_Quit();
    }

    SdlShutdown() = default;
    SdlShutdown(const SdlShutdown&) = delete;
    SdlShutdown& operator=(const SdlShutdown&) = delete;
};

std::string make_diagnostics_title(
    const double frames_per_second,
    const double frame_time_ms,
    const spacesim::platform::Window& window) {
    std::ostringstream title;
    title << "SpaceSim " << spacesim::core::version_string()
          << " | " << std::fixed << std::setprecision(1)
          << frames_per_second << " FPS"
          << " | " << std::setprecision(2) << frame_time_ms << " ms"
          << " | " << window.width() << 'x' << window.height()
          << " (" << window.pixel_width() << 'x' << window.pixel_height() << " px)";
    return title.str();
}

} // namespace

int Application::run() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) {
        spacesim::core::Logger::error(
            std::string{"SDL initialization failed: "} + SDL_GetError());
        return 1;
    }
    [[maybe_unused]] const SdlShutdown sdl_shutdown;

    spacesim::core::Logger::info(
        std::string{"Starting SpaceSim "} +
        std::string{spacesim::core::version_string()});

    spacesim::core::AppSettings settings;
    std::string error;
    if (!spacesim::core::SettingsStore::load("spacesim.ini", settings, error)) {
        spacesim::core::Logger::warning(
            error + " Using default settings for this session.");
        settings = {};
    }

    spacesim::platform::Window window;
    spacesim::platform::WindowConfig window_config;
    window_config.title = "SpaceSim";
    window_config.width = settings.window_width;
    window_config.height = settings.window_height;
    window_config.resizable = settings.window_resizable;

    if (!window.create(window_config, error)) {
        spacesim::core::Logger::error("Window creation failed: " + error);
        return 1;
    }

    spacesim::platform::InputState input;
    bool running = true;
    bool show_diagnostics = settings.show_diagnostics;
    double accumulated_frame_seconds = 0.0;
    auto diagnostics_started = std::chrono::steady_clock::now();
    auto previous_frame = diagnostics_started;
    std::uint64_t diagnostics_frames = 0;
    double last_frame_time_ms = 0.0;
    double last_frames_per_second = 0.0;

    spacesim::core::Logger::info("Window created. Press F1 for diagnostics; Escape to exit.");

    while (running) {
        const auto frame_started = std::chrono::steady_clock::now();
        const auto frame_duration =
            std::chrono::duration<double>(frame_started - previous_frame).count();
        previous_frame = frame_started;

        // A debugger pause or a suspended window must not create an enormous
        // frame delta when simulation updates are introduced.
        const double clamped_frame_duration =
            frame_duration < 0.0 ? 0.0 :
            (frame_duration > 0.25 ? 0.25 : frame_duration);
        last_frame_time_ms = clamped_frame_duration * 1000.0;

        input.begin_frame();
        window.poll_events(input, running);

        if (input.was_pressed(spacesim::platform::Key::Escape)) {
            running = false;
        }
        if (input.was_pressed(spacesim::platform::Key::F1)) {
            show_diagnostics = !show_diagnostics;
            spacesim::core::Logger::info(
                show_diagnostics ? "Diagnostics enabled." : "Diagnostics disabled.");
            if (!show_diagnostics) {
                window.set_title("SpaceSim");
            }
        }

        ++diagnostics_frames;
        const auto now = std::chrono::steady_clock::now();
        const auto report_interval =
            std::chrono::duration<double>(now - diagnostics_started).count();

        if (report_interval >= 0.5) {
            last_frames_per_second =
                static_cast<double>(diagnostics_frames) / report_interval;
            const double average_frame_time = diagnostics_frames > 0
                ? (accumulated_frame_seconds * 1000.0) /
                    static_cast<double>(diagnostics_frames)
                : 0.0;
            diagnostics_frames = 0;
            accumulated_frame_seconds = 0.0;
            diagnostics_started = now;

            if (show_diagnostics) {
                window.set_title(make_diagnostics_title(
                    last_frames_per_second,
                    average_frame_time,
                    window));
            }
        }

        // Until a renderer is added, keep the event loop responsive without
        // busy-spinning and consuming an entire CPU core.
        SDL_Delay(16);
    }

    settings.window_width = window.width();
    settings.window_height = window.height();
    settings.show_diagnostics = show_diagnostics;
    if (!spacesim::core::SettingsStore::save("spacesim.ini", settings, error)) {
        spacesim::core::Logger::warning(error);
    }

    spacesim::core::Logger::info("SpaceSim shut down cleanly.");
    return 0;
}

} // namespace spacesim::app
