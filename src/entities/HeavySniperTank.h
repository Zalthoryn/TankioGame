#pragma once
#include <random>
#include "SniperTank.h"

class HeavySniperTank : public SniperTank {
public:
	HeavySniperTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
		AudioManager& audioManager, int level = 1, float xp = 0.0f);

	TankType getType() const override { return TankType::HeavySniper; }
protected:
	float bulletSpeedMultiplier;
};