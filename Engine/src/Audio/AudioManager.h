//
// Created by Administrator on 2026/2/19.
//

#ifndef SUPERMARIO_AUDIOMANAGER_H
#define SUPERMARIO_AUDIOMANAGER_H


#include <string>
#include <unordered_map>

#include "DefType.h"
#include "../../libs/raylib-cpp/include/raylib-cpp.hpp"

namespace Engine {

    class AudioManager {
    public:
        static AudioManager& Instance();

        void Initialize();
        void Shutdown();

        void LoadSound(const std::string& name, const std::string& path);
        void PlaySound(const std::string& name);
        void StopSound(const std::string& name);

        void LoadMusic(const std::string& path);
        void PlayMusic();
        void StopMusic();
        void UpdateMusic();

        // 音量控制
        void SetMasterVolume(float vol);
        void SetMusicVolume(float vol);
        void SetSFXVolume(float vol);

        float GetMasterVolume() const { return masterVolume; }
        void ToggleMute();
        bool IsMuted() const { return isMuted; }

    private:
        Ref<RAudioDevice> audioDevice_;
        AudioManager();
        ~AudioManager();

        void UpdateAllVolumes();

        std::unordered_map<std::string, RSound> sounds;
        RMusic currentMusic;

        float masterVolume;
        float musicVolume;
        float sfxVolume;
        bool isMuted;
        float savedVolume;
    };

} // namespace Engine

#endif //SUPERMARIO_AUDIOMANAGER_H