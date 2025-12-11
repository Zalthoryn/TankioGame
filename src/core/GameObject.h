#pragma once
#include <SFML/Graphics.hpp>

class GameObject {
public:
	virtual ~GameObject() = default; // Виртуальный деструктор
	//virtual void update(float deltaTime) = 0;
	virtual void update(float deltaTime) {} // Пустая реализация
	virtual void render(sf::RenderWindow& window) = 0;
protected:
	sf::Vector2f position; // Позиция
	sf::Vector2f velocity; // Скорость
};