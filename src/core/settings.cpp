#include "spacesim/core/settings.hpp"

#include <charconv>
#include <fstream>
#include <string>
#include <string_view>
#include <system_error>

namespace spacesim::core {
namespace {

std::string_view trim(const std::string_view value) noexcept {
    constexpr std::string_view whitespace{" \t\r\n"};
    const auto first = value.find_first_not_of(whitespace);
    if (first == std::string_view::npos) {
        return {};
    }
    const auto last = value.find_last_not_of(whitespace);
    return value.substr(first, last - first + 1);
}

bool parse_integer(const std::string_view value, int& result) noexcept {
    const auto* begin = value.data();
    const auto* end = begin + value.size();
    const auto parsed = std::from_chars(begin, end, result);
    return parsed.ec == std::errc{} && parsed.ptr == end;
}

bool parse_boolean(const std::string_view value, bool& result) noexcept {
    if (value == "true" || value == "1") {
        result = true;
        return true;
    }
    if (value == "false" || value == "0") {
        result = false;
        return true;
    }
    return false;
}

} // namespace

bool SettingsStore::load(
    const std::filesystem::path& path,
    AppSettings& settings,
    std::string& error) {
    error.clear();

    std::ifstream input(path);
    if (!input) {
        std::error_code filesystem_error;
        const bool exists = std::filesystem::exists(path, filesystem_error);
        if (!exists && !filesystem_error) {
            return true;
        }
        error = "Could not open settings file: " + path.string();
        return false;
    }

    AppSettings loaded = settings;
    std::string line;
    std::size_t line_number = 0;

    while (std::getline(input, line)) {
        ++line_number;
        const auto content = trim(line);
        if (content.empty() || content.front() == '#' || content.front() == ';') {
            continue;
        }

        const auto separator = content.find('=');
        if (separator == std::string_view::npos) {
            error = "Invalid settings entry at line " + std::to_string(line_number);
            return false;
        }

        const auto key = trim(content.substr(0, separator));
        const auto value = trim(content.substr(separator + 1));

        if (key == "window_width") {
            if (!parse_integer(value, loaded.window_width)) {
                error = "Invalid window_width at line " + std::to_string(line_number);
                return false;
            }
        } else if (key == "window_height") {
            if (!parse_integer(value, loaded.window_height)) {
                error = "Invalid window_height at line " + std::to_string(line_number);
                return false;
            }
        } else if (key == "window_resizable") {
            if (!parse_boolean(value, loaded.window_resizable)) {
                error = "Invalid window_resizable at line " + std::to_string(line_number);
                return false;
            }
        } else if (key == "show_diagnostics") {
            if (!parse_boolean(value, loaded.show_diagnostics)) {
                error = "Invalid show_diagnostics at line " + std::to_string(line_number);
                return false;
            }
        }
        // Unknown keys are ignored so newer settings files remain forward-compatible.
    }

    if (!input.eof()) {
        error = "Error while reading settings file: " + path.string();
        return false;
    }

    if (loaded.window_width < 640 || loaded.window_width > 7680 ||
        loaded.window_height < 360 || loaded.window_height > 4320) {
        error = "Window dimensions are outside the supported range.";
        return false;
    }

    settings = loaded;
    return true;
}

bool SettingsStore::save(
    const std::filesystem::path& path,
    const AppSettings& settings,
    std::string& error) {
    error.clear();

    if (settings.window_width < 640 || settings.window_width > 7680 ||
        settings.window_height < 360 || settings.window_height > 4320) {
        error = "Refusing to save invalid window dimensions.";
        return false;
    }

    std::ofstream output(path, std::ios::trunc);
    if (!output) {
        error = "Could not write settings file: " + path.string();
        return false;
    }

    output << "# SpaceSim application settings\n"
           << "window_width=" << settings.window_width << '\n'
           << "window_height=" << settings.window_height << '\n'
           << "window_resizable=" << (settings.window_resizable ? "true" : "false") << '\n'
           << "show_diagnostics=" << (settings.show_diagnostics ? "true" : "false") << '\n';

    if (!output) {
        error = "Failed while writing settings file: " + path.string();
        return false;
    }
    return true;
}

} // namespace spacesim::core
