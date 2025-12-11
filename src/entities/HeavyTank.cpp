#include "HeavyTank.h"
#include "Bullet.h"
#include <random>
#include "../managers/Config.h"

HeavyTank::HeavyTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: Tank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики двойного тяжелого танка
	maxHealth = 200.0f;
	moveSpeed = Config::BASE_MOVE_SPEED * 0.6f; // Очень медленный
	fireRate = 1.2f;
	damage = 40.0f;
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(100, 100, 100, 255) : sf::Color(80, 80, 80, 255));
	body.setRadius(Config::TANK_RADIUS * 1.2f);
	body.setOrigin(sf::Vector2f(Config::TANK_RADIUS * 1.2f, Config::TANK_RADIUS * 1.2f));
}