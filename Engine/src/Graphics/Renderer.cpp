//
// Created by Administrator on 2026/2/19.
//

#include "Renderer.h"

#include "Camera.h"


void Engine::Renderer::ClearBackground(Color color) {
    ::ClearBackground(color);
}

void Engine::Renderer::DrawText(const std::string &text, int x, int y, int fontSize, Color color) {
    ::DrawText(text.c_str(), x, y, fontSize, color);
}

void Engine::Renderer::DrawTexture(const Texture2D &texture, int x, int y, Color tint) {
    ::DrawTexture(texture, x, y, tint);
}

void Engine::Renderer::DrawRectangle(int x, int y, int width, int height, Color color) {
    ::DrawRectangle( x, y, width, height, color);
}

void Engine::Renderer::DrawCircle(int centerX, int centerY, int radius, Color color) {
    ::DrawCircle( centerX, centerY, radius, color);
}

void Engine::Renderer::BeginMode2D(Engine::Camera2D camera) {
    ::BeginMode2D( camera.getRayLibCamera2D());
}

void Engine::Renderer::EndMode2D() {
    ::EndMode2D();
}
