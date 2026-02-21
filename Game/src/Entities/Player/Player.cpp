//
// Created by Administrator on 2026/2/19.
//

#include "Player.h"

bool Player::init() {
    return Sprite::init();
}

void Player::update(float deltaTime) {
    Sprite::update(deltaTime);
}

void Player::render() {
    Sprite::render();
}

void Player::destroy() {
    Sprite::destroy();
}

Player::~Player() {
}
