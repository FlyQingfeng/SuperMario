//
// Created by Administrator on 2026/2/22.
//

#ifndef SUPERMARIOPROJECT_PLAYERSTATE_H
#define SUPERMARIOPROJECT_PLAYERSTATE_H

#include <Engine.h>

enum PlayerAnimationStateType{
    IDLE, //待机x
    WALK, //移动x
    BRAKE, //减速x
    JUMP, //跳跃x
    CROUCH, //蹲下x
    CLAMBER, //爬墙x
    HURT, //受伤x
    SWIM, //游泳x
    SHOOT, //发射x
    DEAD //死亡x
};
class Player;
class PlayerAnimationStateMachine;
class PlayerAnimationStateBase : public Engine::System::SpriteState{
    struct PlayerAnimationInfo {
        bool has_small=true;
        bool has_adult=true;
        bool is_loop=true;
        float offset_x=0;
        float offset_y=0;
        int frame_count=1;
        float animation_time=0.2;
        RVector2 step=RVector2{16,0};
        RVector2 adult_size=RVector2{16,32};
        RVector2 small_size=RVector2{16,16};
    };
public:
    explicit PlayerAnimationStateBase(PlayerAnimationStateMachine* parent,Player* owner);
    Player* getPlayer();
    PlayerAnimationStateMachine* getStateMachineInstance() const {
        return parent_;
    }

    void enter() override;

    void update(float deltaTime) override;

    void exit() override;

    virtual void onAnimationFinish(Ref<Engine::System::SpriteAnimation>  animation);
protected:
    PlayerAnimationStateMachine* parent_;

    //贴图偏移
    const float normal_offst_y_=0;
    const float fire_offst_y_=48;
    const float star_offst_y_=48*3;
    const float star_offst_y_1_=48*4;
    const float star_offst_y_2_=48*5;
protected:
    //动画初始化配置
    PlayerAnimationInfo animation_info_;

    Ref<Engine::System::SpriteAnimation> normal_adult_animation_;
    Ref<Engine::System::SpriteAnimation> fire_adult_animation_;
    Ref<Engine::System::SpriteAnimation> star_adult_animation_;
    Ref<Engine::System::SpriteAnimation> normal_small_animation_;
    Ref<Engine::System::SpriteAnimation> fire_small_animation_;
    Ref<Engine::System::SpriteAnimation> star_small_animation_;
};

// 待机
class PlayerIdleAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;

    void update(float deltaTime) override;
};

// 移动
class PlayerWalkAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;

    void update(float deltaTime) override;
};

// 跳跃
class PlayerJumpAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;
};

// 死亡
class PlayerDeadAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;
};

// 受伤
class PlayerHurtAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;
};

// 减速
class PlayerBrakeAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;

    void onAnimationFinish(Ref<Engine::System::SpriteAnimation> animation) override;
};

// 蹲下
class PlayerCrouchAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;
};

// 爬墙
class PlayerClamberAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;
};

// 发射
class PlayerShootAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;

    void onAnimationFinish(Ref<Engine::System::SpriteAnimation> animation) override;
};

// 游泳
class PlayerSwimAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;
};

#endif //SUPERMARIOPROJECT_PLAYERSTATE_H