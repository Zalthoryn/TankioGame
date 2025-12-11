#include "PathSmoother.h"
#include "../maps/Map.h"
#include <cmath>
#include <algorithm>

////std::vector<sf::Vector2f> PathSmoother::smoothPath(
////	const std::vector<sf::Vector2f>& path,
////	const Map& map,
////	float stepSize
////) {
////	std::vector<sf::Vector2f> smoothed;
////
////	if (path.size() < 2) {
////		return path;
////	}
////
////	// Начинаем с первой точки
////	smoothed.push_back(path[0]);
////
////	size_t currentIndex = 0;
////
////	while (currentIndex < path.size() - 1) {
////		size_t furthestVisible = currentIndex;
////
////		// Ищем самую дальнюю видимую точку
////		for (size_t i = currentIndex + 1; i < path.size(); ++i) {
////			if (lineOfSight(path[currentIndex], path[i], map, stepSize)) {
////				furthestVisible = i;
////			}
////			else {
////				break;
////			}
////		}
////
////		// Если нашли видимую точку дальше следующей
////		if (furthestVisible > currentIndex + 1) {
////			smoothed.push_back(path[furthestVisible]);
////			currentIndex = furthestVisible;
////		}
////		else {
////			// Иначе добавляем следующую точку
////			smoothed.push_back(path[currentIndex + 1]);
////			currentIndex++;
////		}
////	}
////
////	return smoothed;
////}

std::vector<sf::Vector2f> PathSmoother::smoothPath(
	const std::vector<sf::Vector2f>& path,
	const Map& map,
	float stepSize
) {
	if (path.size() < 2) {
		return path;
	}

	std::vector<sf::Vector2f> smoothed;
	smoothed.push_back(path[0]);

	size_t currentIndex = 0;

	// Быстрое сглаживание - пропускаем промежуточные точки если видна дальняя
	while (currentIndex < path.size() - 1) {
		size_t furthestVisible = currentIndex + 1;

		// Проверяем только каждую третью точку для скорости
		for (size_t i = currentIndex + 2; i < path.size(); i += 3) {
			if (lineOfSight(smoothed.back(), path[i], map, stepSize)) {
				furthestVisible = i;
			}
			else {
				break;
			}
		}

		// Если нашли видимую точку дальше следующей
		if (furthestVisible > currentIndex + 1) {
			smoothed.push_back(path[furthestVisible]);
			currentIndex = furthestVisible;
		}
		else {
			// Иначе добавляем следующую точку
			smoothed.push_back(path[currentIndex + 1]);
			currentIndex++;
		}
	}

	// Упрощаем путь
	return simplifyPath(smoothed, 10.0f);
}

std::vector<sf::Vector2f> PathSmoother::simplifyPath(
	const std::vector<sf::Vector2f>& path,
	float tolerance
) {
	if (path.size() < 3) {
		return path;
	}

	std::vector<sf::Vector2f> simplified;
	simplified.push_back(path[0]);

	for (size_t i = 1; i < path.size() - 1; ++i) {
		// Проверяем, нужно ли сохранить эту точку
		sf::Vector2f prev = simplified.back();
		sf::Vector2f next = path[i + 1];
		sf::Vector2f current = path[i];

		// Вычисляем расстояние от точки до линии между предыдущей и следующей
		float A = next.y - prev.y;
		float B = prev.x - next.x;
		float C = next.x * prev.y - prev.x * next.y;

		// Проверяем знаменатель на ноль
		float denominator = std::sqrt(A * A + B * B);
		if (denominator < 0.001f) {
			// Если точки совпадают или очень близки, пропускаем
			continue;
		}

		float distance = std::abs(A * current.x + B * current.y + C) /
			std::sqrt(A * A + B * B);

		if (distance > tolerance) {
			simplified.push_back(current);
		}
	}

	simplified.push_back(path.back());
	return simplified;
}

////bool PathSmoother::lineOfSight(
////	const sf::Vector2f& start,
////	const sf::Vector2f& end,
////	const Map& map,
////	float stepSize
////) {
////	sf::Vector2f direction = end - start;
////	float distance = std::hypot(direction.x, direction.y);
////
////	// Проверяем, что distance не ноль
////	if (distance < 0.001f) {
////		return true; // Точки совпадают или очень близки
////	}
////
////	if (distance < stepSize) {
////		return map.canSee(start, end);
////	}
////
////	direction /= distance;
////
////	// Проверяем несколько точек вдоль линии
////	int steps = static_cast<int>(distance / stepSize);
////	for (int i = 1; i <= steps; ++i) {
////		sf::Vector2f point = start + direction * (stepSize * i);
////		if (!map.isBulletPassable(point)) {
////			return false;
////		}
////	}
////
////	return true;
////}

bool PathSmoother::lineOfSight(
	const sf::Vector2f& start,
	const sf::Vector2f& end,
	const Map& map,
	float stepSize
) {
	sf::Vector2f direction = end - start;
	float distance = std::hypot(direction.x, direction.y);

	if (distance < 0.001f) {
		return true;
	}

	direction /= distance;

	// Быстрая проверка - меньше шагов для длинных дистанций
	int steps = std::max(1, static_cast<int>(distance / std::max(stepSize, 30.0f)));
	float actualStep = distance / steps;

	for (int i = 1; i <= steps; ++i) {
		sf::Vector2f point = start + direction * (actualStep * i);
		if (!map.isPassable(point, Config::TANK_RADIUS * 0.8f)) { // Небольшой запас
			return false;
		}
	}

	return true;
}