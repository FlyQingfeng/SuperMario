//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIOPROJECT_DEFTYPE_H
#define SUPERMARIOPROJECT_DEFTYPE_H
#include <memory>


template<typename T>
using Ref = std::shared_ptr<T>;

template<typename T>
using WeakRef = std::weak_ptr<T>;

template<typename T>
using Ptr = std::unique_ptr<T>;



#endif //SUPERMARIOPROJECT_DEFTYPE_H