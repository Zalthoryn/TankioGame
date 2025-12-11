#include "SniperTank.h"
#include "Bullet.h"
#include <random>
#include "../managers/Config.h"

SniperTank::SniperTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: Tank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики снайпера
	maxHealth = 75.0f;
	moveSpeed = Config::BASE_MOVE_SPEED * 0.9f;
	fireRate = 1.5f;  // Медленная перезарядка
	damage = 50.0f;   // Высокий урон
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(0, 100, 200, 255) : sf::Color(200, 50, 50, 255));
	barrel.setFillColor(sf::Color::Cyan);
	barrel.setSize(sf::Vector2f(Config::BARREL_LENGTH * 1.5f, Config::BARREL_WIDTH * 0.8f));
}

void SniperTank::shoot(std::vector<std::unique_ptr<Bullet>>& bullets) {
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

	// Снайперские пули быстрее
	bullet->activate(barrel.getPosition(), direction * bulletSpeedMultiplier, this, damage);

	if (audioManager.getSound()) audioManager.playSound("shoot");
}