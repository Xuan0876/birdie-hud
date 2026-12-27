// Birdie — HUD overlay for MSFS 2024. Copyright (C) 2026 Naux. GPL-3.0-only (+ §7(b) attribution, see NOTICE).
#pragma once

#include <cstdint>
#include <filesystem>
#include <vector>

namespace birdie::test {

struct Image {
  int w = 0, h = 0;
  std::vector<std::uint8_t> px;  // RGBA rows
};

bool load_png_rgba(const std::filesystem::path& file, Image& img);
bool save_png_rgba(const std::filesystem::path& file, const Image& img);

}  // namespace birdie::test
