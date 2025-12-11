#include "MapLoader.h"
#include <fstream>
#include <sstream>
#include <random>
#include <algorithm>

MapData MapLoader::loadFromFile(const std::string& filename) {
	MapData mapData;
	std::ifstream file(filename);

	if (!file.is_open()) {
		// Возвращаем карту по умолчанию
		return createDefaultMap();
	}

	std::string line;
	int lineNum = 0;
	int currentRow = 0;

	while (std::getline(file, line)) {
		if (line.empty() || line[0] == '#') continue;

		if (lineNum == 0) {
			// Название карты
			mapData.name = line;
		}
		else if (lineNum == 1) {
			// Размеры
			std::stringstream ss(line);
			ss >> mapData.width >> mapData.height;
			mapData.tiles.resize(mapData.height, std::vector<int>(mapData.width, 0));
		}
		else if (lineNum == 2) {
			// Количество точек спавна
			int spawnCount;
			std::stringstream ss(line);
			ss >> spawnCount;
		}
		else if (lineNum == 3) {
			// Точки спавна
			std::stringstream ss(line);
			float x, y;
			while (ss >> x >> y) {
				mapData.spawnPoints.push_back(sf::Vector2f(x, y));
			}
		}
		else if (lineNum == 4) {
			// Количество разрушаемых объектов
			int destructibleCount;
			std::stringstream ss(line);
			ss >> destructibleCount;
		}
		else if (lineNum == 5) {
			// Позиции разрушаемых объектов
			std::stringstream ss(line);
			float x, y;
			while (ss >> x >> y) {
				mapData.destructiblePositions.push_back(sf::Vector2f(x, y));
			}
		}
		else {
			// Тайлы карты
			if (currentRow < mapData.height) {
				std::stringstream ss(line);
				for (int col = 0; col < mapData.width; ++col) {
					int tile;
					ss >> tile;
					mapData.tiles[currentRow][col] = tile;
				}
				currentRow++;
			}
		}

		lineNum++;
	}

	file.close();

	// Проверяем валидность карты
	if (!validateMap(mapData)) {
		return createDefaultMap();
	}

	return mapData;
}

void MapLoader::saveToFile(const MapData& mapData, const std::string& filename) {
	std::ofstream file(filename);

	if (!file.is_open()) {
		return;
	}

	// Сохраняем метаданные
	file << mapData.name << std::endl;
	file << mapData.width << " " << mapData.height << std::endl;

	// Точки спавна
	file << mapData.spawnPoints.size() << std::endl;
	for (const auto& spawn : mapData.spawnPoints) {
		file << spawn.x << " " << spawn.y << " ";
	}
	file << std::endl;

	// Разрушаемые объекты
	file << mapData.destructiblePositions.size() << std::endl;
	for (const auto& pos : mapData.destructiblePositions) {
		file << pos.x << " " << pos.y << " ";
	}
	file << std::endl;

	// Тайлы карты
	for (int row = 0; row < mapData.height; ++row) {
		for (int col = 0; col < mapData.width; ++col) {
			file << mapData.tiles[row][col] << " ";
		}
		file << std::endl;
	}

	file.close();
}

MapData MapLoader::createDefaultMap() {
	MapData mapData;
	mapData.name = "Default";
	mapData.width = 25;
	mapData.height = 19;

	// Инициализируем сетку
	mapData.tiles.resize(mapData.height, std::vector<int>(mapData.width, 0));

	// Границы карты
	for (int y = 0; y < mapData.height; ++y) {
		mapData.tiles[y][0] = 1; // WALL
		mapData.tiles[y][mapData.width - 1] = 1;
	}
	for (int x = 0; x < mapData.width; ++x) {
		mapData.tiles[0][x] = 1;
		mapData.tiles[mapData.height - 1][x] = 1;
	}

	// Центральная стена
	for (int y = 4; y < 14; ++y) {
		mapData.tiles[y][mapData.width / 2] = 1;
	}

	// Точки спавна
	mapData.spawnPoints.push_back(sf::Vector2f(2 * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		2 * Config::TILE_SIZE + Config::TILE_SIZE / 2));
	mapData.spawnPoints.push_back(sf::Vector2f((mapData.width - 3) * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		2 * Config::TILE_SIZE + Config::TILE_SIZE / 2));
	mapData.spawnPoints.push_back(sf::Vector2f(2 * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		(mapData.height - 3) * Config::TILE_SIZE + Config::TILE_SIZE / 2));
	mapData.spawnPoints.push_back(sf::Vector2f((mapData.width - 3) * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		(mapData.height - 3) * Config::TILE_SIZE + Config::TILE_SIZE / 2));

	// Разрушаемые объекты
	mapData.destructiblePositions.push_back(sf::Vector2f(5 * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		5 * Config::TILE_SIZE + Config::TILE_SIZE / 2));

	return mapData;
}

