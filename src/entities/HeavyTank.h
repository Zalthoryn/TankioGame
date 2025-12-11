#pragma once
#include <random>
#include "Tank.h"

class HeavyTank : public Tank {
public:
	HeavyTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
		AudioManager& audioManager, int level = 1, float xp = 0.0f);

	TankType getType() const override { return TankType::Heavy; }
};