//
// Created by Administrator on 2026/2/22.
//

#ifndef SUPERMARIOPROJECT_SPRITESTATE_H
#define SUPERMARIOPROJECT_SPRITESTATE_H
#include "StateMachineBase.h"


namespace Engine {
    class Sprite;
}

namespace Engine::System {
    class SpriteState:public Engine::System::IState{
    public:
        explicit SpriteState(Engine::Sprite* owner) {
            owner_=owner;
        }
        virtual Engine::Sprite* getOwner() const {
            return owner_;
        }
    protected:
        Engine::Sprite* owner_;
    };
}


#endif //SUPERMARIOPROJECT_SPRITESTATE_H