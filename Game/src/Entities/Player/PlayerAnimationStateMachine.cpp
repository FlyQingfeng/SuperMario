//
// Created by Administrator on 2026/2/22.
//

#include "PlayerAnimationStateMachine.h"


std::unique_ptr<Engine::System::IState> PlayerAnimationStateMachine::createState(PlayerAnimationStateType type) {
    switch (type) {
        case IDLE:
            return std::make_unique<PlayerIdleAnimationState>(owner_);
        case WALK:
            return std::make_unique<PlayerWalkAnimationState>(owner_);
        case JUMP:
            return std::make_unique<PlayerJumpAnimationState>(owner_);
        case FALL:
            return std::make_unique<PlayerFallAnimationState>(owner_);
        case DEAD:
            return std::make_unique<PlayerDeadAnimationState>(owner_);
        case HURT:
            return std::make_unique<PlayerHurtAnimationState>(owner_);
        case BRAKE:
            return std::make_unique<PlayerBrakeAnimationState>(owner_);
        case CROUCH:
            return std::make_unique<PlayerCrouchAnimationState>(owner_);
        case CLAMBER:
            return std::make_unique<PlayerClamberAnimationState>(owner_);
        case SHOOT:
            return std::make_unique<PlayerShootAnimationState>(owner_);
        case SWIM:
            return std::make_unique<PlayerSwimAnimationState>(owner_);
        default:
            return nullptr;
    }
}

void PlayerAnimationStateMachine::update(float deltaTime) {
    StateMachineBase<PlayerAnimationStateType>::update(deltaTime);
}

void PlayerAnimationStateMachine::changeState(PlayerAnimationStateType newStateType) {
    StateMachineBase<PlayerAnimationStateType>::changeState(newStateType);
}

PlayerAnimationStateType PlayerAnimationStateMachine::getCurrentStateType() const {
    return StateMachineBase<PlayerAnimationStateType>::getCurrentStateType();
}

PlayerAnimationStateMachine::PlayerAnimationStateMachine(Player *owner, PlayerAnimationStateType initialStateType)
    : StateMachineBase<PlayerAnimationStateType>(initialStateType),owner_(owner)
{
    initialize(initialStateType);
}


PlayerAnimationStateMachine::~PlayerAnimationStateMachine() {
}
