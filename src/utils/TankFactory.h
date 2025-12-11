#pragma once
#include <SFML/Graphics.hpp>
#include "../entities/TankType.h"
#include <memory>
#include <unordered_map>
#include <string>
#include <vector>
#include <random>

class Tank;
class AudioManager;

class TankFactory {
public:
	// Иерархия улучшений
	static const std::unordered_map<TankType, std::vector<TankType>> upgradeTree;
	static const std::unordered_map<TankType, std::string> tankNames;
	static const std::unordered_map<TankType, int> requiredLevels;

	// Создание нового танка
	static std::unique_ptr<Tank> createTank(
		TankType type,
		sf::Vector2f pos,
		bool isPlayer,
		std::mt19937& rng,
		AudioManager& audioManager,
		int level = 1,
		float xp = 0.0f
	);

	// Улучшение существующего танка
	static std::unique_ptr<Tank> upgradeTank(
		Tank* oldTank,
		TankType newType,
		std::mt19937& rng,
		AudioManager& audioManager
	);

	// Получение доступных улучшений для типа танка
	static std::vector<TankType> getAvailableUpgrades(TankType currentType);

	// Проверка, доступно ли улучшение на текущем уровне
	static bool isUpgradeAvailable(TankType currentType, int currentLevel);

	// Получение имени танка
	static std::string getTankName(TankType type);

	// Получение типа танка по имени
	static TankType getTankTypeByName(const std::string& name);

	// Случайное улучшение для ботов
	static TankType getRandomUpgrade(TankType currentType, std::mt19937& rng);

	// Получение следующего типа в ветке (если только один вариант)
	static TankType getNextInBranch(TankType currentType);
};