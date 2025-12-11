#pragma once
#include <random>
#include "Tank.h"

class SpeedyTank : public Tank {
public:
	SpeedyTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
		AudioManager& audioManager, int level = 1, float xp = 0.0f);

	void update(float deltaTime, sf::Vector2f mousePos,
		std::vector<std::unique_ptr<Bullet>>& bullets,
		const Map& map,
		std::vector<std::unique_ptr<Tank>>& others_bots,
		Tank* player = nullptr) override;

	TankType getType() const override { return TankType::Speedy; }

protected:
	float getEvasionChance() const;

	float evasionChance;
	float dodgeCooldown = 0.0f;
};