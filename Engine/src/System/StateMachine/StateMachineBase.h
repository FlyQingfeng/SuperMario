//
// Created by Administrator on 2026/2/22.
//

#ifndef SUPERMARIOPROJECT_STATEMACHINE_H
#define SUPERMARIOPROJECT_STATEMACHINE_H
#include <functional>
#include <memory>

#include "Logger.h"

namespace Engine::System {
    //状态机接口
    class IState {
    public:
        virtual ~IState() = default; // 虚析构函数确保派生类能被正确销毁
        virtual void enter() = 0;    // 状态进入时调用
        virtual void update(float deltaTime) = 0;   // 状态更新时调用 (相当于主循环)
        virtual void exit() = 0;     // 状态退出时调用
    };

    template<class T>
    class StateMachineBase {
    private:
        std::unique_ptr<IState> currentState;
        T currentStateType;
    protected:
        // 添加受保护的初始化方法
        void initialize(T initialStateType) {
            currentState = createState(initialStateType);
            if(currentState) {
                currentState->enter();
            } else {
                ENGINE_LOG_DEBUG("创建状态失败 ");
            }
        }
    public:
        virtual ~StateMachineBase() = default;
        explicit StateMachineBase(T initialStateType) : currentStateType(initialStateType){
        }
        virtual std::unique_ptr<IState> createState(T type)=0;
        virtual void update(float deltaTime) {
            if (!currentState) return;
            currentState->update(deltaTime);
        }
        virtual void changeState(T newStateType) {
            if (newStateType == currentStateType) return;
            if (currentState) {
                currentState->exit(); // 退出当前状态
            }
            currentStateType = newStateType;
            currentState = createState(newStateType); // 创建新状态
            if (!currentState) {
                ENGINE_LOG_DEBUG("创建状态失败 ");
                currentState.reset();
                return;
            }
            currentState->enter();
        }
        virtual T getCurrentStateType() const {
            return currentStateType;
        }
    };

}



#endif //SUPERMARIOPROJECT_STATEMACHINE_H
