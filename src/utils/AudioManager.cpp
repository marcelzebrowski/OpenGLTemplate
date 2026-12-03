#include "utils/AudioManager.hpp"

AudioManager::AudioManager() {
	FMOD::System_Create(&system);
	system->init(100, FMOD_INIT_NORMAL, 0);

}

AudioManager::~AudioManager() {
	system->release();
}

void AudioManager::update() {
	system->update();
}

void AudioManager::playMusic(const std::string& path) {
	system->createSound(path.c_str(), FMOD_CREATESTREAM | FMOD_LOOP_NORMAL, nullptr, &music);
	system->playSound(music,nullptr, false,&channel);
}


void AudioManager::setVolume(float volume){
	channel->setVolume(volume);
}

void AudioManager::stopMusic(){
	if(channel != nullptr){
		channel->stop();
		channel = nullptr;
	}

	if(music != nullptr){
		music->release();
		music = nullptr;
	}
}

