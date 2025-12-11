#pragma once
#include <string>
#include <unordered_map>
#include <chrono>
#include <vector>

struct GameStats {
	int totalKills = 0;
	int totalDeaths = 0;
	int gamesPlayed = 0;
	int wins = 0;
	int losses = 0;
	float totalPlayTime = 0.0f;
	int highestLevel = 0;
	int totalXP = 0;

	// Детальная статистика по сессии
	int sessionKills = 0;
	int sessionXP = 0;
	int sessionDeaths = 0;
	float sessionTime = 0.0f;

	// Статистика по типам танков
	std::unordered_map<std::string, int> tankKills;
	std::unordered_map<std::string, int> tankDeaths;
	std::unordered_map<std::string, float> tankPlayTime;
};

class StatsManager {
public:
	StatsManager();

	// Основные методы
	void addKill(const std::string& tankType = "default");
	void addDeath(const std::string& tankType = "default");
	void addXP(int amount);
	void addPlayTime(float deltaTime, const std::string& tankType = "default");
	void levelUp(int newLevel);
	void gameStarted();
	void gameEnded(bool won);

	// Сессионные методы
	void startSession();
	void endSession();
	void resetSession();

	// Получение статистики
	const GameStats& getStats() const { return stats; }
	GameStats getSessionStats() const;

	// Сохранение/загрузка
	bool saveToFile(const std::string& filename = "stats.dat");
	bool loadFromFile(const std::string& filename = "stats.dat");

	// Получение строк для отображения
	std::vector<std::string> getStatsDisplay() const;
	std::vector<std::string> getSessionStatsDisplay() const;

private:
	GameStats stats;
	std::chrono::time_point<std::chrono::steady_clock> sessionStartTime;
	bool sessionActive = false;

	void ensureTankTypeExists(const std::string& tankType);
};