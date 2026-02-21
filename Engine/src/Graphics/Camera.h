//
// Created by Administrator on 2026/2/21.
//

#ifndef SUPERMARIOPROJECT_CAMERA_H
#define SUPERMARIOPROJECT_CAMERA_H
#include "raylib.h"

//TODO 摄像机类未完成
namespace Engine {
    class Camera {
    };

    class Camera2D {
    public:
        Camera2D( Vector2 offset={0,0}, float rotation=0, Vector2 target={0,0}, float zoom=1);

        void setPostion(Vector2  pos);
        Vector2 getPosition();

        ::Camera2D getRayLibCamera2D();
    protected:
        Vector2 offset_;
        Vector2 target_;
        float rotation_;
        float zoom_;
    };
}



#endif //SUPERMARIOPROJECT_CAMERA_H