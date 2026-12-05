#pragma once

#include <filesystem>
#include <string>

namespace spacesim::core {

struct AppSettings final {
    int window_width{1280};
    int window_height{720};
    bool window_resizable{true};
    bool show_diagnostics{false};
};

class SettingsStore final {
public:
    [[nodiscard]] static bool load(
        const std::filesystem::path& path,
        AppSettings& settings,
        std::string& error);

    [[nodiscard]] static bool save(
        const std::filesystem::path& path,
        const AppSettings& settings,
        std::string& error);
};

} // namespace spacesim::core
