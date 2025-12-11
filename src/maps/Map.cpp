#include <string>
#include <unordered_set>
#include <unordered_map>
#include <queue>
#include <stack>
#include <algorithm>
#include <random>
#include <cmath>
#include <functional>
#include "Map.h"
#include "../entities/Bullet.h"
#include "../utils/PathSmoother.h"

DestructibleObject::DestructibleObject(sf::Vector2f pos, float health) : hp(health) {
	position = pos;
	shape.setSize(sf::Vector2f(Config::TILE_SIZE, Config::TILE_SIZE));
	shape.setFillColor(sf::Color(150, 175, 0, 255));
	shape.setPosition(pos);
}

void DestructibleObject::render(sf::RenderWindow& window) {
	if (isAlive()) {
		window.draw(shape);
	}
}

bool DestructibleObject::takeDamage(float damage) {
	hp -= damage;
	return hp <= 0;
}

struct Node {
	sf::Vector2i pos;
	float gCost, hCost;
	Node* parent;

	float fCost() const { return gCost + hCost; }
	bool operator>(const Node& other) const { return fCost() > other.fCost(); }
};


sf::Vector2f Map::getRandomNearbyTile(sf::Vector2f spawnPoint, std::mt19937& rng) const {
	std::uniform_int_distribution<int> offsetDist(-1, 1);
	sf::Vector2i tilePos(
		static_cast<int>(spawnPoint.x / Config::TILE_SIZE) + offsetDist(rng),
		static_cast<int>(spawnPoint.y / Config::TILE_SIZE) + offsetDist(rng)
	);
	if (tilePos.x >= 0 && tilePos.x < grid[0].size() &&
		tilePos.y >= 0 && tilePos.y < grid.size() &&
		isPassable(sf::Vector2f(tilePos.x * Config::TILE_SIZE + Config::TILE_SIZE / 2,
			tilePos.y * Config::TILE_SIZE + Config::TILE_SIZE / 2),
			Config::TANK_RADIUS)) {
		return sf::Vector2f(tilePos.x * Config::TILE_SIZE + Config::TILE_SIZE / 2,
			tilePos.y * Config::TILE_SIZE + Config::TILE_SIZE / 2);
	}
	return spawnPoint; // Если тайл недоступен, возвращаемся к центру
}

