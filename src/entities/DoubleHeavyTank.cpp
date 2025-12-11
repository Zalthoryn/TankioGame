#include "DoubleHeavyTank.h"
#include "Bullet.h"
#include <random>
#include "../managers/Config.h"

DoubleHeavyTank::DoubleHeavyTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: HeavyTank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики двойного тяжелого танка
	maxHealth = 250.0f;
	moveSpeed = Config::BASE_MOVE_SPEED * 0.5f; // Очень медленный
	fireRate = 1.5f;
	damage = 35.0f;
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(100, 100, 100, 255) : sf::Color(80, 80, 80, 255));
	body.setRadius(Config::TANK_RADIUS * 1.5f);
	body.setOrigin(sf::Vector2f(Config::TANK_RADIUS * 1.5f, Config::TANK_RADIUS * 1.5f));
}

void DoubleHeavyTank::shoot(std::vector<std::unique_ptr<Bullet>>& bullets) {
	// Двойной выстрел
	for (int i = 0; i < 2; i++) {
		float offset = (i == 0) ? -0.2f : 0.2f;
		sf::Vector2f offsetPos = barrel.getPosition() +
			sf::Vector2f(std::cos(barrel.getRotation().asRadians() + 1.57f) * offset * 20,
				std::sin(barrel.getRotation().asRadians() + 1.57f) * offset * 20);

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
				offsetPos, direction, this, damage
			)).get();
		}

		bullet->activate(offsetPos, direction, this, damage);
	}

	if (audioManager.getSound()) audioManager.playSound("shoot");
}