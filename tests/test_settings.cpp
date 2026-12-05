#include "spacesim/core/settings.hpp"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

int main() {
    using spacesim::core::AppSettings;
    using spacesim::core::SettingsStore;

    const auto unique_suffix = std::to_string(
        std::chrono::steady_clock::now().time_since_epoch().count());
    const auto path = std::filesystem::temp_directory_path() /
        ("spacesim-settings-test-" + unique_suffix + ".ini");
    std::error_code filesystem_error;
    std::filesystem::remove(path, filesystem_error);

    AppSettings settings;
    std::string error;
    if (!SettingsStore::load(path, settings, error)) {
        std::cerr << "Missing settings file should use defaults: " << error << '\n';
        return EXIT_FAILURE;
    }
    if (settings.window_width != 1280 || settings.window_height != 720) {
        std::cerr << "Default settings are incorrect.\n";
        return EXIT_FAILURE;
    }

    settings.window_width = 1600;
    settings.window_height = 900;
    settings.window_resizable = false;
    settings.show_diagnostics = true;
    if (!SettingsStore::save(path, settings, error)) {
        std::cerr << "Could not save settings: " << error << '\n';
        return EXIT_FAILURE;
    }

    AppSettings loaded;
    if (!SettingsStore::load(path, loaded, error)) {
        std::cerr << "Could not load settings: " << error << '\n';
        std::filesystem::remove(path, filesystem_error);
        return EXIT_FAILURE;
    }
    if (loaded.window_width != 1600 || loaded.window_height != 900 ||
        loaded.window_resizable || !loaded.show_diagnostics) {
        std::cerr << "Saved settings did not round-trip.\n";
        std::filesystem::remove(path, filesystem_error);
        return EXIT_FAILURE;
    }

    {
        std::ofstream invalid(path, std::ios::trunc);
        invalid << "window_width=not-a-number\n";
    }
    if (SettingsStore::load(path, loaded, error)) {
        std::cerr << "Invalid settings should be rejected.\n";
        std::filesystem::remove(path, filesystem_error);
        return EXIT_FAILURE;
    }

    std::filesystem::remove(path, filesystem_error);
    std::cout << "Settings tests passed.\n";
    return EXIT_SUCCESS;
}
