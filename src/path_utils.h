#pragma once
#include <vector>
#include <optional>
#include <string>
#include <filesystem>

std::vector<std::string> split_path(const std::string& path_env);
std::optional<std::filesystem::path> find_executable_path(
    const std::string& command,
    const std::vector<std::string>& dirs);