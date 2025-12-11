#pragma once
#include <string>
#include <unordered_map>
#include <vector>

struct GameSettings {
	// Видео
	int windowWidth = 1920;
	int windowHeight = 1080;
	bool fullscreen = false;
	int maxFPS = 60;

	// Аудио
	float masterVolume = 100.0f;
	bool musicEnabled = true;  // Добавить
	float musicVolume = 80.0f;
	float sfxVolume = 100.0f;
	bool soundEnabled = true;

	// Геймплей
	float mouseSensitivity = 1.0f;
	bool showFPS = false;
	bool showDamageNumbers = true;

	// Управление
	std::unordered_map<std::string, int> keyBindings;

	// Сохраненный прогресс
	std::string lastTankType = "basic";
	int lastLevel = 1;
	float lastXP = 0.0f;
};

class SaveManager {
public:
	SaveManager();

	// Работа с настройками
	GameSettings& getSettings() { return settings; }
	const GameSettings& getSettings() const { return settings; }
	void setSettings(const GameSettings& newSettings);

	// Сохранение/загрузка
	bool saveSettings(const std::string& filename = "settings.cfg");
	bool loadSettings(const std::string& filename = "settings.cfg");

	// Управление ключами
	void setKeyBinding(const std::string& action, int key);
	int getKeyBinding(const std::string& action, int defaultValue = -1) const;

	// Быстрые настройки
	void toggleFullscreen();
	void setResolution(int width, int height);
	void setVolume(float volume);

	// Сохранение прогресса игры
	bool saveGameProgress(const std::string& slot,
		const std::string& tankType,
		int level,
		float xp,
		const std::vector<std::string>& inventory);
	bool loadGameProgress(const std::string& slot,
		std::string& tankType,
		int& level,
		float& xp,
		std::vector<std::string>& inventory);

private:
	GameSettings settings;

	// Вспомогательные методы
	std::string serializeSettings() const;
	bool deserializeSettings(const std::string& data);
	std::string serializeKeyBindings() const;
	bool deserializeKeyBindings(const std::string& data);
};