//
// Created by Administrator on 2026/2/22.
//

#include "PlayerAnimationStateMachine.h"


std::unique_ptr<Engine::System::IState> PlayerAnimationStateMachine::createState(PlayerAnimationStateType type) {
    switch (type) {
        case IDLE:
            return std::make_unique<PlayerIdleAnimationState>(this,owner_);
        case WALK:
            return std::make_unique<PlayerWalkAnimationState>(this,owner_);
        case JUMP:
            return std::make_unique<PlayerJumpAnimationState>(this,owner_);
        case DEAD:
            return std::make_unique<PlayerDeadAnimationState>(this,owner_);
        case HURT:
            return std::make_unique<PlayerHurtAnimationState>(this,owner_);
        case BRAKE:
            return std::make_unique<PlayerBrakeAnimationState>(this,owner_);
        case CROUCH:
            return std::make_unique<PlayerCrouchAnimationState>(this,owner_);
        case CLAMBER:
            return std::make_unique<PlayerClamberAnimationState>(this,owner_);
        case SHOOT:
            return std::make_unique<PlayerShootAnimationState>(this,owner_);
        case SWIM:
            return std::make_unique<PlayerSwimAnimationState>(this,owner_);
        default:
            return nullptr;
    }
}

void PlayerAnimationStateMachine::update(float deltaTime) {
    StateMachineBase<PlayerAnimationStateType>::update(deltaTime);
}

void PlayerAnimationStateMachine::changeState(PlayerAnimationStateType newStateType) {
    //状态机
    PlayerAnimationStateType currentStateType = getCurrentStateType();
    if (currentStateType == newStateType) return;

    bool canChange = false;
    if (currentStateType == PlayerAnimationStateType::IDLE && (newStateType == PlayerAnimationStateType::WALK || newStateType == PlayerAnimationStateType::JUMP)) {
        canChange=true;
    }
    if (currentStateType == PlayerAnimationStateType::WALK && (newStateType == PlayerAnimationStateType::BRAKE || newStateType == PlayerAnimationStateType::JUMP)) {
        canChange=true;
    }
    if (currentStateType == PlayerAnimationStateType::BRAKE && (newStateType == PlayerAnimationStateType::IDLE || newStateType == PlayerAnimationStateType::JUMP)) {
        canChange=true;
    }
    if (currentStateType == PlayerAnimationStateType::JUMP && newStateType == PlayerAnimationStateType::IDLE) {
        canChange=true;
    }
    if (canChange) {
        StateMachineBase<PlayerAnimationStateType>::changeState(newStateType);
    }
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
