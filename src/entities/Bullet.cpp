#include "Bullet.h"
#include "Tank.h"

Bullet::Bullet(sf::Vector2f pos, sf::Vector2f dir, Tank* owner, float damage)
	: owner(owner), lifetime(2.0f), damage(damage) {
	position = pos;
	velocity = dir * 400.0f;
	shape.setRadius(5.0f);
	shape.setFillColor(sf::Color::Yellow);
	shape.setOrigin(sf::Vector2f(5.0f, 5.0f));
	shape.setPosition(pos);
}

void Bullet::update(float deltaTime) {
	position += velocity * deltaTime;
	shape.setPosition(position);
	lifetime -= deltaTime;
}

void Bullet::render(sf::RenderWindow& window) {
	window.draw(shape);
}

void Bullet::activate(sf::Vector2f pos, sf::Vector2f dir, Tank* owner, float dmg) {
	position = pos;
	velocity = dir * 400.0f;
	lifetime = 2.0f;
	damage = dmg;
	shape.setPosition(pos);
	this->owner = owner;
}