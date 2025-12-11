#include <random>
#include "MasterSniperTank.h"
#include "Bullet.h"
#include "../managers/Config.h"

MasterSniperTank::MasterSniperTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: SniperTank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики мастера-снайпера
	maxHealth = 85.0f;
	moveSpeed = Config::BASE_MOVE_SPEED * 0.85f;
	fireRate = 1.0f;   // Быстрее, чем у обычного снайпера
	damage = 35.0f;
	bulletSpeedMultiplier = 1.6f;
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(0, 150, 255, 255) : sf::Color(255, 100, 100, 255));
	barrel.setFillColor(sf::Color(255, 255, 0, 255));
}

void MasterSniperTank::shoot(std::vector<std::unique_ptr<Bullet>>& bullets) {
	// Выстрел двумя пулями с небольшим разбросом
	float baseAngle = barrel.getRotation().asRadians();

	for (int i = -1; i <= 1; i += 2) {
		float angle = baseAngle + (i * 0.1f); // Небольшой разброс

		sf::Vector2f direction = sf::Vector2f(std::cos(angle), std::sin(angle));
		Bullet* bullet = nullptr;

		for (auto& b : bullets) {
			if (!b->isActive()) {
				bullet = b.get();
				break;
			}
		}

		if (!bullet) {
			bullet = bullets.emplace_back(std::make_unique<Bullet>(
				barrel.getPosition(), direction, this, damage
			)).get();
		}

		bullet->activate(barrel.getPosition(), direction * bulletSpeedMultiplier, this, damage);
	}

	if (audioManager.getSound()) audioManager.playSound("shoot");
}