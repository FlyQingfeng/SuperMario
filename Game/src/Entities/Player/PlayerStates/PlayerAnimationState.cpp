//
// Created by Administrator on 2026/2/22.
//
#include "PlayerAnimationState.h"

#include "Component/PhysicsBody2D.h"
#include "Entities/Player/Player.h"
#include "Entities/Player/PlayerAnimationStateMachine.h"

PlayerAnimationStateBase::PlayerAnimationStateBase(PlayerAnimationStateMachine* parent,Player *owner)
    : SpriteState(owner),parent_(parent)
{
}

Player * PlayerAnimationStateBase::getPlayer() {
    return dynamic_cast<Player*>(owner_);
}

void PlayerAnimationStateBase::enter() {
    //初始化动画

    if (animation_info_.has_small) {
        normal_small_animation_=std::make_shared<Engine::System::SpriteAnimation>(animation_info_.small_size, RVector2{animation_info_.offset_x,animation_info_.offset_y+normal_offst_y_+animation_info_.adult_size.y},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time,animation_info_.is_loop);
        fire_small_animation_=std::make_shared<Engine::System::SpriteAnimation>(animation_info_.small_size, RVector2{animation_info_.offset_x,animation_info_.offset_y+fire_offst_y_+animation_info_.adult_size.y},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time,animation_info_.is_loop);
        star_small_animation_=std::make_shared<Engine::System::SpriteAnimation>(animation_info_.small_size, RVector2{animation_info_.offset_x,animation_info_.offset_y+star_offst_y_+animation_info_.adult_size.y},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time,animation_info_.is_loop);

        normal_small_animation_->setFinishCallBack([this]() {
            this->onAnimationFinish(normal_small_animation_);
        });
        fire_small_animation_->setFinishCallBack([this]() {
            this->onAnimationFinish(fire_small_animation_);
        });
        star_small_animation_->setFinishCallBack([this]() {
            this->onAnimationFinish(star_small_animation_);
        });
    }
    if (animation_info_.has_adult){
        normal_adult_animation_=std::make_shared<Engine::System::SpriteAnimation>(animation_info_.adult_size, RVector2{animation_info_.offset_x,animation_info_.offset_y+normal_offst_y_},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time,animation_info_.is_loop);
        fire_adult_animation_=std::make_shared<Engine::System::SpriteAnimation>(animation_info_.adult_size, RVector2{animation_info_.offset_x,animation_info_.offset_y+fire_offst_y_},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time,animation_info_.is_loop);
        star_adult_animation_=std::make_shared<Engine::System::SpriteAnimation>(animation_info_.adult_size, RVector2{animation_info_.offset_x,animation_info_.offset_y+star_offst_y_},animation_info_.step,animation_info_.frame_count,animation_info_.animation_time,animation_info_.is_loop);

        normal_adult_animation_->setFinishCallBack([this]() {
            this->onAnimationFinish(normal_adult_animation_);
        });
        fire_adult_animation_->setFinishCallBack([this]() {
            this->onAnimationFinish(fire_adult_animation_);
        });
        star_adult_animation_->setFinishCallBack([this]() {
            this->onAnimationFinish(star_adult_animation_);
        });
    }
}

