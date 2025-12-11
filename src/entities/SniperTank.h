#pragma once
#include <random>
#include "Tank.h"

class SniperTank : public Tank {
public:
	SniperTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
		AudioManager& audioManager, int level = 1, float xp = 0.0f);

	void shoot(std::vector<std::unique_ptr<Bullet>>& bullets) override;
	TankType getType() const override { return TankType::Sniper; }

protected:
	float bulletSpeedMultiplier = 2.0f;
	float visionRange = 600.0f;
};