//
//std::vector<sf::Vector2f> Map::aStar(sf::Vector2f start, sf::Vector2f goal) const {
//	sf::Vector2i startTile(static_cast<int>(start.x / tileSize),
//		static_cast<int>(start.y / tileSize));
//	sf::Vector2i goalTile(static_cast<int>(goal.x / tileSize),
//		static_cast<int>(goal.y / tileSize));
//
//	// Проверяем, достижима ли цель
//	if (!isPassable(goal, Config::TANK_RADIUS)) {
//		return {};
//	}
//
//	// Если начальная и конечная точки совпадают
//	if (startTile == goalTile) {
//		return { goal };
//	}
//
//	struct NodeCompare {
//		bool operator()(const Node& a, const Node& b) const {
//			return a.fCost() > b.fCost();
//		}
//	};
//
//	std::priority_queue<Node, std::vector<Node>, NodeCompare> openList;
//	std::unordered_map<int, float> gCostMap;
//	std::unordered_map<int, sf::Vector2i> cameFrom;
//
//	// Начальный узел
//	float startH = std::hypot(goalTile.x - startTile.x, goalTile.y - startTile.y);
//	Node startNode{ startTile, 0.0f, startH, nullptr };
//	openList.push(startNode);
//	gCostMap[startTile.y * grid[0].size() + startTile.x] = 0.0f;
//
//	// 8 направлений с разными стоимостями
//	const sf::Vector2i directions[8] = {
//		{0, 1}, {1, 0}, {0, -1}, {-1, 0},   // Ортогональные
//		{1, 1}, {1, -1}, {-1, 1}, {-1, -1}  // Диагональные
//	};
//
//	const float costs[8] = {
//		1.0f, 1.0f, 1.0f, 1.0f,           // Ортогональные - стоимость 1.0
//		1.414f, 1.414f, 1.414f, 1.414f    // Диагональные - стоимость √2 ≈ 1.414
//	};
//
//	while (!openList.empty()) {
//		Node current = openList.top();
//		openList.pop();
//
//		// Проверяем, достигли ли цели
//		if (current.pos == goalTile) {
//			// Восстанавливаем путь
//			std::vector<sf::Vector2f> path;
//			sf::Vector2i pos = goalTile;
//
//			while (true) {
//				// Добавляем точку пути
//				path.push_back(sf::Vector2f(
//					pos.x * tileSize + tileSize / 2.0f,
//					pos.y * tileSize + tileSize / 2.0f
//				));
//
//				// Проверяем, есть ли родитель
//				int hash = pos.y * grid[0].size() + pos.x;
//				auto it = cameFrom.find(hash);
//				if (it == cameFrom.end()) {
//					break; // Достигли начала
//				}
//
//				pos = it->second;
//			}
//
//			// Путь восстановлен в обратном порядке
//			std::reverse(path.begin(), path.end());
//
//			// Если путь не пустой и начинается не со старта, добавляем старт
//			if (!path.empty() &&
//				(std::abs(path[0].x - start.x) > 1 ||
//					std::abs(path[0].y - start.y) > 1)) {
//				path.insert(path.begin(), start);
//			}
//
//			return path;
//		}
//
//		int currentHash = current.pos.y * grid[0].size() + current.pos.x;
//
//		// Проверяем все соседние клетки
//		for (int i = 0; i < 8; ++i) {
//			sf::Vector2i newPos = current.pos + directions[i];
//
//			// Проверяем границы
//			if (newPos.x < 0 || newPos.x >= static_cast<int>(grid[0].size()) ||
//				newPos.y < 0 || newPos.y >= static_cast<int>(grid.size())) {
//				continue;
//			}
//
//			// Проверяем проходимость
//			if (grid[newPos.y][newPos.x] == TileType::WALL ||
//				grid[newPos.y][newPos.x] == TileType::PIT) {
//				continue;
//			}
//
//			// Для диагональных ходов проверяем, не заблокированы ли углы
//			if (i >= 4) { // Диагональные направления
//				// Проверяем, свободны ли соседние ортогональные клетки
//				if (grid[current.pos.y][newPos.x] == TileType::WALL ||
//					grid[newPos.y][current.pos.x] == TileType::WALL) {
//					continue;
//				}
//			}
//
//			int newHash = newPos.y * grid[0].size() + newPos.x;
//			float tentative_gCost = current.gCost + costs[i];
//
//			// Если этот путь короче или мы еще не посещали эту клетку
//			if (gCostMap.find(newHash) == gCostMap.end() ||
//				tentative_gCost < gCostMap[newHash]) {
//
//				gCostMap[newHash] = tentative_gCost;
//
//				// Эвристика (манхэттенское расстояние для скорости)
//				float hCost = std::abs(goalTile.x - newPos.x) +
//					std::abs(goalTile.y - newPos.y);
//
//				Node newNode{ newPos, tentative_gCost, hCost, nullptr };
//				openList.push(newNode);
//				cameFrom[newHash] = current.pos;
//			}
//		}
//	}
//
//	// Путь не найден
//	return {};
//}
std::vector<sf::Vector2f> Map::aStar(sf::Vector2f start, sf::Vector2f goal) const {
	sf::Vector2i startTile(static_cast<int>(start.x / tileSize),
		static_cast<int>(start.y / tileSize));
	sf::Vector2i goalTile(static_cast<int>(goal.x / tileSize),
		static_cast<int>(goal.y / tileSize));

	// Быстрая проверка на достижимость цели
	if (!isPassable(goal, Config::TANK_RADIUS) || startTile == goalTile) {
		return { goal };
	}

	struct Node {
		sf::Vector2i pos;
		float gCost, hCost;
		Node* parent;

		float fCost() const { return gCost + hCost; }
		bool operator>(const Node& other) const { return fCost() > other.fCost(); }
	};

	// Используем хэш-функцию для позиций
	auto hash = [](const sf::Vector2i& pos) {
		return pos.y * 10000 + pos.x;
		};

	std::priority_queue<Node, std::vector<Node>, std::greater<Node>> openList;
	std::unordered_map<int, float> gCostMap;
	std::unordered_map<int, sf::Vector2i> cameFrom;
	std::unordered_set<int> closedSet;

	// Используем евклидово расстояние для эвристики
	float startH = std::hypot(goalTile.x - startTile.x, goalTile.y - startTile.y);
	Node startNode{ startTile, 0.0f, startH, nullptr };
	openList.push(startNode);
	gCostMap[hash(startTile)] = 0.0f;

	const sf::Vector2i directions[8] = {
		{0, 1}, {1, 0}, {0, -1}, {-1, 0},
		{1, 1}, {1, -1}, {-1, 1}, {-1, -1}
	};

	const float costs[8] = {
		1.0f, 1.0f, 1.0f, 1.0f,
		1.414f, 1.414f, 1.414f, 1.414f
	};

	int maxIterations = 1000;
	int iterations = 0;

	while (!openList.empty() && iterations++ < maxIterations) {
		Node current = openList.top();
		openList.pop();

		int currentHash = hash(current.pos);
		if (closedSet.find(currentHash) != closedSet.end()) {
			continue;
		}

		closedSet.insert(currentHash);

		if (current.pos == goalTile) {
			// Восстанавливаем путь
			std::vector<sf::Vector2f> path;
			sf::Vector2i pos = goalTile;

			while (true) {
				path.push_back(sf::Vector2f(
					pos.x * tileSize + tileSize / 2.0f,
					pos.y * tileSize + tileSize / 2.0f
				));

				int posHash = hash(pos);
				auto it = cameFrom.find(posHash);
				if (it == cameFrom.end()) {
					break;
				}
				pos = it->second;
			}

			std::reverse(path.begin(), path.end());

			// Добавляем начальную точку если нужно
			if (path.empty() || std::hypot(path[0].x - start.x, path[0].y - start.y) > tileSize) {
				path.insert(path.begin(), start);
			}

			// Упрощаем путь
			return PathSmoother::simplifyPath(path, 5.0f);
		}

		// Проверяем соседей
		for (int i = 0; i < 8; ++i) {
			sf::Vector2i newPos = current.pos + directions[i];

			// Проверка границ
			if (newPos.x < 0 || newPos.x >= static_cast<int>(grid[0].size()) ||
				newPos.y < 0 || newPos.y >= static_cast<int>(grid.size())) {
				continue;
			}

			// Проверка проходимости
			if (grid[newPos.y][newPos.x] == TileType::WALL ||
				grid[newPos.y][newPos.x] == TileType::PIT) {
				continue;
			}

			// Для диагоналей проверяем углы
			if (i >= 4) {
				if (grid[current.pos.y][newPos.x] == TileType::WALL ||
					grid[newPos.y][current.pos.x] == TileType::WALL) {
					continue;
				}
			}

			int newHash = hash(newPos);
			if (closedSet.find(newHash) != closedSet.end()) {
				continue;
			}

			float newGCost = current.gCost + costs[i];

			if (gCostMap.find(newHash) == gCostMap.end() || newGCost < gCostMap[newHash]) {
				gCostMap[newHash] = newGCost;

				// Евклидова эвристика
				float hCost = std::hypot(goalTile.x - newPos.x, goalTile.y - newPos.y);

				Node newNode{ newPos, newGCost, hCost, nullptr };
				openList.push(newNode);
				cameFrom[newHash] = current.pos;
			}
		}
	}

	// Путь не найден
	return {};
}

