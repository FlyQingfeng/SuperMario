#pragma once

#ifdef GAME_DEBUG
#include "Core/Window.h"

// 主线程只记录耗时，不在物理循环里输出日志。
namespace FrameTiming {
struct Frame {
    double input = 0;
    double physics = 0;
    double particles = 0;
    double save = 0;
};
inline Frame current;

struct Timer {
    double &total;
    double start = Feather2D::getTime();
    ~Timer() { total += (Feather2D::getTime() - start) * 1000; }
};
}
#define TIME_PHASE(field) FrameTiming::Timer field##Timer{FrameTiming::current.field}
#else
#define TIME_PHASE(field) ((void)0)
#endif
