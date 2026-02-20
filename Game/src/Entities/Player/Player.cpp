//
// Created by Administrator on 2026/2/19.
//

#include "Player.h"

bool Player::init() {
    return Actor::init();
}

void Player::update(float deltaTime) {
    Actor::update(deltaTime);
}

void Player::render() {
    Actor::render();
}

void Player::destroy() {
    Actor::destroy();
}

Player::~Player() {
}
