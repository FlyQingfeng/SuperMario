//
// Created by Administrator on 2026/2/22.
//

#ifndef SUPERMARIOPROJECT_SPRITEANIMATION_H
#define SUPERMARIOPROJECT_SPRITEANIMATION_H
#include <vector>

#include "../../../libs/raylib-cpp/include/raylib-cpp.hpp"
#include "Utils/Util.h"

namespace Engine::System {
    class SpriteAnimation {
        using FinishCallBack=std::function<void()>;
    public:
        SpriteAnimation(RVector2 frame_size, RVector2 frame_offset,RVector2 step,int frame_count, float animation_time, bool is_loop = true, bool is_finish_pause_on_last = false);
        ~SpriteAnimation()=default;
        void setFinishCallBack(FinishCallBack callBack);
        bool isPlaying() const;
        void rePlay();
        void play();
        void stop();
        float getAnimationTime() const;
        std::vector<RRectangle> getFrames();
        RRectangle getCurrentFrame();
        void update(float deltaTime);
    private:
        FinishCallBack call_back_;
        RRectangle frame_ = {0,0,0,0};
        bool is_playing_ = false;
        float animation_time_ = 0;//动画时长
        float current_time_ = 0;//当前播放时长
        int current_frame_index_ = 0;//当前播放时长
        float frame_time_ = 0;//每帧时长
        int frame_count_ = 0;//帧数
        bool is_loop_ = true;//是否循环播放
        bool ues_timer_=false;

        //结束时是否暂停到最后一帧
        bool is_finish_pause_on_last_ = false;
        std::vector <RRectangle> frames_;
        RVector2 frame_size_; //帧大小
        RVector2 frame_offset_;//帧偏移
        RVector2 step_; //帧步进
        Timer timer_={};

        float startPlayerTime_=0;
    };
}



#endif //SUPERMARIOPROJECT_SPRITEANIMATION_H