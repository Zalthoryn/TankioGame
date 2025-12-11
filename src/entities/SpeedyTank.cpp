#include "SpeedyTank.h"
#include <cmath>
#include <random>
#include <algorithm>
#include "../managers/Config.h"
#include "Bullet.h"  // Добавляем

SpeedyTank::SpeedyTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: Tank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики скоростного танка
	maxHealth = 1000.0f; // 70
	moveSpeed = Config::BASE_MOVE_SPEED * 4.0f; // 1.8
	fireRate = 0.6f;
	damage = 20.0f;
	evasionChance = 0.15f;
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(0, 200, 100, 255) : sf::Color(200, 100, 50, 255));
	body.setRadius(Config::TANK_RADIUS * 0.8f);
	body.setOrigin(sf::Vector2f(Config::TANK_RADIUS * 0.8f, Config::TANK_RADIUS * 0.8f));

	barrel.setFillColor(sf::Color::White);
	barrel.setSize(sf::Vector2f(Config::BARREL_LENGTH * 0.8f, Config::BARREL_WIDTH * 0.6f));
}

float SpeedyTank::getEvasionChance() const {
	// Базовый шанс от родительского класса
	float baseChance = Tank::getEvasionChance();

	// SpeedyTank имеет дополнительный шанс уклонения
	return std::min(baseChance + evasionChance, 1.0f);
}

void SpeedyTank::update(float deltaTime, sf::Vector2f mousePos,
	std::vector<std::unique_ptr<Bullet>>& bullets,
	const Map& map,
	std::vector<std::unique_ptr<Tank>>& others_bots,
	Tank* player) {

	dodgeCooldown -= deltaTime;

	// Дополнительное уклонение для SpeedyTank (уклонение в сторону)
	if (dodgeCooldown <= 0) {
		for (const auto& bulletPtr : bullets) {
			Bullet* bullet = bulletPtr.get();
			if (bullet->isActive() && bullet->getOwner() != this) {
				sf::Vector2f toBullet = bullet->getPosition() - position;
				float dist = std::hypot(toBullet.x, toBullet.y);

				// Используем расстояние, зависящее от радиуса танка
				float evasionDistance = 150.0f * (getRadius() / Config::TANK_RADIUS);

				if (dist < evasionDistance) {
					// Используем шанс уклонения с учетом сложности
					std::uniform_real_distribution<float> chanceDist(0.0f, 1.0f);
					if (chanceDist(rng) < getEvasionChance()) {
						// Уклонение в сторону
						sf::Vector2f dodgeDir(-toBullet.y, toBullet.x);
						float length = std::hypot(dodgeDir.x, dodgeDir.y);
						if (length > 0.001f) {
							dodgeDir /= length;
						}

						// Для высокого уровня сложности - более быстрое уклонение
						float dodgeSpeed = (getDifficulty() == Difficulty::Hard) ?
							moveSpeed * 2.5f : moveSpeed * 2.0f;

						velocity += dodgeDir * dodgeSpeed;
						dodgeCooldown = 1.0f;
						break;
					}
				}
			}
		}
	}

	Tank::update(deltaTime, mousePos, bullets, map, others_bots, player);
}