MapData MapLoader::createSymmetricalMap(int width, int height) {
	MapData mapData;
	mapData.name = "Symmetrical";
	mapData.width = width;
	mapData.height = height;

	mapData.tiles.resize(height, std::vector<int>(width, 0));

	// Симметричные стены по краям
	for (int y = 0; y < height; ++y) {
		mapData.tiles[y][0] = 1;
		mapData.tiles[y][width - 1] = 1;
	}
	for (int x = 0; x < width; ++x) {
		mapData.tiles[0][x] = 1;
		mapData.tiles[height - 1][x] = 1;
	}

	// Центральные структуры
	int centerX = width / 2;
	int centerY = height / 2;

	// Вертикальные стены
	for (int y = centerY - 4; y <= centerY + 4; ++y) {
		if (y >= 0 && y < height) {
			mapData.tiles[y][centerX - 2] = 1;
			mapData.tiles[y][centerX + 2] = 1;
		}
	}

	// Горизонтальные стены
	for (int x = centerX - 4; x <= centerX + 4; ++x) {
		if (x >= 0 && x < width) {
			mapData.tiles[centerY - 2][x] = 1;
			mapData.tiles[centerY + 2][x] = 1;
		}
	}

	// Точки спавна по углам
	mapData.spawnPoints.push_back(sf::Vector2f(2 * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		2 * Config::TILE_SIZE + Config::TILE_SIZE / 2));
	mapData.spawnPoints.push_back(sf::Vector2f((width - 3) * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		2 * Config::TILE_SIZE + Config::TILE_SIZE / 2));
	mapData.spawnPoints.push_back(sf::Vector2f(2 * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		(height - 3) * Config::TILE_SIZE + Config::TILE_SIZE / 2));
	mapData.spawnPoints.push_back(sf::Vector2f((width - 3) * Config::TILE_SIZE + Config::TILE_SIZE / 2,
		(height - 3) * Config::TILE_SIZE + Config::TILE_SIZE / 2));

	return mapData;
}

MapData MapLoader::createRandomMap(int width, int height) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(0, 100);

	MapData mapData;
	mapData.name = "Random";
	mapData.width = width;
	mapData.height = height;

	mapData.tiles.resize(height, std::vector<int>(width, 0));

	// Заполняем случайными стенами
	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			if (x == 0 || x == width - 1 || y == 0 || y == height - 1) {
				mapData.tiles[y][x] = 1; // Границы
			}
			else if (dist(gen) < 15) { // 15% вероятность стены
				mapData.tiles[y][x] = 1;
			}
		}
	}

	// Гарантируем проходимость
	for (int i = 0; i < 5; ++i) {
		int x = dist(gen) % width;
		int y = dist(gen) % height;
		if (x > 0 && x < width - 1 && y > 0 && y < height - 1) {
			mapData.tiles[y][x] = 0;
		}
	}

	// Добавляем точки спавна
	for (int i = 0; i < 4; ++i) {
		int x, y;
		do {
			x = 3 + dist(gen) % (width - 6);
			y = 3 + dist(gen) % (height - 6);
		} while (mapData.tiles[y][x] != 0);

		mapData.spawnPoints.push_back(sf::Vector2f(
			x * Config::TILE_SIZE + Config::TILE_SIZE / 2,
			y * Config::TILE_SIZE + Config::TILE_SIZE / 2
		));
	}

	return mapData;
}

std::string MapLoader::mapDataToString(const MapData& mapData) {
	std::stringstream ss;

	ss << mapData.name << "\n";
	ss << mapData.width << " " << mapData.height << "\n";

	for (const auto& row : mapData.tiles) {
		for (int tile : row) {
			ss << tile << " ";
		}
		ss << "\n";
	}

	return ss.str();
}

MapData MapLoader::stringToMapData(const std::string& data) {
	MapData mapData;
	std::stringstream ss(data);

	ss >> mapData.name;
	ss >> mapData.width >> mapData.height;

	mapData.tiles.resize(mapData.height, std::vector<int>(mapData.width, 0));

	for (int y = 0; y < mapData.height; ++y) {
		for (int x = 0; x < mapData.width; ++x) {
			ss >> mapData.tiles[y][x];
		}
	}

	return mapData;
}

bool MapLoader::validateMap(const MapData& mapData) {
	if (mapData.width <= 0 || mapData.height <= 0) return false;
	if (mapData.tiles.size() != mapData.height) return false;

	for (const auto& row : mapData.tiles) {
		if (row.size() != mapData.width) return false;
	}

	// Проверяем, что есть хотя бы 2 точки спавна
	if (mapData.spawnPoints.size() < 2) return false;

	// Проверяем, что точки спавна находятся на проходимых тайлах
	for (const auto& spawn : mapData.spawnPoints) {
		int x = static_cast<int>(spawn.x / Config::TILE_SIZE);
		int y = static_cast<int>(spawn.y / Config::TILE_SIZE);

		if (x < 0 || x >= mapData.width || y < 0 || y >= mapData.height) return false;
		if (mapData.tiles[y][x] != 0) return false; // Должен быть EMPTY
	}

	return true;
}