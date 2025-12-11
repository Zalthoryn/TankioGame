#pragma once
#include "Tank.h"
#include <random>
#include "../utils/TankFactory.h"

class BasicTank : public Tank {
public:
	BasicTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
		AudioManager& audioManager, int level = 1, float xp = 0.0f);

	TankType getType() const override { return TankType::Basic; }
};