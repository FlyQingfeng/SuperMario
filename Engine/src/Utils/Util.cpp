//
// Created by Administrator on 2026/2/19.
//

#include "Util.h"

Engine::Timer::Timer() {
    thread_ = std::thread();
    b_running_ = false;
}

Engine::Timer::~Timer() {
    if (b_running_) stop();
    if (thread_.joinable()) thread_.join();
}

void Engine::Timer::start(int interval, std::function<void()> func, bool loop) {
    if (b_running_) return;
    b_running_ = true;
    if (loop)
    {
        thread_ = std::thread([this, interval, func]() {
            while (b_running_) {
                func();
                std::this_thread::sleep_for(std::chrono::milliseconds(interval));
            }
        });
        thread_.detach();
    }
    else
    {
        thread_ = std::thread([this, interval, func]() {
            double t = 0.f;
            while (b_running_) {
                t+=20;
                if (t>= interval)
                {
                    func();
                    b_running_ = false;//清除运行
                    break;
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(20));
            }
            });
        thread_.detach();
    }
}

void Engine::Timer::stop() {
    b_running_ = false;
}
