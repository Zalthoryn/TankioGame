#include "StatsManager.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>

StatsManager::StatsManager() {
	 loadFromFile();
}

void StatsManager::addKill(const std::string& tankType) {
	stats.totalKills++;
	stats.sessionKills++;

	auto it = stats.tankKills.find(tankType);
	if (it != stats.tankKills.end()) {
		it->second++;
	}
	else {
		stats.tankKills[tankType] = 1;
	}
}

void StatsManager::addDeath(const std::string& tankType) {
	stats.totalDeaths++;
	stats.sessionDeaths++;

	auto it = stats.tankDeaths.find(tankType);
	if (it != stats.tankDeaths.end()) {
		it->second++;
	}
	else {
		stats.tankDeaths[tankType] = 1;
	}
}

void StatsManager::addXP(int amount) {
	stats.totalXP += amount;
	stats.sessionXP += amount;
}

void StatsManager::addPlayTime(float deltaTime, const std::string& tankType) {
	stats.totalPlayTime += deltaTime;
	stats.sessionTime += deltaTime;

	// Более безопасный вариант с find вместо operator[]
	auto it = stats.tankPlayTime.find(tankType);
	if (it != stats.tankPlayTime.end()) {
		it->second += deltaTime;
	}
	else {
		stats.tankPlayTime[tankType] = deltaTime;
	}
}

void StatsManager::levelUp(int newLevel) {
	if (newLevel > stats.highestLevel) {
		stats.highestLevel = newLevel;
	}
}

void StatsManager::gameStarted() {
	stats.gamesPlayed++;
}

void StatsManager::gameEnded(bool won) {
	if (won) {
		stats.wins++;
	}
	else {
		stats.losses++;
	}
}

void StatsManager::startSession() {
	sessionActive = true;
	sessionStartTime = std::chrono::steady_clock::now();
	resetSession();
}

void StatsManager::endSession() {
	if (sessionActive) {
		auto endTime = std::chrono::steady_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - sessionStartTime);
		stats.sessionTime = duration.count() / 1000.0f;
		sessionActive = false;
	}
}

void StatsManager::resetSession() {
	stats.sessionKills = 0;
	stats.sessionDeaths = 0;
	stats.sessionXP = 0;
	stats.sessionTime = 0.0f;
}

GameStats StatsManager::getSessionStats() const {
	GameStats sessionStats = stats;
	sessionStats.totalKills = stats.sessionKills;
	sessionStats.totalDeaths = stats.sessionDeaths;
	sessionStats.totalXP = stats.sessionXP;
	sessionStats.totalPlayTime = stats.sessionTime;
	return sessionStats;
}

bool StatsManager::saveToFile(const std::string& filename) {
	std::ofstream file(filename, std::ios::binary);
	if (!file.is_open()) {
		return false;
	}

	try {
		// Записываем простые поля
		file.write(reinterpret_cast<const char*>(&stats.totalKills), sizeof(int));
		file.write(reinterpret_cast<const char*>(&stats.totalDeaths), sizeof(int));
		file.write(reinterpret_cast<const char*>(&stats.gamesPlayed), sizeof(int));
		file.write(reinterpret_cast<const char*>(&stats.wins), sizeof(int));
		file.write(reinterpret_cast<const char*>(&stats.losses), sizeof(int));
		file.write(reinterpret_cast<const char*>(&stats.totalPlayTime), sizeof(float));
		file.write(reinterpret_cast<const char*>(&stats.highestLevel), sizeof(int));
		file.write(reinterpret_cast<const char*>(&stats.totalXP), sizeof(int));

		// Записываем tankKills
		size_t size = stats.tankKills.size();
		file.write(reinterpret_cast<const char*>(&size), sizeof(size_t));

		for (const auto& [tankType, kills] : stats.tankKills) {
			size_t typeSize = tankType.size();
			file.write(reinterpret_cast<const char*>(&typeSize), sizeof(size_t));
			file.write(tankType.c_str(), typeSize);
			file.write(reinterpret_cast<const char*>(&kills), sizeof(int));
		}

		// Записываем tankDeaths
		size = stats.tankDeaths.size();
		file.write(reinterpret_cast<const char*>(&size), sizeof(size_t));

		for (const auto& [tankType, deaths] : stats.tankDeaths) {
			size_t typeSize = tankType.size();
			file.write(reinterpret_cast<const char*>(&typeSize), sizeof(size_t));
			file.write(tankType.c_str(), typeSize);
			file.write(reinterpret_cast<const char*>(&deaths), sizeof(int));
		}

		// Записываем tankPlayTime
		size = stats.tankPlayTime.size();
		file.write(reinterpret_cast<const char*>(&size), sizeof(size_t));

		for (const auto& [tankType, playTime] : stats.tankPlayTime) {
			size_t typeSize = tankType.size();
			file.write(reinterpret_cast<const char*>(&typeSize), sizeof(size_t));
			file.write(tankType.c_str(), typeSize);
			file.write(reinterpret_cast<const char*>(&playTime), sizeof(int));
		}
	}
	catch (...) {
		return false;
	}

	return true;
}

