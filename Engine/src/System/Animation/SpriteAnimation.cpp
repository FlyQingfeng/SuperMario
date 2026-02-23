//
// Created by Administrator on 2026/2/22.
//

#include "SpriteAnimation.h"

Engine::System::SpriteAnimation::SpriteAnimation(RVector2 frame_size, RVector2 frame_offset,RVector2 step,int frame_count, float animation_time, bool is_loop, bool is_finish_pause_on_last) {
    frame_size_ = frame_size;
    frame_offset_ = frame_offset;
    step_ = step;
    frame_count_ = frame_count;
    animation_time_ = animation_time;
    frame_time_ = animation_time / static_cast<float>(frame_count_);
    is_loop_ = is_loop;
    is_finish_pause_on_last_ = is_finish_pause_on_last;
    frames_.clear();
    for (int i = 0; i < frame_count_; i++) {
        RRectangle frame = {
            frame_offset_.x + i * step_.x,
            frame_offset_.y + i * step_.y,
            frame_size_.x,
            frame_size_.y
        };
        frames_.push_back(frame);
    }

}

void Engine::System::SpriteAnimation::setFinishCallBack(FinishCallBack callBack) {
    call_back_=callBack;
}

bool Engine::System::SpriteAnimation::isPlaying() const {
    return is_playing_;
}


void Engine::System::SpriteAnimation::rePlay() {
    timer_.stop();
    is_playing_ = true;
    current_frame_index_ = 0;
    current_time_ = 0;
    startPlayerTime_=::GetTime();
    if (frame_count_!=1) {
        startAnimationTimer();
    }
}

void Engine::System::SpriteAnimation::play() {
    is_playing_ = true;
}

void Engine::System::SpriteAnimation::stop() {
    is_playing_= false;
    timer_.stop();
}

float Engine::System::SpriteAnimation::getAnimationTime() const {
    if (frame_count_==1) {
        return ::GetTime()-startPlayerTime_;
    }
    return current_time_;
}

std::vector<RRectangle> Engine::System::SpriteAnimation::getFrames() {
    return frames_;
}

RRectangle Engine::System::SpriteAnimation::getCurrentFrame() {
    //优化
    if (frame_count_==1) {
        return frames_[0];
    }
    return frames_[current_frame_index_];
}

void Engine::System::SpriteAnimation::startAnimationTimer() {
    timer_.start(frame_time_*1000,[this]() {
        update();
    }, true);
}

void Engine::System::SpriteAnimation::update() {
    if (!is_playing_) return;
    if (current_frame_index_ >= frame_count_-1) {
        if (is_loop_) {
            current_frame_index_ = 0;
            current_time_ = 0;
        }
        else {
            current_frame_index_ = 0;
            if (is_finish_pause_on_last_) {
                current_frame_index_ = frame_count_ - 1;
            }
            if (call_back_) {
                call_back_();
            }
            timer_.stop();
        }
    }else {
        current_frame_index_++;
        current_time_+= frame_time_;
    }
}
