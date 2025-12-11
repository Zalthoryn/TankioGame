#include "config.h"

namespace Config {
	int TILE_SIZE = 64;           // Размер плитки
	float TANK_RADIUS = TILE_SIZE / 2.0f - 1; // Радиус танка = половина плитки
	float BARREL_LENGTH = TILE_SIZE / 2;         // Длина пушки равна размеру тайла
	float BARREL_WIDTH = TILE_SIZE / 8.0f;   // Ширина пушки пропорциональна тайлу
	float BASE_MOVE_SPEED = TILE_SIZE * 3.0f;
}