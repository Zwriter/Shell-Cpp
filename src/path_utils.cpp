#include <filesystem>
#include <optional>
#include <vector>
#include <string>

std::vector<std::string> split_path(const std::string& path_env) {
    std::vector<std::string> dirs;
    std::stringstream ss(path_env);
    std::string dir;
    while (std::getline(ss, dir, ':')) {
        dirs.push_back(dir);
    }
    return dirs;
}

namespace fs = std::filesystem;

std::optional<fs::path> find_executable_path(const std::string& command,
                                             const std::vector<std::string>& dirs) {
    for (const auto& dir : dirs) {
        fs::path candidate = fs::path(dir) / command;

        std::error_code ec;
        if (!fs::exists(candidate, ec) || ec) continue;
        if (!fs::is_regular_file(candidate, ec) || ec) continue;

        fs::perms p = fs::status(candidate, ec).permissions();
        if (ec) continue;

        bool executable = (p & fs::perms::owner_exec) != fs::perms::none
                        || (p & fs::perms::group_exec) != fs::perms::none
                        || (p & fs::perms::others_exec) != fs::perms::none;

        if (executable) {
            return candidate;
        }
    }
    return std::nullopt;
}