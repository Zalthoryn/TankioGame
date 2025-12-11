#pragma once
#include <random>
#include "SniperTank.h"

class MasterSniperTank : public SniperTank {
public:
	MasterSniperTank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng,
		AudioManager& audioManager, int level = 1, float xp = 0.0f);

	void shoot(std::vector<std::unique_ptr<Bullet>>& bullets) override;
	TankType getType() const override { return TankType::MasterSniper; }
protected:
	float bulletSpeedMultiplier;
};