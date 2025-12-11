#include "SaveManager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

SaveManager::SaveManager() {
	// Устанавливаем стандартные привязки клавиш
	settings.keyBindings["move_up"] = 22;    // W
	settings.keyBindings["move_down"] = 18;  // S
	settings.keyBindings["move_left"] = 0;   // A
	settings.keyBindings["move_right"] = 3;  // D
	settings.keyBindings["shoot"] = 57;      // Space
	settings.keyBindings["ability"] = 36;    // LShift
	settings.keyBindings["pause"] = 58;      // Escape

	loadSettings();
}

void SaveManager::setSettings(const GameSettings& newSettings) {
	settings = newSettings;
}

bool SaveManager::saveSettings(const std::string& filename) {
	std::ofstream file(filename);
	if (!file.is_open()) {
		return false;
	}

	file << serializeSettings();
	return true;
}

bool SaveManager::loadSettings(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open()) {
		return false;
	}

	std::stringstream buffer;
	buffer << file.rdbuf();

	return deserializeSettings(buffer.str());
}

void SaveManager::setKeyBinding(const std::string& action, int key) {
	settings.keyBindings[action] = key;
}

int SaveManager::getKeyBinding(const std::string& action, int defaultValue) const {
	auto it = settings.keyBindings.find(action);
	if (it != settings.keyBindings.end()) {
		return it->second;
	}
	return defaultValue;
}

void SaveManager::toggleFullscreen() {
	settings.fullscreen = !settings.fullscreen;
}

void SaveManager::setResolution(int width, int height) {
	settings.windowWidth = width;
	settings.windowHeight = height;
}

void SaveManager::setVolume(float volume) {
	settings.masterVolume = std::clamp(volume, 0.0f, 100.0f);
}

bool SaveManager::saveGameProgress(const std::string& slot,
	const std::string& tankType,
	int level,
	float xp,
	const std::vector<std::string>& inventory) {
	std::string filename = "save_" + slot + ".dat";
	std::ofstream file(filename);
	if (!file.is_open()) {
		return false;
	}

	file << tankType << std::endl;
	file << level << std::endl;
	file << xp << std::endl;

	for (const auto& item : inventory) {
		file << item << std::endl;
	}

	return true;
}

bool SaveManager::loadGameProgress(const std::string& slot,
	std::string& tankType,
	int& level,
	float& xp,
	std::vector<std::string>& inventory) {
	std::string filename = "save_" + slot + ".dat";
	std::ifstream file(filename);
	if (!file.is_open()) {
		return false;
	}

	inventory.clear();

	std::string line;
	int lineNum = 0;
	while (std::getline(file, line)) {
		if (lineNum == 0) tankType = line;
		else if (lineNum == 1) level = std::stoi(line);
		else if (lineNum == 2) xp = std::stof(line);
		else inventory.push_back(line);
		lineNum++;
	}

	return true;
}

std::string SaveManager::serializeSettings() const {
	std::stringstream ss;

	// Видео
	ss << "[Video]" << std::endl;
	ss << "width=" << settings.windowWidth << std::endl;
	ss << "height=" << settings.windowHeight << std::endl;
	ss << "fullscreen=" << (settings.fullscreen ? "true" : "false") << std::endl;
	ss << "fps=" << settings.maxFPS << std::endl;
	ss << std::endl;

	// Аудио
	ss << "[Audio]" << std::endl;
	ss << "master_volume=" << settings.masterVolume << std::endl;
	ss << "music_volume=" << settings.musicVolume << std::endl;
	ss << "sfx_volume=" << settings.sfxVolume << std::endl;
	ss << "sound_enabled=" << (settings.soundEnabled ? "true" : "false") << std::endl;
	ss << std::endl;

	// Геймплей
	ss << "[Gameplay]" << std::endl;
	ss << "mouse_sensitivity=" << settings.mouseSensitivity << std::endl;
	ss << "show_fps=" << (settings.showFPS ? "true" : "false") << std::endl;
	ss << "show_damage=" << (settings.showDamageNumbers ? "true" : "false") << std::endl;
	ss << std::endl;

	// Прогресс
	ss << "[Progress]" << std::endl;
	ss << "last_tank=" << settings.lastTankType << std::endl;
	ss << "last_level=" << settings.lastLevel << std::endl;
	ss << "last_xp=" << settings.lastXP << std::endl;
	ss << std::endl;

	// Управление
	ss << "[Controls]" << std::endl;
	ss << serializeKeyBindings();

	return ss.str();
}

bool SaveManager::deserializeSettings(const std::string& data) {
	std::stringstream ss(data);
	std::string line;
	std::string section;

	while (std::getline(ss, line)) {
		// Пропускаем пустые строки
		if (line.empty()) continue;

		// Определяем секцию
		if (line[0] == '[' && line.back() == ']') {
			section = line.substr(1, line.length() - 2);
			continue;
		}

		// Парсим ключ-значение
		size_t eqPos = line.find('=');
		if (eqPos == std::string::npos) continue;

		std::string key = line.substr(0, eqPos);
		std::string value = line.substr(eqPos + 1);

		if (section == "Video") {
			if (key == "width") settings.windowWidth = std::stoi(value);
			else if (key == "height") settings.windowHeight = std::stoi(value);
			else if (key == "fullscreen") settings.fullscreen = (value == "true");
			else if (key == "fps") settings.maxFPS = std::stoi(value);
		}
		else if (section == "Audio") {
			if (key == "master_volume") settings.masterVolume = std::stof(value);
			else if (key == "music_volume") settings.musicVolume = std::stof(value);
			else if (key == "sfx_volume") settings.sfxVolume = std::stof(value);
			else if (key == "sound_enabled") settings.soundEnabled = (value == "true");
		}
		else if (section == "Gameplay") {
			if (key == "mouse_sensitivity") settings.mouseSensitivity = std::stof(value);
			else if (key == "show_fps") settings.showFPS = (value == "true");
			else if (key == "show_damage") settings.showDamageNumbers = (value == "true");
		}
		else if (section == "Progress") {
			if (key == "last_tank") settings.lastTankType = value;
			else if (key == "last_level") settings.lastLevel = std::stoi(value);
			else if (key == "last_xp") settings.lastXP = std::stof(value);
		}
		else if (section == "Controls") {
			deserializeKeyBindings(line);
		}
	}

	return true;
}

std::string SaveManager::serializeKeyBindings() const {
	std::stringstream ss;
	for (const auto& [action, key] : settings.keyBindings) {
		ss << action << "=" << key << std::endl;
	}
	return ss.str();
}

bool SaveManager::deserializeKeyBindings(const std::string& data) {
	size_t eqPos = data.find('=');
	if (eqPos == std::string::npos) return false;

	std::string action = data.substr(0, eqPos);
	int key = std::stoi(data.substr(eqPos + 1));

	settings.keyBindings[action] = key;
	return true;
}