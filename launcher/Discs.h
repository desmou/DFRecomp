// SPDX-License-Identifier: GPL-3.0-only
// Deep Fear's two discs, for the launchers (Windows and Linux): a disc image's number in the set, read from its
// header ("CD-2/2"), and the other disc looked for beside the one chosen. The images are only ever read.
#pragma once

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <system_error>
#include <vector>

namespace discs {

namespace fs = std::filesystem;

// The Saturn header (the first 256 bytes of the data track) of a .cue's disc or an .iso; empty if it cannot be read
inline std::string header(const fs::path& image) {
    std::string ext = image.extension().string();
    std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return char(std::tolower(c)); });
    fs::path track = image;
    if (ext == ".cue") {
        std::ifstream cue(image);
        std::string line;
        track.clear();
        while (track.empty() && std::getline(cue, line)) {
            const size_t file = line.find("FILE");
            if (file == std::string::npos) continue;
            const size_t open = line.find('"', file), close = open == std::string::npos ? open : line.find('"', open + 1);
            if (close != std::string::npos) {
                const std::string name = line.substr(open + 1, close - open - 1);
                track = image.parent_path() / fs::path(std::u8string(name.begin(), name.end()));
            }
        }
        if (track.empty()) return {};
    } else if (ext != ".iso") {
        return {};
    }
    std::ifstream data(track, std::ios::binary);
    std::array<char, 16 + 256> start{};
    if (!data.read(start.data(), start.size())) return {};
    static const char sync[12] = {0, char(0xFF), char(0xFF), char(0xFF), char(0xFF), char(0xFF), char(0xFF), char(0xFF),
                                  char(0xFF), char(0xFF), char(0xFF), 0};
    const char* at = std::equal(sync, sync + 12, start.data()) ? start.data() + 16 : start.data();
    std::string text(at, 256);
    return text.compare(0, 16, "SEGA SEGASATURN ") == 0 ? text : std::string();
}

// Its number in the set ("CD-2/2": 2; 1 if it does not say; 0 if it is not a Saturn disc)
inline int number(const std::string& head) {
    if (head.empty()) return 0;
    int n = 0, of = 0;
    return std::sscanf(head.substr(0x38, 8).c_str(), "CD-%d/%d", &n, &of) == 2 && n >= 1 && n <= of ? n : 1;
}

// The other disc of the same game (the same product number, another number) beside the chosen one: in its folder,
// a folder in it, or a folder beside it. Empty if there is none.
inline fs::path other(const fs::path& chosen) {
    const std::string head = header(chosen);
    if (head.empty()) return {};
    std::error_code error;
    const fs::path folder = chosen.parent_path();
    std::vector<fs::path> folders = {folder};
    for (const fs::path& above : {folder, folder.parent_path()}) {
        for (const auto& entry : fs::directory_iterator(above, error))
            if (entry.is_directory(error) && entry.path() != folder) folders.push_back(entry.path());
    }
    for (const fs::path& where : folders) {
        std::vector<fs::path> images;
        for (const auto& entry : fs::directory_iterator(where, error)) {
            std::string ext = entry.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), [](unsigned char c) { return char(std::tolower(c)); });
            if (entry.is_regular_file(error) && (ext == ".cue" || ext == ".iso")) images.push_back(entry.path());
        }
        std::sort(images.begin(), images.end());
        for (const fs::path& image : images) {
            const std::string found = header(image);
            if (!found.empty() && found.compare(0x20, 10, head, 0x20, 10) == 0 && number(found) != number(head)) return image;
        }
    }
    return {};
}

} // namespace discs
