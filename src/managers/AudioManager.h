#pragma once
#include <SFML/Audio.hpp>
#include <unordered_map>
#include <memory>
#include <string>

class AudioManager {
public:
	AudioManager();
	void loadSound(const std::string& name, const std::string& file);
	void playSound(const std::string& name);
	void setSound(bool enabled) { soundOn = enabled; }
	bool getSound() { return soundOn; }

	void loadMusic(const std::string& file);
	void playMusic(bool loop = true);
	void stopMusic();
	void pauseMusic();
	void setMusicVolume(float volume);
	float getMusicVolume() const { return musicVolume; }
	void setMusicEnabled(bool enabled) { musicEnabled = enabled; }
	bool isMusicEnabled() const { return musicEnabled; }
private:
	std::unordered_map<std::string, sf::SoundBuffer> soundBuffers;
	std::unordered_map<std::string, std::unique_ptr<sf::Sound>> sounds;
	bool soundOn = true;

	sf::Music music;
	bool musicEnabled = true;
	float musicVolume = 100.0f;
};