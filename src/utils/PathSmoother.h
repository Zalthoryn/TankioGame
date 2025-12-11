#pragma once
#include <SFML/System/Vector2.hpp>
#include <vector>

class Map;

class PathSmoother {
public:
	static std::vector<sf::Vector2f> smoothPath(
		const std::vector<sf::Vector2f>& path,
		const Map& map,
		float stepSize = 20.0f
	);

	static std::vector<sf::Vector2f> simplifyPath(
		const std::vector<sf::Vector2f>& path,
		float tolerance = 10.0f
	);

	static bool lineOfSight(
		const sf::Vector2f& start,
		const sf::Vector2f& end,
		const Map& map,
		float stepSize = 10.0f
	);
};