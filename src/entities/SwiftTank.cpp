#include <random>
#include "SwiftTank.h"
#include "../managers/Config.h"

SwiftTank::SwiftTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: SpeedyTank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики быстрого танка
	maxHealth = 60.0f;
	moveSpeed = Config::BASE_MOVE_SPEED * 2.2f;
	fireRate = 0.4f;
	damage = 15.0f;
	evasionChance = 0.25f; // Наследует от SpeedyTank
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(100, 255, 100, 255) : sf::Color(255, 150, 100, 255));
	evasionChance = 0.5f; // Используем защищенное поле
}