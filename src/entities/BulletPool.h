#pragma once
#include "Bullet.h"
#include <vector>
#include <memory>

class BulletPool {
public:
	BulletPool(size_t size) {
		for (size_t i = 0; i < size; ++i) {
			pool.push_back(std::make_unique<Bullet>(sf::Vector2f(0, 0), sf::Vector2f(0, 0), nullptr));
		}
	}

	Bullet* getBullet() {
		static size_t lastUsed = 0;
		for (size_t i = 0; i < pool.size(); ++i) {
			size_t index = (lastUsed + i) % pool.size();
			if (!pool[index]->isActive()) {
				lastUsed = index;
				return pool[index].get();
			}
		}
		return nullptr;
	}

	void update(float deltaTime) {
		for (auto& bullet : pool) {
			if (bullet->isActive()) {
				bullet->update(deltaTime);
			}
		}
	}

	void render(sf::RenderWindow& window) {
		for (auto& bullet : pool) {
			if (bullet->isActive()) {
				bullet->render(window);
			}
		}
	}

	std::vector<std::unique_ptr<Bullet>>& getBullets() { return pool; }

private:
	std::vector<std::unique_ptr<Bullet>> pool;
};