Map::Map(std::string mapName) {
	std::random_device rd;
	std::mt19937 gen(rd());

	if (mapName == "ShieldStone") {
		// Создаём симметричную карту 21x15 (как в Brawl Stars)
		const int width = 21;
		const int height = 15;
		// Инициализация сетки
		grid.assign(height, std::vector<TileType>(width, TileType::EMPTY));

		// Симметричные стены по краям
		for (int y = 0; y < height; ++y) {
			grid[y][0] = TileType::WALL;
			grid[y][width - 1] = TileType::WALL;
		}
		for (int x = 0; x < width; ++x) {
			grid[0][x] = TileType::WALL;
			grid[height - 1][x] = TileType::WALL;
		}

		// Центральные структуры (симметричные)
		// Вертикальные стены
		for (int y = 3; y <= 11; ++y) {
			grid[y][7] = TileType::WALL;
			grid[y][13] = TileType::WALL;
		}

		// Горизонтальные стены
		for (int x = 3; x <= 17; x += 2) {
			grid[3][x] = TileType::WALL;
			grid[11][x] = TileType::WALL;
		}

		// Угловые структуры
		grid[2][3] = TileType::WALL;
		grid[2][17] = TileType::WALL;
		grid[12][3] = TileType::WALL;
		grid[12][17] = TileType::WALL;

		// Места спавна (симметричные по углам)
		grid[2][2] = TileType::SPAWN;
		grid[2][width - 3] = TileType::SPAWN;
		grid[height - 3][2] = TileType::SPAWN;
		grid[height - 3][width - 3] = TileType::SPAWN;

		// Центральная область с разрушаемыми объектами
		destructibles.push_back(std::make_unique<DestructibleObject>(
			sf::Vector2f(5 * tileSize + tileSize / 2, 5 * tileSize + tileSize / 2),
			50.0f
		));
		destructibles.push_back(std::make_unique<DestructibleObject>(
			sf::Vector2f(15 * tileSize + tileSize / 2, 5 * tileSize + tileSize / 2),
			50.0f
		));
		destructibles.push_back(std::make_unique<DestructibleObject>(
			sf::Vector2f(5 * tileSize + tileSize / 2, 9 * tileSize + tileSize / 2),
			50.0f
		));
		destructibles.push_back(std::make_unique<DestructibleObject>(
			sf::Vector2f(15 * tileSize + tileSize / 2, 9 * tileSize + tileSize / 2),
			50.0f
		));
	}
	else if (mapName == "Test") {
		const int width = 25, height = 19;
		grid.assign(height, std::vector<TileType>(width, TileType::EMPTY));
		for (int y = 0; y < height; ++y) {
			grid[y][0] = grid[y][width - 1] = TileType::WALL;
		}
		for (int x = 0; x < width; ++x) {
			grid[0][x] = grid[height - 1][x] = TileType::WALL;
		}
		for (int y = 4; y < 14; ++y) {
			grid[y][width / 2] = TileType::WALL;
		}
		grid[2][2] = grid[2][width - 3] = grid[height - 3][2] = grid[height - 3][width - 3] = TileType::SPAWN;
		destructibles.push_back(std::make_unique<DestructibleObject>(sf::Vector2f(5 * tileSize + tileSize / 2, 5 * tileSize + tileSize / 2), 50.0f));
	}
	else if (mapName == "Maze") {
		// Размер 45x35 (примерно в 1.5-2 раза больше экрана)
		const int width = 20;
		const int height = 15;
		grid.assign(height, std::vector<TileType>(width, TileType::WALL));

		// Алгоритм генерации лабиринта (алгоритм Эйлера)
		std::vector<std::pair<int, int>> directions = { {0,2},{2,0},{0,-2},{-2,0} };
		std::stack<sf::Vector2i> stack;

		// Начальная точка
		sf::Vector2i start(1, 1);
		grid[start.y][start.x] = TileType::EMPTY;
		stack.push(start);

		while (!stack.empty()) {
			sf::Vector2i current = stack.top();

			// Собираем доступные направления
			std::vector<std::pair<int, int>> available;
			for (const auto& dir : directions) {
				sf::Vector2i next(current.x + dir.first, current.y + dir.second);

				if (next.x > 0 && next.x < width - 1 &&
					next.y > 0 && next.y < height - 1 &&
					grid[next.y][next.x] == TileType::WALL) {

					// Проверяем, что клетка через стену тоже стена
					sf::Vector2i between(current.x + dir.first / 2, current.y + dir.second / 2);
					if (grid[between.y][between.x] == TileType::WALL) {
						available.push_back(dir);
					}
				}
			}

			if (!available.empty()) {
				// Выбираем случайное направление
				std::uniform_int_distribution<int> dist(0, available.size() - 1);
				auto dir = available[dist(gen)];

				// Пробиваем проход
				sf::Vector2i between(current.x + dir.first / 2, current.y + dir.second / 2);
				sf::Vector2i next(current.x + dir.first, current.y + dir.second);

				grid[between.y][between.x] = TileType::EMPTY;
				grid[next.y][next.x] = TileType::EMPTY;

				stack.push(next);
			}
			else {
				stack.pop();
			}
		}

		//// Добавляем разные типы блоков
		//for (int i = 0; i < 20; ++i) {
		//	int x = (gen() % (width - 4)) + 2;
		//	int y = (gen() % (height - 4)) + 2;

		//	if (grid[y][x] == TileType::EMPTY) {
		//		// 70% обычные разрушаемые объекты, 30% пропасти
		//		if (gen() % 100 < 70) {
		//			destructibles.push_back(std::make_unique<DestructibleObject>(
		//				sf::Vector2f(x * tileSize + tileSize / 2, y * tileSize + tileSize / 2),
		//				50.0f
		//			));
		//		}
		//		else {
		//			grid[y][x] = TileType::PIT;
		//		}
		//	}
		//}

		std::vector<sf::Vector2i> possibleSpawns;

		// Собираем все пустые клетки
		for (int y = 1; y < height - 1; ++y) {
			for (int x = 1; x < width - 1; ++x) {
				if (grid[y][x] == TileType::EMPTY) {
					// Проверяем, что клетка достаточно далеко от стен
					bool valid = true;
					for (int dy = -1; dy <= 1; ++dy) {
						for (int dx = -1; dx <= 1; ++dx) {
							int nx = x + dx;
							int ny = y + dy;
							if (grid[ny][nx] == TileType::WALL) {
								valid = false;
								break;
							}
						}
						if (!valid) break;
					}
					if (valid) {
						possibleSpawns.push_back(sf::Vector2i(x, y));
					}
				}
			}
		}

		// Выбираем 4 точки спавна
		std::shuffle(possibleSpawns.begin(), possibleSpawns.end(), gen);
		for (int i = 0; i < std::min(4, (int)possibleSpawns.size()); ++i) {
			grid[possibleSpawns[i].y][possibleSpawns[i].x] = TileType::SPAWN;
		}
	}
	else {
		// Создаём симметричную карту 21x15 (как в Brawl Stars)
		const int width = 21;
		const int height = 15;
		// Инициализация сетки
		grid.assign(height, std::vector<TileType>(width, TileType::EMPTY));

		// Симметричные стены по краям
		for (int y = 0; y < height; ++y) {
			grid[y][0] = TileType::WALL;
			grid[y][width - 1] = TileType::WALL;
		}
		for (int x = 0; x < width; ++x) {
			grid[0][x] = TileType::WALL;
			grid[height - 1][x] = TileType::WALL;
		}

		// Центральные структуры (симметричные)
		// Вертикальные стены
		for (int y = 3; y <= 11; ++y) {
			grid[y][7] = TileType::WALL;
			grid[y][13] = TileType::WALL;
		}


		// Места спавна (симметричные по углам)
		grid[2][2] = TileType::SPAWN;
		grid[2][width - 3] = TileType::SPAWN;
		grid[height - 3][2] = TileType::SPAWN;
		grid[height - 3][width - 3] = TileType::SPAWN;

		// Центральная область с разрушаемыми объектами
		destructibles.push_back(std::make_unique<DestructibleObject>(
			sf::Vector2f(5 * tileSize + tileSize / 2, 5 * tileSize + tileSize / 2),
			50.0f
		));
		destructibles.push_back(std::make_unique<DestructibleObject>(
			sf::Vector2f(15 * tileSize + tileSize / 2, 5 * tileSize + tileSize / 2),
			50.0f
		));
	}
}

