//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIO_RENDERER_H
#define SUPERMARIO_RENDERER_H


#include "raylib.h"
#include <string>

#include "Camera.h"

namespace Engine {

    class Renderer {
    public:
        static void ClearBackground(Color color);
        static void DrawText(const std::string& text, int x, int y, int fontSize, Color color);
        static void DrawTexture(const Texture2D& texture, int x, int y, Color tint = WHITE);
        static void DrawRectangle(int x, int y, int width, int height, Color color);
        static void DrawCircle(int centerX, int centerY, int radius, Color color);

        // 相机支持
        static void BeginMode2D(Engine::Camera2D camera);
        static void EndMode2D();
    private:
        Engine::Camera2D camera_;
    };

} // namespace Engine

#endif //SUPERMARIO_RENDERER_H