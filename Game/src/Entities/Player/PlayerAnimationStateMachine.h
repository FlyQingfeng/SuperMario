//
// Created by Administrator on 2026/2/22.
//

#ifndef SUPERMARIOPROJECT_PLAYERSTATEMACHINE_H
#define SUPERMARIOPROJECT_PLAYERSTATEMACHINE_H

#include "PlayerStates/PlayerAnimationState.h"


// 状态机
class PlayerAnimationStateMachine : public Engine::System::StateMachineBase<PlayerAnimationStateType>{
private:
    Player* owner_;
public:
    Player* getOwner() const {
        return owner_;
    }
    std::unique_ptr<Engine::System::IState> createState(PlayerAnimationStateType type) override;

    void update(float deltaTime) override;

    void changeState(PlayerAnimationStateType newStateType) override;

    PlayerAnimationStateType getCurrentStateType() const override;

    PlayerAnimationStateMachine(Player* owner,PlayerAnimationStateType initialStateType);
    ~PlayerAnimationStateMachine() override;
};


#endif //SUPERMARIOPROJECT_PLAYERSTATEMACHINE_H