bool StatsManager::loadFromFile(const std::string& filename) {
	std::ifstream file(filename, std::ios::binary);
	if (!file.is_open()) {
		return false;
	}

	try {
		// Читаем простые поля
		file.read(reinterpret_cast<char*>(&stats.totalKills), sizeof(int));
		file.read(reinterpret_cast<char*>(&stats.totalDeaths), sizeof(int));
		file.read(reinterpret_cast<char*>(&stats.gamesPlayed), sizeof(int));
		file.read(reinterpret_cast<char*>(&stats.wins), sizeof(int));
		file.read(reinterpret_cast<char*>(&stats.losses), sizeof(int));
		file.read(reinterpret_cast<char*>(&stats.totalPlayTime), sizeof(float));
		file.read(reinterpret_cast<char*>(&stats.highestLevel), sizeof(int));
		file.read(reinterpret_cast<char*>(&stats.totalXP), sizeof(int));

		// Читаем tankKills
		size_t size;
		file.read(reinterpret_cast<char*>(&size), sizeof(size_t));

		for (size_t i = 0; i < size; ++i) {
			size_t typeSize;
			file.read(reinterpret_cast<char*>(&typeSize), sizeof(size_t));

			std::string tankType(typeSize, '\0');
			file.read(&tankType[0], typeSize);

			int kills;
			file.read(reinterpret_cast<char*>(&kills), sizeof(int));

			stats.tankKills[tankType] = kills;
		}

		// Читаем tankDeaths
		size_t deathsSize; // Переименовали переменную
		file.read(reinterpret_cast<char*>(&deathsSize), sizeof(size_t));

		for (size_t i = 0; i < deathsSize; ++i) {
			size_t typeSize;
			file.read(reinterpret_cast<char*>(&typeSize), sizeof(size_t));

			std::string tankType(typeSize, '\0');
			file.read(&tankType[0], typeSize);

			int deaths;
			file.read(reinterpret_cast<char*>(&deaths), sizeof(int));

			stats.tankDeaths[tankType] = deaths;
		}

		// Читаем tankPlayTime
		size_t playTimeSize; // Переименовали переменную
		file.read(reinterpret_cast<char*>(&playTimeSize), sizeof(size_t));

		for (size_t i = 0; i < playTimeSize; ++i) {
			size_t typeSize;
			file.read(reinterpret_cast<char*>(&typeSize), sizeof(size_t));

			std::string tankType(typeSize, '\0');
			file.read(&tankType[0], typeSize);

			float playTime;
			file.read(reinterpret_cast<char*>(&playTime), sizeof(float));

			stats.tankPlayTime[tankType] = playTime;
		}

	}
	catch (...) {
		return false;
	}

	return true;
}

