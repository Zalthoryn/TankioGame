#include "BasicTank.h"
#include <cmath>
#include <random>
#include "../managers/Config.h"

BasicTank::BasicTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
	AudioManager& audioManager, int level, float xp)
	: Tank(pos, isPlayer, rng, audioManager, level, xp) {

	// Характеристики обычного танка
	maxHealth = 100.0f;
	moveSpeed = Config::BASE_MOVE_SPEED * 1.0f;
	fireRate = 0.8f;
	damage = 25.0f;
	setHp(maxHealth);

	// Внешний вид
	body.setFillColor(isPlayer ? sf::Color(0, 200, 100, 255) : sf::Color(200, 100, 50, 255));
	body.setRadius(Config::TANK_RADIUS * 0.6f);
	body.setOrigin(sf::Vector2f(Config::TANK_RADIUS * 0.6f, Config::TANK_RADIUS * 0.6f));

	barrel.setFillColor(sf::Color::White);
	barrel.setSize(sf::Vector2f(Config::BARREL_LENGTH * 0.8f, Config::BARREL_WIDTH * 0.6f));
}

//void BasicTank::update(float deltaTime, sf::Vector2f mousePos,
//	std::vector<std::unique_ptr<Bullet>>& bullets,
//	const Map& map,
//	std::vector<std::unique_ptr<Tank>>& others_bots,
//	Tank* player) {
//
//	dodgeCooldown -= deltaTime;
//
//	// Уклонение от пуль для скоростного танка
//	if (dodgeCooldown <= 0) {
//		for (const auto& bullet : bullets) {
//			if (bullet->isActive() && bullet->getOwner() != this) {
//				sf::Vector2f toBullet = bullet->getPosition() - position;
//				float dist = std::hypot(toBullet.x, toBullet.y);
//
//				if (dist < 150.0f) { // Близкая пуля
//					std::uniform_real_distribution<float> chanceDist(0.0f, 1.0f);
//					if (chanceDist(rng) < evasionChance) {
//						// Резкое уклонение
//						sf::Vector2f dodgeDir(-toBullet.y, toBullet.x); // Перпендикулярно
//						dodgeDir /= std::hypot(dodgeDir.x, dodgeDir.y);
//						velocity += dodgeDir * moveSpeed * 2.0f;
//						dodgeCooldown = 1.0f; // КД на уклонение
//						break;
//					}
//				}
//			}
//		}
//	}
//
//	// Вызываем родительский update
//	Tank::update(deltaTime, mousePos, bullets, map, others_bots, player);
//}