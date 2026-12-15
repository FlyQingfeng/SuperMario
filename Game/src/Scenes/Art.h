#pragma once
#include "Graphics/Renderer.h"
#include <string>
namespace Art {
inline constexpr Color ink = Feather2D::Renderer::ColorFromRGBA(0x171328ff);
inline constexpr Color cream = Feather2D::Renderer::ColorFromRGBA(0xfff5d6ff);
inline constexpr Color gold = Feather2D::Renderer::ColorFromRGBA(0xffd655ff);
inline constexpr Color mint = Feather2D::Renderer::ColorFromRGBA(0x92ef9aff);
bool loadFont(const std::string &root);
void unloadFont();
void label(const std::string &text, int center, int y, Color color = WHITE, int size = 10);
} // namespace Art
