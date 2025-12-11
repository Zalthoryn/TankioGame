#pragma once
#include <random>

enum class TankType {
	Basic,           // Рядовой (уровни 1-4)
	Sniper,          // Снайпер (уровни 5-9)
	Heavy,           // Броневик (уровни 5-9)
	Speedy,          // Быстряк (уровни 5-9)
	HeavySniper,     // Полевой снайпер (уровни 10-14)
	MasterSniper,    // Профи снайпер (уровни 10-14)
	DoubleHeavy,     // Бульдозер (уровни 10-14)
	Swift,           // Борзый (уровни 10-14)
	EliteSniper      // Элитный стрелок (уровни 15-19)
};