//bool Map::isPassable(const sf::FloatRect& hitbox) const {
//	int leftTile = static_cast<int>(hitbox.position.x / tileSize);
//	int rightTile = static_cast<int>((hitbox.position.x + hitbox.size.x) / tileSize);
//	int topTile = static_cast<int>(hitbox.position.y / tileSize);
//	int bottomTile = static_cast<int>((hitbox.position.y + hitbox.size.y) / tileSize);
//
//	// Проверка границ карты
//	if (leftTile < 0 || rightTile >= grid[0].size() || topTile < 0 || bottomTile >= grid.size()) {
//		return false;
//	}
//
//	// Проверка пересечения с непроходимыми тайлами
//	for (int y = topTile; y <= bottomTile; ++y) {
//		for (int x = leftTile; x <= rightTile; ++x) {
//			if (grid[y][x] == TileType::WALL || grid[y][x] == TileType::PIT) {
//				return false;
//			}
//		}
//	}
//	return true;
//}

bool Map::isPassable(sf::Vector2f center, float radius) const {
	int leftTile = std::max(0, static_cast<int>((center.x - radius) / tileSize));
	int rightTile = std::min(static_cast<int>(grid[0].size()) - 1, static_cast<int>((center.x + radius) / tileSize));
	int topTile = std::max(0, static_cast<int>((center.y - radius) / tileSize));
	int bottomTile = std::min(static_cast<int>(grid.size()) - 1, static_cast<int>((center.y + radius) / tileSize));

	for (int y = topTile; y <= bottomTile; ++y) {
		for (int x = leftTile; x <= rightTile; ++x) {
			if (grid[y][x] == TileType::WALL || grid[y][x] == TileType::PIT) {
				sf::Vector2f tileCenter(x * tileSize + tileSize / 2.0f, y * tileSize + tileSize / 2.0f);
				sf::Vector2f closestPoint = center;
				closestPoint.x = std::max(tileCenter.x - tileSize / 2.0f, std::min(closestPoint.x, tileCenter.x + tileSize / 2.0f));
				closestPoint.y = std::max(tileCenter.y - tileSize / 2.0f, std::min(closestPoint.y, tileCenter.y + tileSize / 2.0f));
				sf::Vector2f diff = center - closestPoint;
				float distSq = diff.x * diff.x + diff.y * diff.y;
				if (distSq < radius * radius) {
					return false;
				}
			}
		}
	}
	return true;
}

