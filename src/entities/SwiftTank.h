#pragma once
#include <random>
#include "SpeedyTank.h"

class SwiftTank : public SpeedyTank {
public:
	SwiftTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
		AudioManager& audioManager, int level = 1, float xp = 0.0f);

	TankType getType() const override { return TankType::Swift; }

protected:
	float evasionChance; 
};