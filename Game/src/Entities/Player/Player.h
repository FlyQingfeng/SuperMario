//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_PLAYER_H
#define SUPERMARIOPROJECT_PLAYER_H
#include "Actor/Sprite.h"
#include "Engine.h"
#include "PlayerStates/PlayerAnimationState.h"

namespace Engine::Component2D {
    class GravityComponent;
}

namespace Engine::Component2D {
    class PhysicsBody2D;
    class TransformComponent2D;
}

class PlayerAnimationStateMachine;


class Player : public Engine::Sprite{
    DECLARE_GAMEOBJECT_CLASS_AS(Player,"Player")
    REGISTER_CLASS_1_ARG(GameObject, Player,RVector2)
    REGISTER_CLASS_5_ARGS(GameObject, Player,RVector2, RVector2, RVector2, float, RColor)
public:
    enum class PlayerStateType  : unsigned int{
        None = 0u,
        Dead = 1u<<0,
        Small= 1u<<1,
        Adult= 1u<<2,
        Normal= 1u<<3,
        Fire = 1u<<4,
        Star = 1u<<5,
        //蹲下
        Crouch = 1u<<6,
    };
    //互斥状态对
    struct MutexState {
        PlayerStateType flag1;
        PlayerStateType flag2;
    };
    using PlayerStateFlag = unsigned int;
    bool hasState(PlayerStateType flagToCheck) {
        auto flagValue = static_cast<PlayerStateFlag>(flagToCheck);
        return (state_flag_ & flagValue) != 0;
    }
    PlayerStateFlag addState(PlayerStateType flagToAdd) {
        auto flagValue = static_cast<PlayerStateFlag>(flagToAdd);
        if (onAddState(flagToAdd)) {
            state_flag_=state_flag_ | flagValue;
            onUpdateState(flagToAdd);
        }
        return state_flag_;
    }

    PlayerStateFlag removeState(PlayerStateType flagToRemove) {
        auto flagValue = static_cast<PlayerStateFlag>(flagToRemove);
        if (onRemoveState(flagToRemove)) {
            state_flag_=state_flag_ & ~flagValue;
        }
        return state_flag_;
    }
    PlayerStateFlag toggleState(PlayerStateType flagToToggle) {
        auto flagValue = static_cast<PlayerStateFlag>(flagToToggle);
        return state_flag_ ^ flagValue;
    }

public:
    explicit Player(RVector2 pos, RVector2 size={0,0}, RVector2 scale={1,1}, float rotation=0,RColor color=WHITE);
    Player();

    bool init() override;

    void update(float deltaTime) override;

    void render() override;

    void destroy() override;

    ~Player() override;

    Ref<const RTexture> loadPaper2D() override;

    //射击
    void shoot();

    //按键控制
    void keyControlHandle(float deltaTime);

    //状态
    //状态互斥
    bool isMutex(PlayerStateFlag flag,PlayerStateFlag add_flag_value);//判断状态互斥
    void onUpdateState(PlayerStateType state);
    bool onAddState(PlayerStateType state);
    bool onRemoveState(PlayerStateType state);
    PlayerStateFlag getPlayerState() const { return state_flag_; }

    //动画状态机
    void switchAnimationState(PlayerAnimationStateType  state);


    void setPlayerTextureRect(RRectangle rect) {
        player_texture_rect_ = rect;
    }
    RRectangle getPlayerTextureRect() const { return player_texture_rect_; }

    void addMoveInput(RVector2  input);
    void jump();
    void stopJump();

    Ref<Engine::Component2D::PhysicsBody2D> getPhysicsBodyComponent() const { return physics_body_component_; }
    Ref<Engine::Component2D::GravityComponent> getGravityComponent() const { return gravity_component_; }
    
    bool isGrounded() const { return is_grounded_; }

    //角色落地
    void onFallGrounded();


private:
    void onCollision(const Engine::Component2D::PhysicCollisionEvent& event);

    Ref<Engine::Component2D::PhysicsBody2D> physics_body_component_;
    Ref<Engine::Component2D::GravityComponent> gravity_component_;

    bool has_collision_=false;
    bool has_move_input=false;
    bool is_grounded_=false;
    
    // 跳跃相关
    bool is_jumping_ = false;
    bool is_jump_held_ = false;
    float jump_hold_timer_ = 0.0f;
    const float MAX_JUMP_HOLD_TIME = 0.3f;      // 最大跳跃按住时间（增加到0.3秒）
    const float JUMP_VELOCITY = -520.0f;        // 初始跳跃速度（稍微减小）
    const float NORMAL_GRAVITY_SCALE = 1.2f;    // 正常重力缩放（增加）
    const float JUMPING_GRAVITY_SCALE = 0.3f;   // 跳跃时按住键的重力缩放（减小，更轻）

    const std::vector<MutexState> mutex_list_={
        {PlayerStateType::Adult, PlayerStateType::Small},
        {PlayerStateType::Dead, PlayerStateType::Adult},
        {PlayerStateType::Normal, PlayerStateType::Fire},
        {PlayerStateType::Normal, PlayerStateType::Star},
        {PlayerStateType::Fire, PlayerStateType::Star}
    };
    //玩家状态对应的玩家大小
    std::unordered_map<PlayerStateType,RVector2> player_size_map_={
        {PlayerStateType::Adult, RVector2{32,64}},
        {PlayerStateType::Small, RVector2{32,32}},
        {PlayerStateType::Crouch, RVector2{32,32}},
        {PlayerStateType::Dead, RVector2{32,32}}
    };

    float player_texture_start_x_=80;
    RRectangle player_texture_rect_={0,0,16,32};//默认x+80
    // Rectangle sprite_rect_={0,0,32,64};

    Ptr<PlayerAnimationStateMachine> animationStateMachine_;

    //状态
    PlayerStateFlag state_flag_=0;

    Ref<Engine::UI::UIWidget> debug_ui_;
};


#endif //SUPERMARIOPROJECT_PLAYER_H