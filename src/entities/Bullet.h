#pragma once
#include "../core/GameObject.h"

class Tank;

class Bullet : public GameObject {
public:
	Bullet(sf::Vector2f pos, sf::Vector2f dir, Tank* owner, float damage = 25.0f);
	void update(float deltaTime) override;
	void render(sf::RenderWindow& window) override;
	float getLifetime() const { return lifetime; }
	void setLifetime(float value) { if (value >= 0) {lifetime = value; } }
	sf::FloatRect getBounds() const { return shape.getGlobalBounds(); } // Для коллизий
	sf::Vector2f getPosition() const { return position; }
	Tank* getOwner() const { return owner; }
	float getDamage() const { return damage; }
	void setDamage(float dmg) { damage = dmg; }
	bool isActive() const { return lifetime > 0; } 
	void activate(sf::Vector2f pos, sf::Vector2f dir, Tank* owner, float dmg);
	sf::Vector2f getVelocity() const { return velocity; } // Добавьте эту строку
private:
	Tank* owner;
	sf::CircleShape shape; // Пуля — маленький круг
	float lifetime; // Время жизни пули
	float damage;
	sf::Vector2f velocity; // Убедитесь, что velocity объявлено
};