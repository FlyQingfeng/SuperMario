//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_PLAYER_H
#define SUPERMARIOPROJECT_PLAYER_H
#include "Actor/Sprite.h"
#include "Engine.h"

class PlayerAnimationStateMachine;


class Player : public Engine::Sprite{
    DECLARE_GAMEOBJECT_CLASS_AS(Player,"Player")
    REGISTER_CLASS_1_ARG(GameObject, Player,Vector2)
    REGISTER_CLASS_5_ARGS(GameObject, Player,Vector2, Vector2, Vector2, float, Color)
public:
    enum class PlayerStateType  : unsigned int{
        None = 0u,
        Dead = 1u<<0,
        Small= 1u<<1,
        Adult= 1u<<2,
        Normal= 1u<<3,
        Fire = 1u<<4,
        Star = 1u<<5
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
    explicit Player(Vector2 pos, Vector2 size={0,0}, Vector2 scale={1,1}, float rotation=0,Color color=WHITE);
    Player();

    bool init() override;

    void update(float deltaTime) override;

    void render() override;

    void destroy() override;

    ~Player() override;

    Texture loadPaper2D() override;

    //状态
    //状态互斥
    bool isMutex(PlayerStateFlag flag,PlayerStateFlag add_flag_value);//判断状态互斥
    void onUpdateState(PlayerStateType state);
    bool onAddState(PlayerStateType state);
    bool onRemoveState(PlayerStateType state);
    PlayerStateFlag getPlayerState() const { return state_flag_; }

    void setPlayerTextureRect(Rectangle rect) {
        player_texture_rect_ = rect;
    }
    Rectangle getPlayerTextureRect() const { return player_texture_rect_; }
private:
    const std::vector<MutexState> mutex_list_={
        {PlayerStateType::Adult, PlayerStateType::Small},
        {PlayerStateType::Normal, PlayerStateType::Fire},
        {PlayerStateType::Normal, PlayerStateType::Star},
        {PlayerStateType::Fire, PlayerStateType::Star}
    };
    //玩家状态对应的玩家大小
    std::unordered_map<PlayerStateType,Vector2> player_size_map_={
        {PlayerStateType::Adult, Vector2{32,64}},
        {PlayerStateType::Small, Vector2{32,32}},
        {PlayerStateType::Dead, Vector2{32,32}}
    };

    float player_texture_start_x_=80;
    Rectangle player_texture_rect_={0,0,16,32};//默认x+80

    Ptr<PlayerAnimationStateMachine> stateMachine_;

    //状态
    PlayerStateFlag state_flag_=0;
};


#endif //SUPERMARIOPROJECT_PLAYER_H