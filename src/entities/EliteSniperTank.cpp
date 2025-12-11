#include "EliteSniperTank.h"
#include "Bullet.h"
#include <random>
#include "../managers/Config.h"

EliteSniperTank::EliteSniperTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: SniperTank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики элитного снайпера
	maxHealth = 90.0f;
	moveSpeed = Config::BASE_MOVE_SPEED * 0.85f;
	fireRate = 1.3f;   // Быстрая стрельба для снайпера
	damage = 70.0f;   // Максимальный урон
	bulletSpeedMultiplier = 2.0f;
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(0, 0, 255, 255) : sf::Color(255, 0, 0, 255));
	barrel.setFillColor(sf::Color(255, 0, 255, 255));
	bulletSpeedMultiplier = 3.0f; // Пули летят очень быстро
}

void EliteSniperTank::shoot(std::vector<std::unique_ptr<Bullet>>& bullets) {
	// Проникающие пули (пролетают сквозь врагов)
	sf::Vector2f direction = sf::Vector2f(
		std::cos(barrel.getRotation().asRadians()),
		std::sin(barrel.getRotation().asRadians())
	);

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

	// Устанавливаем время жизни больше для проникающих пуль
	bullet->activate(barrel.getPosition(), direction * bulletSpeedMultiplier, this, damage);
	bullet->setLifetime(4.0f); // Пули живут дольше

	if (audioManager.getSound()) audioManager.playSound("shoot");
}