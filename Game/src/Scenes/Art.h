#pragma once
#include "raylib.h"
#include <string>
namespace Art {
inline Color ink = GetColor(0x171328ff), cream = GetColor(0xfff5d6ff), gold = GetColor(0xffd655ff),
             mint = GetColor(0x92ef9aff);
bool loadFont(const std::string &root);
void unloadFont();
void label(const char *text, int center, int y, Color color = WHITE, int size = 10);
} // namespace Art
