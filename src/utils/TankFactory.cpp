#include <random>
#include "TankFactory.h"
#include "../entities/Tank.h"
#include "../entities/BasicTank.h"
#include "../entities/SniperTank.h"
#include "../entities/HeavyTank.h"
#include "../entities/SpeedyTank.h"
#include "../entities/HeavySniperTank.h"
#include "../entities/MasterSniperTank.h"
#include "../entities/DoubleHeavyTank.h"
#include "../entities/SwiftTank.h"
#include "../entities/EliteSniperTank.h"

// Иерархия улучшений
const std::unordered_map<TankType, std::vector<TankType>> TankFactory::upgradeTree = {
	{TankType::Basic,    {TankType::Sniper, TankType::Heavy, TankType::Speedy}},
	{TankType::Sniper,   {TankType::HeavySniper, TankType::MasterSniper}},
	{TankType::Heavy,    {TankType::HeavySniper, TankType::DoubleHeavy}},
	{TankType::Speedy,   {TankType::Swift}},
	{TankType::HeavySniper,  {TankType::EliteSniper}},
	{TankType::MasterSniper, {TankType::EliteSniper}},
	{TankType::DoubleHeavy,  {}},
	{TankType::Swift,        {}},
	{TankType::EliteSniper,  {}}
};

// Имена танков для отображения
const std::unordered_map<TankType, std::string> TankFactory::tankNames = {
	//{TankType::Basic,        "Рядовой"},
	//{TankType::Sniper,       "Снайпер"},
	//{TankType::Heavy,        "Броневик"},
	//{TankType::Speedy,       "Быстряк"},
	//{TankType::HeavySniper,  "Полевой снайпер"},
	//{TankType::MasterSniper, "Профи снайпер"},
	//{TankType::DoubleHeavy,  "Бульдозер"},
	//{TankType::Swift,        "Борзый"},
	//{TankType::EliteSniper,  "Элитный стрелок"}
	{TankType::Basic,        "Grunt"},
	{TankType::Sniper,       "Sniper"},
	{TankType::Heavy,        "Heavy"},
	{TankType::Speedy,       "Speedster"},
	{TankType::HeavySniper,  "Marksman"},
	{TankType::MasterSniper, "Master Sniper"},
	{TankType::DoubleHeavy,  "Bulldozer"},
	{TankType::Swift,        "Dasher"},
	{TankType::EliteSniper,  "Elite Sniper"}
};

// Требуемые уровни для каждого типа
const std::unordered_map<TankType, int> TankFactory::requiredLevels = {
	{TankType::Basic,        1},
	{TankType::Sniper,       5},
	{TankType::Heavy,        5},
	{TankType::Speedy,       5},
	{TankType::HeavySniper,  10},
	{TankType::MasterSniper, 10},
	{TankType::DoubleHeavy,  10},
	{TankType::Swift,        10},
	{TankType::EliteSniper,  15}
};

std::unique_ptr<Tank> TankFactory::createTank(
	TankType type,
	sf::Vector2f pos,
	bool isPlayer,
	std::mt19937& rng,
	AudioManager& audioManager,
	int level,
	float xp
) {
	switch (type) {
	case TankType::Basic:
		return std::make_unique<BasicTank>(pos, isPlayer, rng, audioManager, level, xp);
	case TankType::Sniper:
		return std::make_unique<SniperTank>(pos, isPlayer, rng, audioManager, level, xp);
	case TankType::Heavy:
		return std::make_unique<HeavyTank>(pos, isPlayer, rng, audioManager, level, xp);
	case TankType::Speedy:
		return std::make_unique<SpeedyTank>(pos, isPlayer, rng, audioManager, level, xp);
	case TankType::HeavySniper:
		return std::make_unique<HeavySniperTank>(pos, isPlayer, rng, audioManager, level, xp);
	case TankType::MasterSniper:
		return std::make_unique<MasterSniperTank>(pos, isPlayer, rng, audioManager, level, xp);
	case TankType::DoubleHeavy:
		return std::make_unique<DoubleHeavyTank>(pos, isPlayer, rng, audioManager, level, xp);
	case TankType::Swift:
		return std::make_unique<SwiftTank>(pos, isPlayer, rng, audioManager, level, xp);
	case TankType::EliteSniper:
		return std::make_unique<EliteSniperTank>(pos, isPlayer, rng, audioManager, level, xp);
	default:
		return std::make_unique<BasicTank>(pos, isPlayer, rng, audioManager, level, xp);
	}
}

std::unique_ptr<Tank> TankFactory::upgradeTank(
	Tank* oldTank,
	TankType newType,
	std::mt19937& rng,
	AudioManager& audioManager
) {
	// Сохраняем состояние старого танка
	sf::Vector2f pos = oldTank->getPosition();
	int level = oldTank->getLevel();
	float xp = oldTank->getXp();
	bool isPlayer = oldTank->isItPlayer();

	// Создаем новый танк с сохраненным состоянием
	auto newTank = createTank(newType, pos, isPlayer, rng, audioManager, level, xp);

	// Сохраняем здоровье (пропорционально)
	float healthRatio = oldTank->getHp() / oldTank->getMaxHealth();
	newTank->setHp(newTank->getMaxHealth() * healthRatio);

	return newTank;
}

std::vector<TankType> TankFactory::getAvailableUpgrades(TankType currentType) {
	auto it = upgradeTree.find(currentType);
	if (it != upgradeTree.end()) {
		return it->second;
	}
	return {};
}

bool TankFactory::isUpgradeAvailable(TankType currentType, int currentLevel) {
	auto upgrades = getAvailableUpgrades(currentType);
	if (upgrades.empty()) {
		return false; // Нет доступных улучшений
	}

	// Проверяем, достигнут ли требуемый уровень для какого-либо улучшения
	for (auto upgrade : upgrades) {
		auto reqIt = requiredLevels.find(upgrade);
		if (reqIt != requiredLevels.end() && currentLevel >= reqIt->second) {
			return true;
		}
	}

	return false;
}

std::string TankFactory::getTankName(TankType type) {
	auto it = tankNames.find(type);
	if (it != tankNames.end()) {
		return it->second;
	}
	return "Неизвестный";
}

TankType TankFactory::getTankTypeByName(const std::string& name) {
	for (const auto& [type, typeName] : tankNames) {
		if (typeName == name) {
			return type;
		}
	}
	return TankType::Basic;
}

TankType TankFactory::getRandomUpgrade(TankType currentType, std::mt19937& rng) {
	auto upgrades = getAvailableUpgrades(currentType);
	if (upgrades.empty()) {
		return currentType; // Нет улучшений
	}

	std::uniform_int_distribution<size_t> dist(0, upgrades.size() - 1);
	return upgrades[dist(rng)];
}

TankType TankFactory::getNextInBranch(TankType currentType) {
	auto upgrades = getAvailableUpgrades(currentType);
	if (upgrades.size() == 1) {
		return upgrades[0];
	}
	return currentType; // Если несколько вариантов или нет улучшений
}