bool Map::isBulletPassable(sf::Vector2f position) const {
	int x = static_cast<int>(position.x / tileSize);
	int y = static_cast<int>(position.y / tileSize);
	if (x < 0 || x >= grid[0].size() || y < 0 || y >= grid.size())
		return false;

	// Сравнение с элементами enum class
	return grid[y][x] != TileType::WALL;
}

void Map::checkCollisions(std::vector<std::unique_ptr<Bullet>>& bullets) {
	for (auto& bullet : bullets) {
		if (!isBulletPassable(bullet->getPosition())) {
			bullet->setLifetime(0);
		}
		for (auto& obj : destructibles) {
			if (obj->isAlive() && obj->getBounds().contains(bullet->getPosition())) {
				obj->takeDamage(25.0f);
				bullet->setLifetime(0);
			}
		}
	}
}

void Map::render(sf::RenderWindow& window) {
	for (int y = 0; y < grid.size(); ++y) {
		for (int x = 0; x < grid[0].size(); ++x) {
			sf::RectangleShape tile(sf::Vector2f(tileSize, tileSize));
			tile.setPosition({ x * static_cast<float>(tileSize),
							  y * static_cast<float>(tileSize) });

			switch (grid[y][x]) {
			case TileType::WALL:
				tile.setFillColor(sf::Color(128, 128, 128, 255));
				break;
			case TileType::PIT:
				tile.setFillColor(sf::Color::Blue);
				break;
			case TileType::SPAWN:
				tile.setFillColor(sf::Color::Yellow);
				break;
			default:
				tile.setFillColor(sf::Color::Black);
			}
			window.draw(tile);
		}
	}

	// Рендеринг разрушаемых объектов
	for (auto& obj : destructibles) {
		obj->render(window);
	}
}