//bool StatsManager::saveToFile(const std::string& filename) {
//	std::ofstream file(filename);
//	if (!file.is_open()) {
//		return false;
//	}
//
//	// Записываем простые поля
//	file << stats.totalKills << "\n";
//	file << stats.totalDeaths << "\n";
//	file << stats.gamesPlayed << "\n";
//	file << stats.wins << "\n";
//	file << stats.losses << "\n";
//	file << stats.totalPlayTime << "\n";
//	file << stats.highestLevel << "\n";
//	file << stats.totalXP << "\n";
//	file << stats.sessionKills << "\n";
//	file << stats.sessionXP << "\n";
//	file << stats.sessionDeaths << "\n";
//	file << stats.sessionTime << "\n";
//
//	// Записываем tankKills
//	file << stats.tankKills.size() << "\n";
//	for (const auto& [tankType, kills] : stats.tankKills) {
//		file << tankType << "\n" << kills << "\n";
//	}
//
//	// Записываем tankDeaths
//	file << stats.tankDeaths.size() << "\n";
//	for (const auto& [tankType, deaths] : stats.tankDeaths) {
//		file << tankType << "\n" << deaths << "\n";
//	}
//
//	// Записываем tankPlayTime
//	file << stats.tankPlayTime.size() << "\n";
//	for (const auto& [tankType, playTime] : stats.tankPlayTime) {
//		file << tankType << "\n" << playTime << "\n";
//	}
//
//	return true;
//}
//
//bool StatsManager::loadFromFile(const std::string& filename) {
//	std::ifstream file(filename);
//	if (!file.is_open()) {
//		return false;
//	}
//
//	// Сбрасываем статистику
//	stats = GameStats();
//
//	// Читаем простые поля
//	file >> stats.totalKills;
//	file >> stats.totalDeaths;
//	file >> stats.gamesPlayed;
//	file >> stats.wins;
//	file >> stats.losses;
//	file >> stats.totalPlayTime;
//	file >> stats.highestLevel;
//	file >> stats.totalXP;
//	file >> stats.sessionKills;
//	file >> stats.sessionXP;
//	file >> stats.sessionDeaths;
//	file >> stats.sessionTime;
//
//	// Читаем tankKills
//	size_t tankKillsSize;
//	file >> tankKillsSize;
//	file.ignore(); // Пропускаем символ новой строки
//
//	for (size_t i = 0; i < tankKillsSize; ++i) {
//		std::string tankType;
//		int kills;
//		std::getline(file, tankType);
//		file >> kills;
//		file.ignore(); // Пропускаем символ новой строки
//		stats.tankKills[tankType] = kills;
//	}
//
//	// Читаем tankDeaths
//	size_t tankDeathsSize;
//	file >> tankDeathsSize;
//	file.ignore();
//
//	for (size_t i = 0; i < tankDeathsSize; ++i) {
//		std::string tankType;
//		int deaths;
//		std::getline(file, tankType);
//		file >> deaths;
//		file.ignore();
//		stats.tankDeaths[tankType] = deaths;
//	}
//
//	// Читаем tankPlayTime
//	size_t tankPlayTimeSize;
//	file >> tankPlayTimeSize;
//	file.ignore();
//
//	for (size_t i = 0; i < tankPlayTimeSize; ++i) {
//		std::string tankType;
//		float playTime;
//		std::getline(file, tankType);
//		file >> playTime;
//		file.ignore();
//		stats.tankPlayTime[tankType] = playTime;
//	}
//
//	return true;
//}


void StatsManager::ensureTankTypeExists(const std::string& tankType) {
	if (stats.tankKills.find(tankType) == stats.tankKills.end()) {
		stats.tankKills[tankType] = 0;
		stats.tankDeaths[tankType] = 0;
		stats.tankPlayTime[tankType] = 0.0f;
	}
}

std::vector<std::string> StatsManager::getStatsDisplay() const {
	std::vector<std::string> display;

	display.push_back("=== ОБЩАЯ СТАТИСТИКА ===");
	display.push_back("Игр сыграно: " + std::to_string(stats.gamesPlayed));
	display.push_back("Побед: " + std::to_string(stats.wins));
	display.push_back("Поражений: " + std::to_string(stats.losses));
	display.push_back("Убийств: " + std::to_string(stats.totalKills));
	display.push_back("Смертей: " + std::to_string(stats.totalDeaths));
	display.push_back("Всего XP: " + std::to_string(stats.totalXP));
	display.push_back("Макс. уровень: " + std::to_string(stats.highestLevel));

	int hours = static_cast<int>(stats.totalPlayTime) / 3600;
	int minutes = (static_cast<int>(stats.totalPlayTime) % 3600) / 60;
	int seconds = static_cast<int>(stats.totalPlayTime) % 60;
	display.push_back("Время игры: " + std::to_string(hours) + "ч " +
		std::to_string(minutes) + "м " +
		std::to_string(seconds) + "с");

	return display;
}

std::vector<std::string> StatsManager::getSessionStatsDisplay() const {
	std::vector<std::string> display;

	display.push_back("=== СТАТИСТИКА СЕССИИ ===");
	display.push_back("Убийств: " + std::to_string(stats.sessionKills));
	display.push_back("Смертей: " + std::to_string(stats.sessionDeaths));
	display.push_back("XP получено: " + std::to_string(stats.sessionXP));

	int minutes = static_cast<int>(stats.sessionTime) / 60;
	int seconds = static_cast<int>(stats.sessionTime) % 60;
	display.push_back("Время сессии: " + std::to_string(minutes) + "м " +
		std::to_string(seconds) + "с");

	if (stats.sessionKills > 0) {
		float kdRatio = static_cast<float>(stats.sessionKills) /
			std::max(1, stats.sessionDeaths);
		display.push_back("K/D Ratio: " + std::to_string(kdRatio));
	}

	return display;
}