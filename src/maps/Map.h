#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "../core/GameObject.h"
#include "../managers/Config.h"
#include <vector>
#include <memory>
#include <random>

class Bullet;

class DestructibleObject : public GameObject {
public:
	DestructibleObject(sf::Vector2f pos, float health);
	void update(float deltaTime) override {}
	void render(sf::RenderWindow& window) override;
	bool takeDamage(float damage);
	bool isAlive() const { return hp > 0; }
	sf::FloatRect getBounds() const { return shape.getGlobalBounds(); }
	
private:
	sf::RectangleShape shape;
	float hp;
};

enum class TileType {
	EMPTY = 0,
	WALL = 1,
	PIT = 2,    // пропасть
	SPAWN = 3   // спавн
};

class Map {
public:
	Map(std::string mapName);
	/*bool isPassable(const sf::FloatRect& hitbox) const;*/
	bool isPassable(sf::Vector2f center, float radius) const;
	bool isBulletPassable(sf::Vector2f position) const;
	void checkCollisions(std::vector<std::unique_ptr<Bullet>>& bullets);
	void render(sf::RenderWindow& window);
	std::vector<sf::Vector2f> getSpawnPoints() const;
	bool canSee(sf::Vector2f from, sf::Vector2f to) const;
	sf::Vector2f getRandomNearbyTile(sf::Vector2f spawnPoint, std::mt19937& rng) const;
	std::vector<sf::Vector2f> aStar(sf::Vector2f start, sf::Vector2f goal) const;
	int getWidth() const { return grid.empty() ? 0 : static_cast<int>(grid[0].size()); }
	int getHeight() const { return static_cast<int>(grid.size()); }
private:
	std::vector<std::vector<TileType>> grid;
	// std::vector<std::vector<int>> grid; // 0: пусто, 1: стена, 2: пропасть, 3: спавн, 4: бочка
	std::vector<std::unique_ptr<DestructibleObject>> destructibles;
	int tileSize = Config::TILE_SIZE;
};