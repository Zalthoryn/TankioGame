#include "HeavySniperTank.h"
#include "Bullet.h"
#include <random>
#include "../managers/Config.h"

HeavySniperTank::HeavySniperTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: SniperTank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики тяжелого снайпера
	maxHealth = 120.0f;
	moveSpeed = Config::BASE_MOVE_SPEED * 0.7f;
	fireRate = 1.8f;   // Еще медленнее
	damage = 70.0f;    // Еще выше урон
	bulletSpeedMultiplier = 1.5f;
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(50, 50, 200, 255) : sf::Color(150, 50, 50, 255));
	body.setRadius(Config::TANK_RADIUS * 1.2f);
	body.setOrigin(sf::Vector2f(Config::TANK_RADIUS * 1.2f, Config::TANK_RADIUS * 1.2f));

	barrel.setFillColor(sf::Color(0, 255, 255, 255));
	barrel.setSize(sf::Vector2f(Config::BARREL_LENGTH * 1.8f, Config::BARREL_WIDTH * 1.0f));
}