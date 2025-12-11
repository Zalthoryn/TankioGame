#pragma once
#include "Map.h"
#include <string>
#include <vector>

struct MapData {
	std::string name;
	int width;
	int height;
	std::vector<std::vector<int>> tiles;
	std::vector<sf::Vector2f> spawnPoints;
	std::vector<sf::Vector2f> destructiblePositions;
};

class MapLoader {
public:
	static MapData loadFromFile(const std::string& filename);
	static void saveToFile(const MapData& mapData, const std::string& filename);

	static MapData createDefaultMap();
	static MapData createSymmetricalMap(int width, int height);
	static MapData createRandomMap(int width, int height);

	static std::string mapDataToString(const MapData& mapData);
	static MapData stringToMapData(const std::string& data);

	static bool validateMap(const MapData& mapData);
};