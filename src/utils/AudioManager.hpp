#ifndef AUDIOMANAGER_HPP
#define AUDIOMANAGER_HPP

#include <fmod/fmod.hpp>
#include <string>

class AudioManager
{
public:
	AudioManager();
	~AudioManager();

	AudioManager(const AudioManager&) = delete;
	AudioManager& operator=(const AudioManager&) = delete;

	void update();

	void playMusic(const std::string& path);
	void stopMusic();

	void setVolume(float volume);




private:
	FMOD::System* system = nullptr;
	FMOD::Sound* music = nullptr;
	FMOD::Channel* channel = nullptr;

	float volume = 1.0f;
};

#endif