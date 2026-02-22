//
// Created by Administrator on 2026/2/22.
//
#include "PlayerAnimationState.h"

#include "Entities/Player/Player.h"

PlayerAnimationStateBase::PlayerAnimationStateBase(Player *owner)
    : SpriteState(owner)
{
}

Player * PlayerAnimationStateBase::getPlayer() {
    return dynamic_cast<Player*>(owner_);
}

void PlayerAnimationStateBase::enter() {
    //初始化动画
    normal_adult_animation_=std::make_shared<Engine::System::SpriteAnimation>(adult_size_, Vector2{animation_info_.offset_x,normal_offst_y_},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time);
    normal_small_animation_=std::make_shared<Engine::System::SpriteAnimation>(small_size_, Vector2{animation_info_.offset_x,normal_offst_y_+adult_size_.y},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time);
    fire_adult_animation_=std::make_shared<Engine::System::SpriteAnimation>(adult_size_, Vector2{animation_info_.offset_x,fire_offst_y_},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time);
    fire_small_animation_=std::make_shared<Engine::System::SpriteAnimation>(small_size_, Vector2{animation_info_.offset_x,fire_offst_y_+adult_size_.y},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time);
    star_adult_animation_=std::make_shared<Engine::System::SpriteAnimation>(adult_size_, Vector2{animation_info_.offset_x,star_offst_y_},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time);
    star_small_animation_=std::make_shared<Engine::System::SpriteAnimation>(small_size_, Vector2{animation_info_.offset_x,star_offst_y_+adult_size_.y},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time);
}

void PlayerAnimationStateBase::update(float deltaTime) {
    static Ref<Engine::System::SpriteAnimation> last_animation;
    Player* player=getPlayer();
    if (player) {
        Ref<Engine::System::SpriteAnimation> animation;
        if (player->hasState(Player::PlayerStateType::Normal)) {
            if (player->hasState(Player::PlayerStateType::Small)) {
                animation=normal_small_animation_;
            }else {
                animation=normal_adult_animation_;
            }
        }else if (player->hasState(Player::PlayerStateType::Fire)){
            if (player->hasState(Player::PlayerStateType::Small)) {
                animation=fire_small_animation_;
            }else {
                animation=fire_adult_animation_;
            }
        }else if (player->hasState(Player::PlayerStateType::Star)){
            if (player->hasState(Player::PlayerStateType::Small)) {
                animation=star_small_animation_;
            }else {
                animation=star_adult_animation_;
            }
        }
        if (!animation) {
            return;
        }
        if (last_animation!=animation) {
            if (last_animation) {
                last_animation->stop();
            }
        }
        if (!animation->isPlaying()) {
            animation->rePlay();
        }
        Rectangle frame=animation->getCurrentFrame();
        player->setPlayerTextureRect(frame);
        last_animation=animation;
    }
}

void PlayerAnimationStateBase::exit() {
}


void PlayerIdleAnimationState::enter() {
    animation_info_.offset_x=6*16;
    animation_info_.frame_count=1;
    PlayerAnimationStateBase::enter();
}




void PlayerWalkAnimationState::enter() {
    animation_info_.offset_x=0;
    animation_info_.frame_count=3;
    animation_info_.animation_time=0.6;
    PlayerAnimationStateBase::enter();
}