void PlayerAnimationStateBase::update(float deltaTime) {
    static Ref<Engine::System::SpriteAnimation> last_animation;
    if (!animation_info_.has_adult && !animation_info_.has_small) return;
    Player* player=getPlayer();
    if (player) {
        Ref<Engine::System::SpriteAnimation> animation;
        if (player->hasState(Player::PlayerStateType::Dead)) {
            if (player->hasState(Player::PlayerStateType::Normal)) {
                animation=normal_small_animation_;
            }else if (player->hasState(Player::PlayerStateType::Fire)){
                animation=fire_small_animation_;
            }else if (player->hasState(Player::PlayerStateType::Star)){
                animation=star_small_animation_;
            }else {
                animation=normal_small_animation_;
            }
        }else {
            if (player->hasState(Player::PlayerStateType::Normal)) {
                if (player->hasState(Player::PlayerStateType::Small)) {
                    if (animation_info_.has_small) {
                        animation=normal_small_animation_;
                    }
                }else {
                    if (animation_info_.has_adult) {
                        animation=normal_adult_animation_;
                    }
                }
            }else if (player->hasState(Player::PlayerStateType::Fire)){
                if (player->hasState(Player::PlayerStateType::Small)) {
                    if (animation_info_.has_small) {
                        animation=fire_small_animation_;
                    }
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
        animation->update(deltaTime);
        RRectangle frame=animation->getCurrentFrame();
        player->setPlayerTextureRect(frame);
        last_animation=animation;
    }
}

void PlayerAnimationStateBase::exit() {
}

void PlayerAnimationStateBase::onAnimationFinish(Ref<Engine::System::SpriteAnimation> animation) {
}


void PlayerIdleAnimationState::enter() {
    animation_info_.offset_x=6*16;
    animation_info_.frame_count=1;
    PlayerAnimationStateBase::enter();
}

void PlayerIdleAnimationState::update(float deltaTime) {
    PlayerAnimationStateBase::update(deltaTime);
    Player * player=getPlayer();
    if (player) {
        RVector2 velocity=player->getPhysicsBodyComponent()->getVelocity();
        if (abs(velocity.x)>0.f) {
            getStateMachineInstance()->changeState(PlayerAnimationStateType::WALK);
        }
    }
}


void PlayerWalkAnimationState::enter() {
    animation_info_.offset_x=0;
    animation_info_.frame_count=3;
    animation_info_.animation_time=0.6;
    PlayerAnimationStateBase::enter();
}

void PlayerWalkAnimationState::update(float deltaTime) {
    PlayerAnimationStateBase::update(deltaTime);
    Player * player=getPlayer();
    if (player) {
        RVector2 velocity=player->getPhysicsBodyComponent()->getVelocity();
        if (abs(velocity.x) <= 1e-6f) {
            getStateMachineInstance()->changeState(PlayerAnimationStateType::BRAKE);
        }
    }
}

void PlayerJumpAnimationState::enter() {
    animation_info_.offset_x=4*16;
    animation_info_.frame_count=1;
    PlayerAnimationStateBase::enter();
}

void PlayerDeadAnimationState::enter() {
    animation_info_.offset_x=5*16;
    animation_info_.has_adult=false;
    animation_info_.frame_count=1;
    PlayerAnimationStateBase::enter();
}

void PlayerBrakeAnimationState::enter() {
    animation_info_.offset_x=3*16;
    animation_info_.frame_count=1;
    animation_info_.is_loop = false;
    animation_info_.animation_time=0.3;
    PlayerAnimationStateBase::enter();
    ENGINE_LOG_DEBUG("进入Brake状态   ")
}


void PlayerBrakeAnimationState::onAnimationFinish(Ref<Engine::System::SpriteAnimation> animation) {
    PlayerAnimationStateBase::onAnimationFinish(animation);
    ENGINE_LOG_DEBUG("Brake 动画播放完成   ")
    getStateMachineInstance()->changeState(PlayerAnimationStateType::IDLE);
}

void PlayerCrouchAnimationState::enter() {
    animation_info_.offset_x=5*16;
    animation_info_.offset_y=10;
    animation_info_.frame_count=1;
    animation_info_.adult_size=RVector2{16,22};
    animation_info_.has_small=false;
    PlayerAnimationStateBase::enter();

}

void PlayerClamberAnimationState::enter() {
    animation_info_.offset_x=7*16;
    animation_info_.frame_count=2;
    animation_info_.animation_time=0.4;
    PlayerAnimationStateBase::enter();
}

void PlayerShootAnimationState::enter() {
    animation_info_.offset_x=16*16;
    animation_info_.frame_count=3;
    animation_info_.animation_time=0.3;
    animation_info_.is_loop=false;
    animation_info_.has_small=false;
    PlayerAnimationStateBase::enter();
}

void PlayerShootAnimationState::onAnimationFinish(Ref<Engine::System::SpriteAnimation> animation) {
    PlayerAnimationStateBase::onAnimationFinish(animation);
    ENGINE_LOG_DEBUG("Shoot 动画播放完成 ")
    // getStateMachineInstance()->changeState(PlayerAnimationStateType::IDLE);
}

void PlayerSwimAnimationState::enter() {
    animation_info_.offset_x=9*16;
    animation_info_.frame_count=5;
    animation_info_.animation_time=0.7;
    PlayerAnimationStateBase::enter();
}

