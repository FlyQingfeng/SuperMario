//
// Created by Administrator on 2026/2/19.
//

#ifndef ENGINE_CLASSFACTORY_H
#define ENGINE_CLASSFACTORY_H

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <tuple>
#include <type_traits>
#include "Logger.h"

namespace Engine {

// ============ 多参数工厂类 ============
template<typename BaseClass, typename... Args>
class ClassFactory {
public:
    using CreatorFunc = std::function<std::shared_ptr<BaseClass>(Args...)>;

    static ClassFactory& Instance() {
        static ClassFactory instance;
        return instance;
    }

    void Register(const std::string& name, CreatorFunc creator) {
        creators_[name] = std::move(creator);
#ifdef ENGINE_DEBUG
        size_t param_count = sizeof...(Args);
        ENGINE_LOG_DEBUG("注册类型： {} (参数个数： {} )", name, param_count);
#endif
    }

    std::shared_ptr<BaseClass> Create(const std::string& name, Args... args) {
        auto it = creators_.find(name);
        if (it != creators_.end()) {
            return it->second(std::forward<Args>(args)...);
        }
#ifdef ENGINE_DEBUG
        ENGINE_LOG_ERROR("未注册类型：{}", name);
#endif
        return nullptr;
    }

    // 使用元组参数创建
    std::shared_ptr<BaseClass> CreateFromTuple(const std::string& name, const std::tuple<Args...>& args) {
        auto it = creators_.find(name);
        if (it != creators_.end()) {
            return std::apply(it->second, args);
        }
        return nullptr;
    }

    bool IsRegistered(const std::string& name) const {
        return creators_.find(name) != creators_.end();
    }

private:
    ClassFactory() = default;
    std::unordered_map<std::string, CreatorFunc> creators_;
};

// 无参数注册
#define REGISTER_CLASS(BaseClass, RegClass) \
    private: \
        struct AutoRegistrar_##RegClass##_0 { \
            AutoRegistrar_##RegClass##_0() { \
                ::Engine::ClassFactory<BaseClass>::Instance().Register( \
                    #RegClass, \
                    []() -> std::shared_ptr<BaseClass> { \
                        return std::make_shared<RegClass>(); \
                    } \
                ); \
            } \
        }; \
    inline static AutoRegistrar_##RegClass##_0 auto_registrar_##RegClass##_0_;

// 1个参数注册
#define REGISTER_CLASS_1_ARG(BaseClass, RegClass, T1) \
    private: \
        struct AutoRegistrar_##RegClass##_1 { \
            AutoRegistrar_##RegClass##_1() { \
                ::Engine::ClassFactory<BaseClass, T1>::Instance().Register( \
                    #RegClass, \
                    [](T1 arg1) -> std::shared_ptr<BaseClass> { \
                        return std::make_shared<RegClass>(arg1); \
                    } \
                ); \
            } \
        }; \
    inline static AutoRegistrar_##RegClass##_1 auto_registrar_##RegClass##_1_;

// 2个参数注册
#define REGISTER_CLASS_2_ARGS(BaseClass, RegClass, T1, T2) \
    private: \
        struct AutoRegistrar_##RegClass##_2 { \
            AutoRegistrar_##RegClass##_2() { \
                ::Engine::ClassFactory<BaseClass, T1, T2>::Instance().Register( \
                    #RegClass, \
                    [](T1 arg1, T2 arg2) -> std::shared_ptr<BaseClass> { \
                        return std::make_shared<RegClass>(arg1, arg2); \
                    } \
                ); \
            } \
        }; \
    inline static AutoRegistrar_##RegClass##_2 auto_registrar_##RegClass##_2_;

// 3个参数注册
#define REGISTER_CLASS_3_ARGS(BaseClass, RegClass, T1, T2, T3) \
    private: \
        struct AutoRegistrar_##RegClass##_3 { \
            AutoRegistrar_##RegClass##_3() { \
                ::Engine::ClassFactory<BaseClass, T1, T2, T3>::Instance().Register( \
                    #RegClass, \
                    [](T1 arg1, T2 arg2, T3 arg3) -> std::shared_ptr<BaseClass> { \
                        return std::make_shared<RegClass>(arg1, arg2, arg3); \
                    } \
                ); \
            } \
        }; \
    inline static AutoRegistrar_##RegClass##_3 auto_registrar_##RegClass##_3_;

// 4个参数注册
#define REGISTER_CLASS_4_ARGS(BaseClass, RegClass, T1, T2, T3, T4) \
    private: \
        struct AutoRegistrar_##RegClass##_4 { \
            AutoRegistrar_##RegClass##_4() { \
                ::Engine::ClassFactory<BaseClass, T1, T2, T3, T4>::Instance().Register( \
                    #RegClass, \
                    [](T1 arg1, T2 arg2, T3 arg3, T4 arg4) -> std::shared_ptr<BaseClass> { \
                        return std::make_shared<RegClass>(arg1, arg2, arg3, arg4); \
                    } \
                ); \
            } \
        }; \
    inline static AutoRegistrar_##RegClass##_4 auto_registrar_##RegClass##_4_;

// 5个参数注册
#define REGISTER_CLASS_5_ARGS(BaseClass, RegClass, T1, T2, T3, T4, T5) \
    private: \
        struct AutoRegistrar_##RegClass##_5 { \
            AutoRegistrar_##RegClass##_5() { \
                ::Engine::ClassFactory<BaseClass, T1, T2, T3, T4, T5>::Instance().Register( \
                    #RegClass, \
                    [](T1 arg1, T2 arg2, T3 arg3, T4 arg4, T5 arg5) -> std::shared_ptr<BaseClass> { \
                        return std::make_shared<RegClass>(arg1, arg2, arg3, arg4, arg5); \
                    } \
                ); \
            } \
        }; \
    inline static AutoRegistrar_##RegClass##_5 auto_registrar_##RegClass##_5_;

// 6个参数注册
#define REGISTER_CLASS_6_ARGS(BaseClass, RegClass, T1, T2, T3, T4, T5, T6) \
    private: \
        struct AutoRegistrar_##RegClass##_6 { \
            AutoRegistrar_##RegClass##_6() { \
                ::Engine::ClassFactory<BaseClass, T1, T2, T3, T4, T5, T6>::Instance().Register( \
                    #RegClass, \
                    [](T1 arg1, T2 arg2, T3 arg3, T4 arg4, T5 arg5, T6 arg6) -> std::shared_ptr<BaseClass> { \
                        return std::make_shared<RegClass>(arg1, arg2, arg3, arg4, arg5, arg6); \
                    } \
                ); \
            } \
        }; \
    inline static AutoRegistrar_##RegClass##_6 auto_registrar_##RegClass##_6_;

} // namespace Engine

#endif //SUPERMARIOPROJECT_CLASSFACTORY_H