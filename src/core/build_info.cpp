#include "build_info.h"

#include "game_offsets.h"

#include <windows.h>

#include <filesystem>
#include <fstream>
#include <iterator>

namespace hackmatch {
namespace {
BuildCompatibility compatibility;
}

std::optional<std::string> parse_steam_build_id(std::string_view manifest)
{
    constexpr std::string_view key = "\"buildid\"";
    constexpr std::string_view whitespace = " \t\r\n";
    const size_t key_position = manifest.find(key);
    if (key_position == std::string_view::npos)
        return std::nullopt;

    // Never use a later key or a second build ID to authorize a raw layout.
    manifest.remove_prefix(key_position + key.size());
    const size_t quote = manifest.find_first_not_of(whitespace);
    if (quote == std::string_view::npos || manifest[quote] != '"' || manifest.find(key) != std::string_view::npos)
        return std::nullopt;

    manifest.remove_prefix(quote + 1);
    const size_t end = manifest.find_first_not_of("0123456789");
    if (end == 0 || end == std::string_view::npos || manifest[end] != '"')
        return std::nullopt;
    if (end + 1 < manifest.size() && manifest[end + 1] != '}' &&
        whitespace.find(manifest[end + 1]) == std::string_view::npos)
        return std::nullopt;
    return std::string(manifest.substr(0, end));
}

const BuildCompatibility& detect_steam_build()
{
    compatibility = {};
    wchar_t executable_path[MAX_PATH]{};
    const DWORD length = GetModuleFileNameW(nullptr, executable_path, MAX_PATH);
    if (length == 0 || length == MAX_PATH)
        return compatibility;
    const std::filesystem::path manifest_path =
        std::filesystem::path(executable_path).parent_path().parent_path().parent_path() / L"appmanifest_1280770.acf";
    std::ifstream input(manifest_path, std::ios::binary);
    if (!input)
        return compatibility;
    const std::string manifest(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>{});
    const std::optional<std::string> build = parse_steam_build_id(manifest);
    if (!build)
        return compatibility;
    compatibility.current_build = *build;
    compatibility.status =
        compatibility.current_build == game_offsets::supported_build ? BuildStatus::Compatible : BuildStatus::Mismatch;
    return compatibility;
}

const BuildCompatibility& build_compatibility()
{
    return compatibility;
}
}
