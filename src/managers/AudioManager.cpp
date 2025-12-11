#include "AudioManager.h"
#include <iostream>

AudioManager::AudioManager() {
	// Можно загрузить звуки сразу или вызывать loadSound отдельно
}

void AudioManager::loadSound(const std::string& name, const std::string& file) {
	if (!soundBuffers[name].loadFromFile(file)) {
		std::cerr << "Failed to load sound: " << file << std::endl;
		return;
	}
	sounds[name] = std::make_unique<sf::Sound>(soundBuffers[name]);
}

void AudioManager::playSound(const std::string& name) {
	if (soundOn && sounds.find(name) != sounds.end()) {
		sounds[name]->play();
	}
}

void AudioManager::loadMusic(const std::string& file) {
	if (!music.openFromFile(file)) {
		std::cerr << "Failed to load music: " << file << std::endl;
	}
}

void AudioManager::playMusic(bool loop) {
	if (musicEnabled) {
		music.setLooping(loop);
		music.setVolume(musicVolume);
		music.play();
	}
}

void AudioManager::stopMusic() {
	music.stop();
}

void AudioManager::pauseMusic() {
	music.pause();
}

void AudioManager::setMusicVolume(float volume) {
	musicVolume = std::clamp(volume, 0.0f, 100.0f);
	music.setVolume(musicVolume);
}