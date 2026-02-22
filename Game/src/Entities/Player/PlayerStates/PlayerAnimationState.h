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
    FALL, //下落x
    SHOOT, //发射x
    DEAD //死亡x
};
class Player;
class PlayerAnimationStateBase : public Engine::System::SpriteState{
    struct PlayerAnimationInfo {
        float offset_x=0;
        int frame_count=1;
        float animation_time=0.2;
        Vector2 step=Vector2{16,0};
    };
public:
    explicit PlayerAnimationStateBase(Player* owner);
    Player* getPlayer();

    void enter() override;

    void update(float deltaTime) override;

    void exit() override;

protected:
    //贴图偏移
    const float normal_offst_y_=0;
    const float fire_offst_y_=48;
    const float star_offst_y_=48*3;
    const float star_offst_y_1_=48*4;
    const float star_offst_y_2_=48*5;

    // 成年尺寸
    const Vector2 adult_size_=Vector2{16,32};
    const Vector2 small_size_=Vector2{16,16};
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
};

// 移动
class PlayerWalkAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;

    void enter() override;
};

// 跳跃
class PlayerJumpAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;
};

// 下落
class PlayerFallAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;
};

// 死亡
class PlayerDeadAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;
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
};

// 蹲下
class PlayerCrouchAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;
};

// 爬墙
class PlayerClamberAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;
};

// 发射
class PlayerShootAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;
};

// 游泳
class PlayerSwimAnimationState : public PlayerAnimationStateBase{
public:
    using PlayerAnimationStateBase::PlayerAnimationStateBase;
};

#endif //SUPERMARIOPROJECT_PLAYERSTATE_H