//bool Map::canSee(sf::Vector2f from, sf::Vector2f to) const {
//	sf::Vector2f direction = to - from;
//	float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
//	if (distance == 0) return true;
//	direction /= distance;
//	float step = 10.0f;
//	for (float d = 0; d < distance; d += step) {
//		sf::Vector2f checkPoint = from + direction * d;
//		if (!isBulletPassable(checkPoint)) {
//			return false;
//		}
//	}
//	return true;
//}

bool Map::canSee(sf::Vector2f from, sf::Vector2f to) const {
	// Проверка прямой видимости с помощью алгоритма Брезенхэма
	sf::Vector2i start(static_cast<int>(from.x / tileSize),
		static_cast<int>(from.y / tileSize));
	sf::Vector2i end(static_cast<int>(to.x / tileSize),
		static_cast<int>(to.y / tileSize));

	int dx = abs(end.x - start.x);
	int dy = -abs(end.y - start.y);
	int sx = start.x < end.x ? 1 : -1;
	int sy = start.y < end.y ? 1 : -1;
	int err = dx + dy;

	while (true) {
		if (start.x == end.x && start.y == end.y) break;

		// Проверка тайла на проходимость для пуль
		if (grid[start.y][start.x] == TileType::WALL)
			return false;

		int e2 = 2 * err;
		if (e2 >= dy) {
			err += dy;
			start.x += sx;
		}
		if (e2 <= dx) {
			err += dx;
			start.y += sy;
		}
	}
	return true;
}

std::vector<sf::Vector2f> Map::getSpawnPoints() const {
	std::vector<sf::Vector2f> points;
	for (int y = 0; y < grid.size(); ++y) {
		for (int x = 0; x < grid[0].size(); ++x) {
			// Используем TileType для сравнения
			if (grid[y][x] == TileType::SPAWN) {
				points.push_back(sf::Vector2f(
					x * static_cast<float>(tileSize) + tileSize / 2.0f,
					y * static_cast<float>(tileSize) + tileSize / 2.0f
				));
			}
		}
	}
	return points;
}