#pragma once
#include "../core/GameObject.h"
#include "../managers/AudioManager.h"
#include "TankType.h"  // Добавляем
#include <memory>
#include <vector>
#include <random>
#include <algorithm>
#include <SFML/System/Angle.hpp>

class Bullet;
class Map;

class Tank : public GameObject {
public:
	Tank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
		AudioManager& audioManager, int level = 1, float xp = 0.0f);

	virtual void update(float deltaTime, sf::Vector2f mousePos,
		std::vector<std::unique_ptr<Bullet>>& bullets,
		const Map& map,
		std::vector<std::unique_ptr<Tank>>& others_bots,
		Tank* player = nullptr);

	void render(sf::RenderWindow& window) override;
	virtual void shoot(std::vector<std::unique_ptr<Bullet>>& bullets);
	bool takeDamage(float damage);
	bool isAlive() const { return hp > 0; }
	sf::Rect<float> getBounds() const { return body.getGlobalBounds(); }
	sf::Vector2f getPosition() const { return position; }

	// Система прокачки
	void addXp(float amount);
	int getLevel() const { return level; }
	float getXp() const { return xp; }
	void setHp(float value) { hp = value; }
	sf::Vector2f tryMove(const Map& map, float deltaTime);

	bool needsUpgrade() const {
		return isUpgradeLevel(level) && !upgradeSelected;
	}
	float getHp() const { return hp; }
	float getMaxHealth() const { return maxHealth; }

	// Виртуальный метод для получения типа танка
	virtual TankType getType() const { return TankType::Basic; }

	bool isItPlayer() const { return isPlayer; }

	std::vector<sf::Vector2f> patrolPath;
	std::vector<sf::Vector2f> fullPatrolPath;

	// Система сложности
	enum class Difficulty { Easy = 1, Medium = 2, Hard = 3 };
	void setDifficulty(Difficulty diff) { difficulty = diff; }
	Difficulty getDifficulty() const { return difficulty; }

	// Получение шанса уклонения в зависимости от сложности и типа танка
	virtual float getEvasionChance() const;

	void setUpgradeSelected(bool selected) { upgradeSelected = selected; }
	bool getUpgradeSelected() const { return upgradeSelected; }

	float getRadius() const { return body.getRadius(); }

protected:
	float dodgeCooldown = 0.0f;
	float evadeCooldown = 0.0f;

	std::mt19937& rng;

	Difficulty difficulty = Difficulty::Medium;

	// Метод для уклонения с учетом сложности
	bool tryEvade(const std::vector<std::unique_ptr<Bullet>>& bullets);

	sf::CircleShape body;
	sf::RectangleShape barrel;
	bool isPlayer;
	float fireRate;
	float maxHealth;
	float moveSpeed;
	float damage;

	AudioManager& audioManager;

	// Для ИИ ботов
	enum class BotState { Patrol, Attack, Evade };
	BotState botState = BotState::Patrol;
	sf::Vector2f patrolTarget;

	float reassessTimer = 0.0f;
	float nextReassess = 1.0f;
	float hp;
	float fireCooldown = 0.0f;

private:
	int level;
	float xp;
	float getXpForNextLevel() const { return std::min(level * 100.0f, 600.0f); }

	bool upgradeSelected = false;
	bool isUpgradeLevel(int lvl) const {
		return lvl % 5 == 0 && !upgradeSelected;
	}

	float pathRecalcTimer = 0.0f;
	const float PATH_RECALC_COOLDOWN = 2.0f; // Пересчет пути не чаще чем раз в 2 секунды
	sf::Vector2f lastPatrolTarget;

	void followPath(float deltaTime);
	bool calculatePathToTarget(const sf::Vector2f& target, const Map& map);
	void updatePatrolTarget(const Map& map, std::mt19937& rng);
	void handleAttack(Tank* target, std::vector<std::unique_ptr<Bullet>>& bullets, const Map& map);
	Tank* findTarget(Tank* player, const std::vector<std::unique_ptr<Tank>>& others_bots, const Map& map, float visionRadius);
};