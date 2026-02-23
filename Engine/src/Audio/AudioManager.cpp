//
// Created by Administrator on 2026/2/19.
//

#include "AudioManager.h"

Engine::AudioManager & Engine::AudioManager::Instance() {
    static Engine::AudioManager instance =AudioManager();
    return instance;
}

void Engine::AudioManager::Initialize() {
    audioDevice_=std::make_shared<RAudioDevice>();
}

void Engine::AudioManager::Shutdown() {
    audioDevice_->Close();
}

void Engine::AudioManager::LoadSound(const std::string &name, const std::string &path) {

}

void Engine::AudioManager::PlaySound(const std::string &name) {
}

void Engine::AudioManager::StopSound(const std::string &name) {
}

void Engine::AudioManager::LoadMusic(const std::string &path) {
}

void Engine::AudioManager::PlayMusic() {
}

void Engine::AudioManager::StopMusic() {
}

void Engine::AudioManager::UpdateMusic() {
}

void Engine::AudioManager::SetMasterVolume(float vol) {
}

void Engine::AudioManager::SetMusicVolume(float vol) {
}

void Engine::AudioManager::SetSFXVolume(float vol) {
}

void Engine::AudioManager::ToggleMute() {
}

Engine::AudioManager::AudioManager() {
}

Engine::AudioManager::~AudioManager() {
}

void Engine::AudioManager::UpdateAllVolumes() {
}
