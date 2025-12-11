//#include "Tank.h"
//#include "Bullet.h"
//#include "../maps/Map.h"
//#include "../managers/Config.h"
//#include <cmath>
//#include <iostream>
//#include <random>
//#include "../utils/PathSmoother.h"
//using namespace std;
//
//Tank::Tank(sf::Vector2f pos, bool isPlayer, std::mt19937& rng, AudioManager& audioManager, int level, float xp)
//	: audioManager(audioManager), isPlayer(isPlayer), level(level), xp(xp), rng(rng), maxHealth(100.0f), moveSpeed(200.0f), fireRate(0.5f), damage(25.0f), hp(maxHealth), difficulty(Difficulty::Medium) {
//	position = pos;
//	body.setRadius(Config::TANK_RADIUS);
//	body.setFillColor(isPlayer ? sf::Color::Green : sf::Color::Red);
//	body.setOrigin(sf::Vector2f(Config::TANK_RADIUS, Config::TANK_RADIUS));
//	body.setPosition(pos);
//
//	barrel.setSize(sf::Vector2f(Config::BARREL_LENGTH, Config::BARREL_WIDTH));
//	barrel.setOrigin(sf::Vector2f(0.0f, Config::BARREL_WIDTH / 2.0f));
//	barrel.setPosition(pos);
//	barrel.setFillColor(sf::Color::White);
//}
//
//void Tank::update(float deltaTime, sf::Vector2f mousePos, std::vector<std::unique_ptr<Bullet>>& bullets, const Map& map, std::vector<std::unique_ptr<Tank>>& others_bots, Tank* player) {
//	if (isPlayer) {
//		// Cheat
//		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::U)) addXp(10);
//
//		// Управление движением (WASD)
//		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) velocity.y = -200.0f;
//		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) velocity.y = 200.0f;
//		else velocity.y = 0.0f;
//		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) velocity.x = -200.0f;
//		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) velocity.x = 200.0f;
//		else velocity.x = 0.0f;
//
//		// Вращение пушки в сторону курсора
//		sf::Vector2f direction = mousePos - position;
//		float angle = std::atan2(direction.y, direction.x) * 180 / 3.14159f;
//		barrel.setRotation(sf::degrees(angle));
//
//		// Стрельба
//		if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left) && fireCooldown <= 0) {
//			shoot(bullets);
//			fireCooldown = fireRate;
//		}
//	}
//	//else {
//	//	reassessTimer += deltaTime;
//
//	//	// Уклонение от пуль
//	//	bool shouldEvade = false;
//	//	for (const auto& bullet : bullets) {
//	//		if (bullet->isActive() && bullet->getOwner() != this) {
//	//			sf::Vector2f toBullet = bullet->getPosition() - position;
//	//			float dist = std::hypot(toBullet.x, toBullet.y);
//	//			if (dist < 100.0f && dist > 0.001f) {
//	//				botState = BotState::Evade;
//	//				sf::Vector2f evadeDir = -toBullet / dist;
//	//				velocity = evadeDir * moveSpeed;
//	//				//sf::Vector2f bulletDir = bullet->getVelocity();
//	//				//sf::Vector2f perpDir(-bulletDir.y, bulletDir.x); // Перпендикуляр
//	//				//velocity = perpDir * moveSpeed;
//	//				shouldEvade = true;
//	//				break;
//	//			}
//	//		}
//	//	}
//
//	//	if (!shouldEvade && reassessTimer > nextReassess) { // Переоценка каждые 0.33 секунды
//	//		reassessTimer = 0.0f;
//	//		std::uniform_real_distribution<float> timeDist(0.0f, 0.33f);
//	//		nextReassess = timeDist(rng);
//
//	//		Tank* target = nullptr;
//	//		float minDist = 500.0f; // Радиус видимости
//
//	//		// Поиск цели
//	//		if (player && player->isAlive()) {
//	//			float dist = std::hypot(position.x - player->getPosition().x, position.y - player->getPosition().y);
//	//			if (dist < minDist && map.canSee(position, player->getPosition())) {
//	//				minDist = dist;
//	//				target = player;
//	//			}
//	//		}
//	//		for (const auto& other : others_bots) {
//	//			if (other.get() != this && other->isAlive()) {
//	//				float dist = std::hypot(position.x - other->getPosition().x, position.y - other->getPosition().y);
//	//				if (dist < minDist && map.canSee(position, other->getPosition())) {
//	//					minDist = dist;
//	//					target = other.get();
//	//				}
//	//			}
//	//		}
//
//	//		if (target) {
//	//			botState = BotState::Attack;
//	//			sf::Vector2f direction = target->getPosition() - position;
//	//			float angle = std::atan2(direction.y, direction.x) * 180 / 3.14159f;
//	//			barrel.setRotation(sf::degrees(angle));
//
//	//			if (fireCooldown <= 0 && map.canSee(position, target->getPosition())) {
//	//				shoot(bullets);
//	//				fireCooldown = fireRate;
//	//			}
//
//	//			if (minDist > 150.0f) {
//	//				direction /= minDist;
//	//				velocity = direction * moveSpeed;
//	//			}
//	//			else {
//	//				velocity = sf::Vector2f(0, 0);
//	//			}
//	//		}
//	//		else {
//	//			botState = BotState::Patrol;
//	//			if (patrolPath.empty() || std::hypot(position.x - patrolTarget.x, position.y - patrolTarget.y) < 50.0f) {
//	//				const auto& spawnPoints = map.getSpawnPoints();
//	//				if (!spawnPoints.empty()) {
//	//					std::uniform_int_distribution<size_t> dist(0, spawnPoints.size() - 1);
//	//					sf::Vector2f spawnPoint = spawnPoints[dist(rng)];
//	//					std::uniform_real_distribution<float> angleDist(0.0f, 2 * 3.14159f);
//	//					std::uniform_real_distribution<float> radiusDist(0.0f, Config::TILE_SIZE * 1);
//	//					float angle = angleDist(rng);
//	//					float radius = radiusDist(rng);
//	//					// patrolTarget = spawnPoint + sf::Vector2f(std::cos(angle) * radius, std::sin(angle) * radius);
//	//					patrolTarget = map.getRandomNearbyTile(spawnPoint, rng) + sf::Vector2f(std::cos(angle) * radius, std::sin(angle) * radius);
//	//					fullPatrolPath = map.aStar(position, patrolTarget); // обычный путь
//	//					// patrolPath = map.smoothPath(fullPatrolPath); // сглаженный путь (TODO: неверно работает, исправить)
//	//					patrolPath = PathSmoother::smoothPath(fullPatrolPath, map);
//	//				}
//	//			}
//	//		}
//	//	}
//
//	//	if (botState == BotState::Patrol && !patrolPath.empty()) {
//	//		sf::Vector2f nextPoint = patrolPath.front();
//	//		sf::Vector2f direction = nextPoint - position;
//	//		float dist = std::hypot(direction.x, direction.y);
//	//		if (dist < 10.0f) {
//	//			patrolPath.erase(patrolPath.begin());
//	//		}
//	//		else if (dist > 0.001f) {  // Добавлена проверка dist > 0.001f
//	//			direction /= dist;  // Теперь безопасно
//	//			velocity = direction * moveSpeed;
//	//		}
//	//		else {
//	//			velocity = sf::Vector2f(0, 0);
//	//		}
//	//	}
//	//}
//	else {
//		reassessTimer += deltaTime;
//		pathRecalcTimer += deltaTime;
//
//		// Сохраняем предыдущее состояние для отслеживания изменения состояния
//		BotState previousState = botState;
//
//		// Уклонение от пуль
//		bool shouldEvade = tryEvade(bullets);
//		//for (const auto& bullet : bullets) {
//		//	if (bullet->isActive() && bullet->getOwner() != this) {
//		//		sf::Vector2f toBullet = bullet->getPosition() - position;
//		//		float dist = std::hypot(toBullet.x, toBullet.y);
//		//		if (dist < 100.0f && dist > 0.001f) {
//		//			botState = BotState::Evade;
//		//			sf::Vector2f evadeDir = -toBullet / dist;
//		//			velocity = evadeDir * moveSpeed;
//		//			shouldEvade = true;
//		//			break;
//		//		}
//		//	}
//		//}
//
//		if (!shouldEvade && reassessTimer > nextReassess) { // Переоценка каждые 0.33 секунды
//			reassessTimer = 0.0f;
//			std::uniform_real_distribution<float> timeDist(0.5f, 1.0f); // Увеличиваем интервал
//			nextReassess = timeDist(rng);
//
//			Tank* target = nullptr;
//			float minDist = 500.0f; // Радиус видимости
//
//			// Поиск цели
//			if (player && player->isAlive()) {
//				float dist = std::hypot(position.x - player->getPosition().x, position.y - player->getPosition().y);
//				if (dist < minDist && map.canSee(position, player->getPosition())) {
//					minDist = dist;
//					target = player;
//				}
//			}
//			for (const auto& other : others_bots) {
//				if (other.get() != this && other->isAlive()) {
//					float dist = std::hypot(position.x - other->getPosition().x, position.y - other->getPosition().y);
//					if (dist < minDist && map.canSee(position, other->getPosition())) {
//						minDist = dist;
//						target = other.get();
//					}
//				}
//			}
//
//			if (target) {
//				botState = BotState::Attack;
//				sf::Vector2f direction = target->getPosition() - position;
//				float angle = std::atan2(direction.y, direction.x) * 180 / 3.14159f;
//				barrel.setRotation(sf::degrees(angle));
//
//				if (fireCooldown <= 0 && map.canSee(position, target->getPosition())) {
//					shoot(bullets);
//					fireCooldown = fireRate;
//				}
//
//				if (minDist > 150.0f && minDist > 0.001f) {
//					direction /= minDist;
//					velocity = direction * moveSpeed;
//				}
//				else {
//					velocity = sf::Vector2f(0, 0);
//				}
//
//				// Сбрасываем путь при атаке, чтобы при потере цели создать новый
//				if (previousState != BotState::Attack) {
//					patrolPath.clear();
//					fullPatrolPath.clear();
//				}
//			}
//			else {
//				botState = BotState::Patrol;
//
//				// Если только что перешли в состояние Patrol из Attack, пересчитываем путь
//				if (previousState == BotState::Attack || patrolPath.empty()) {
//					const auto& spawnPoints = map.getSpawnPoints();
//					if (!spawnPoints.empty()) {
//						std::uniform_int_distribution<size_t> dist(0, spawnPoints.size() - 1);
//						sf::Vector2f spawnPoint = spawnPoints[dist(rng)];
//						std::uniform_real_distribution<float> angleDist(0.0f, 2 * 3.14159f);
//						std::uniform_real_distribution<float> radiusDist(0.0f, Config::TILE_SIZE * 1);
//						float angle = angleDist(rng);
//						float radius = radiusDist(rng);
//
//						// Сохраняем целевую точку для патрулирования
//						patrolTarget = map.getRandomNearbyTile(spawnPoint, rng) + sf::Vector2f(std::cos(angle) * radius, std::sin(angle) * radius);
//
//
//						// Всегда пересчитываем путь от текущей позиции до целевой точки
//						fullPatrolPath = map.aStar(position, patrolTarget);
//						patrolPath = PathSmoother::smoothPath(fullPatrolPath, map);
//
//						std::cout << "Bot recalculated path from (" << position.x << ", " << position.y
//							<< ") to (" << patrolTarget.x << ", " << patrolTarget.y << ")" << std::endl;
//					}
//				}
//				else if (std::hypot(position.x - patrolTarget.x, position.y - patrolTarget.y) < 50.0f) {
//					// Достигли цели, выбираем новую точку
//					const auto& spawnPoints = map.getSpawnPoints();
//					if (!spawnPoints.empty()) {
//						std::uniform_int_distribution<size_t> dist(0, spawnPoints.size() - 1);
//						sf::Vector2f spawnPoint = spawnPoints[dist(rng)];
//						std::uniform_real_distribution<float> angleDist(0.0f, 2 * 3.14159f);
//						std::uniform_real_distribution<float> radiusDist(0.0f, Config::TILE_SIZE * 1);
//						float angle = angleDist(rng);
//						float radius = radiusDist(rng);
//
//						patrolTarget = map.getRandomNearbyTile(spawnPoint, rng) +
//							sf::Vector2f(std::cos(angle) * radius, std::sin(angle) * radius);
//
//						fullPatrolPath = map.aStar(position, patrolTarget);
//						patrolPath = PathSmoother::smoothPath(fullPatrolPath, map);
//					}
//				}
//			}
//		}
//
//		if (botState == BotState::Patrol && !patrolPath.empty()) {
//			sf::Vector2f nextPoint = patrolPath.front();
//			sf::Vector2f direction = nextPoint - position;
//			float dist = std::hypot(direction.x, direction.y);
//			if (dist < 10.0f) {
//				patrolPath.erase(patrolPath.begin());
//			}
//			else if (dist > 0.001f) {
//				direction /= dist;
//				velocity = direction * moveSpeed;
//			}
//			else {
//				velocity = sf::Vector2f(0, 0);
//			}
//		}
//	}
//
//	position = tryMove(map, deltaTime);
//	body.setPosition(position);
//	barrel.setPosition(position);
//	fireCooldown -= deltaTime;
//
//	if (dodgeCooldown > 0) dodgeCooldown -= deltaTime;
//	if (evadeCooldown > 0) evadeCooldown -= deltaTime; // Добавьте эту строку
//}
//
////sf::Vector2f newPosition = position + velocity * deltaTime;
////if (map.isPassable(newPosition, Config::TANK_RADIUS)) {
////	position = newPosition;
////}
////else {
////	sf::Vector2f tryX(position.x + velocity.x * deltaTime, position.y);
////	if (map.isPassable(tryX, Config::TANK_RADIUS)) {
////		position = tryX;
////	}
////	else {
////		sf::Vector2f tryY(position.x, position.y + velocity.y * deltaTime);
////		if (map.isPassable(tryY, Config::TANK_RADIUS)) {
////			position = tryY;
////		}
////		else {
////			velocity = sf::Vector2f(0, 0);
////		}
////	}
////}
//
////	position = tryMove(map, deltaTime);
////
////	body.setPosition(position);
////	barrel.setPosition(position);
////	fireCooldown -= deltaTime;
////}
//
//float Tank::getEvasionChance() const {
//	// Базовый шанс уклонения в зависимости от сложности
//	float baseChance = 0.0f;
//	switch (difficulty) {
//	case Difficulty::Easy: baseChance = 0.3f; break;
//	case Difficulty::Medium: baseChance = 0.5f; break;
//	case Difficulty::Hard: baseChance = 0.85f; break;
//	}
//	return baseChance;
//}
////
////bool Tank::tryEvade(const std::vector<std::unique_ptr<Bullet>>& bullets) {
////	// Разное расстояние реакции для разных сложностей
////	float evasionRadius = 100.0f;
////	switch (difficulty) {
////	case Difficulty::Easy: evasionRadius = 70.0f; break;
////	case Difficulty::Medium: evasionRadius = 100.0f; break;
////	case Difficulty::Hard: evasionRadius = 130.0f; break;
////	}
////
////	// Кулдаун на уклонение (чтобы не дёргаться)
////	static float evadeCooldown = 0.0f;
////	if (evadeCooldown > 0) {
////		evadeCooldown -= 0.016f; // deltaTime примерно
////		return false;
////	}
////
////	for (const auto& bullet : bullets) {
////		if (bullet->isActive() && bullet->getOwner() != this) {
////			sf::Vector2f toBullet = bullet->getPosition() - position;
////			float dist = std::hypot(toBullet.x, toBullet.y);
////
////			// Разная проверка расстояния в зависимости от сложности
////			if (dist < evasionRadius && dist > 0.001f) {
////				// Дополнительный модификатор в зависимости от расстояния
////				float distanceModifier = 1.0f - (dist / evasionRadius);
////
////				// Итоговый шанс с учетом расстояния
////				float finalChance = getEvasionChance() * (0.7f + 0.3f * distanceModifier);
////
////				std::uniform_real_distribution<float> chanceDist(0.0f, 1.0f);
////				if (chanceDist(rng) < finalChance) {
////					botState = BotState::Evade;
////
////					// Сохраняем направление уклонения на время
////					static sf::Vector2f lastEvadeDir;
////					static float evadeTime = 0.0f;
////
////					if (evadeTime <= 0 || chanceDist(rng) < 0.3f) {
////						// Новое направление уклонения
////						sf::Vector2f evadeDir = -toBullet / dist;
////
////						// Разное поведение при уклонении
////						switch (difficulty) {
////						case Difficulty::Easy: {
////							// Простое уклонение прямо от пули
////							lastEvadeDir = evadeDir * moveSpeed * 0.8f;
////							evadeTime = 0.3f; // Короткое уклонение
////							break;
////						}
////						case Difficulty::Medium: {
////							// Случайное отклонение средней силы
////							std::uniform_real_distribution<float> angleDist(-0.25f, 0.25f);
////							float angle = angleDist(rng);
////							lastEvadeDir = sf::Vector2f(
////								evadeDir.x * std::cos(angle) - evadeDir.y * std::sin(angle),
////								evadeDir.x * std::sin(angle) + evadeDir.y * std::cos(angle)
////							) * moveSpeed;
////							evadeTime = 0.5f;
////							break;
////						}
////						case Difficulty::Hard: {
////							// Умное уклонение - предсказываем траекторию
////							sf::Vector2f bulletVel = bullet->getVelocity();
////							if (bulletVel != sf::Vector2f(0, 0)) {
////								bulletVel = bulletVel / std::hypot(bulletVel.x, bulletVel.y);
////								sf::Vector2f perpendicular(-bulletVel.y, bulletVel.x);
////								float side = (chanceDist(rng) < 0.5f) ? -1.0f : 1.0f;
////								lastEvadeDir = (evadeDir * 0.3f + perpendicular * side * 0.7f);
////								float length = std::hypot(lastEvadeDir.x, lastEvadeDir.y);
////								if (length > 0.001f) lastEvadeDir /= length;
////							}
////							lastEvadeDir *= moveSpeed * 1.2f;
////							evadeTime = 0.7f;
////							break;
////						}
////						}
////					}
////
////					velocity = lastEvadeDir;
////					evadeTime -= 0.016f;
////					evadeCooldown = 0.5f; // Кулдаун 0.5 сек
////					return true;
////				}
////			}
////		}
////	}
////	return false;
////}
//
//bool Tank::tryEvade(const std::vector<std::unique_ptr<Bullet>>& bullets) {
//	// Разное расстояние реакции для разных сложностей
//	float baseEvasionRadius = 100.0f;
//	float evasionRadius = baseEvasionRadius * (getRadius() / Config::TANK_RADIUS);
//
//	switch (difficulty) {
//	case Difficulty::Easy: evasionRadius *= 0.7f; break;
//	case Difficulty::Medium: evasionRadius *= 1.0f; break;
//	case Difficulty::Hard: evasionRadius *= 1.3f; break;
//	}
//
//	// Кулдаун на уклонение (чтобы не дёргаться)
//	static float evadeCooldown = 0.0f;
//	if (evadeCooldown > 0) {
//		return false;
//	}
//
//	for (const auto& bullet : bullets) {
//		if (bullet->isActive() && bullet->getOwner() != this) {
//			sf::Vector2f toBullet = bullet->getPosition() - position;
//			float dist = std::hypot(toBullet.x, toBullet.y);
//
//			// Разная проверка расстояния в зависимости от сложности
//			if (dist < evasionRadius && dist > 0.001f) {
//				// Дополнительный модификатор в зависимости от расстояния
//				float distanceModifier = 1.0f - (dist / evasionRadius);
//
//				// Итоговый шанс с учетом расстояния
//				float finalChance = getEvasionChance() * (0.7f + 0.3f * distanceModifier);
//
//				std::uniform_real_distribution<float> chanceDist(0.0f, 1.0f);
//				if (chanceDist(rng) < finalChance) {
//					botState = BotState::Evade;
//
//					// Сохраняем направление уклонения на время
//					static sf::Vector2f lastEvadeDir;
//					static float evadeTime = 0.0f;
//
//					if (evadeTime <= 0 || chanceDist(rng) < 0.3f) {
//						// Новое направление уклонения
//						sf::Vector2f evadeDir = -toBullet / dist;
//
//						// Разное поведение при уклонении
//						switch (difficulty) {
//						case Difficulty::Easy: {
//							// Простое уклонение прямо от пули
//							lastEvadeDir = evadeDir * moveSpeed * 0.8f;
//							evadeTime = 0.3f; // Короткое уклонение
//							break;
//						}
//						case Difficulty::Medium: {
//							// Случайное отклонение средней силы
//							std::uniform_real_distribution<float> angleDist(-0.25f, 0.25f);
//							float angle = angleDist(rng);
//							lastEvadeDir = sf::Vector2f(
//								evadeDir.x * std::cos(angle) - evadeDir.y * std::sin(angle),
//								evadeDir.x * std::sin(angle) + evadeDir.y * std::cos(angle)
//							) * moveSpeed;
//							evadeTime = 0.5f;
//							break;
//						}
//						case Difficulty::Hard: {
//							// Умное уклонение - предсказываем траекторию
//							sf::Vector2f bulletVel = bullet->getVelocity();
//							float bulletSpeed = std::hypot(bulletVel.x, bulletVel.y);
//
//							if (bulletSpeed > 0.001f) {
//								bulletVel = bulletVel / bulletSpeed; // Нормализуем
//								sf::Vector2f perpendicular(-bulletVel.y, bulletVel.x);
//								float side = (chanceDist(rng) < 0.5f) ? -1.0f : 1.0f;
//								lastEvadeDir = (evadeDir * 0.3f + perpendicular * side * 0.7f);
//								float length = std::hypot(lastEvadeDir.x, lastEvadeDir.y);
//								if (length > 0.001f) lastEvadeDir /= length;
//							}
//							else {
//								// Если скорость нулевая, просто уклоняемся от пули
//								lastEvadeDir = evadeDir;
//							}
//							lastEvadeDir *= moveSpeed * 1.2f;
//							evadeTime = 0.7f;
//							break;
//						}
//						}
//					}
//
//					velocity = lastEvadeDir;
//					evadeCooldown = 0.5f; // Кулдаун 0.5 сек
//					return true;
//				}
//			}
//		}
//	}
//	return false;
//}
//
//sf::Vector2f Tank::tryMove(const Map& map, float deltaTime) {
//	sf::Vector2f newPos = position + velocity * deltaTime;
//	if (map.isPassable(newPos, getRadius())) return newPos;
//	sf::Vector2f tryX(position.x + velocity.x * deltaTime, position.y);
//	if (map.isPassable(tryX, getRadius())) return tryX;
//	sf::Vector2f tryY(position.x, position.y + velocity.y * deltaTime);
//	if (map.isPassable(tryY, getRadius())) return tryY;
//	velocity = sf::Vector2f(0, 0);
//	return position;
//}
//
//void Tank::render(sf::RenderWindow& window) {
//	if (isAlive()) {
//		window.draw(body);
//		window.draw(barrel);
//	}
//}
//
//void Tank::shoot(std::vector<std::unique_ptr<Bullet>>& bullets) {
//	// sf::Vector2f direction = sf::Vector2f(std::cos(barrel.getRotation() * 3.14159f / 180), std::sin(barrel.getRotation() * 3.14159f / 180));
//	sf::Vector2f direction = sf::Vector2f(std::cos(barrel.getRotation().asRadians()), std::sin(barrel.getRotation().asRadians()));
//	//auto bullet = std::make_unique<Bullet>(barrel.getPosition(), direction, this);
//	//bullet->setDamage(damage); // Предполагается, что в Bullet добавлен метод setDamage
//	//bullets.push_back(std::move(bullet));
//	Bullet* bullet = nullptr;
//	for (auto& b : bullets) {
//		if (!b->isActive()) {
//			bullet = b.get();
//			break;
//		}
//	}
//	if (!bullet) {
//		bullet = bullets.emplace_back(std::make_unique<Bullet>(barrel.getPosition(), direction, this, damage)).get();
//	}
//	bullet->activate(barrel.getPosition(), direction, this, damage);
//
//	if (audioManager.getSound()) audioManager.playSound("shoot");
//}
//
//bool Tank::takeDamage(float damage) {
//	hp -= damage;
//	return hp <= 0;
//}
//
//void Tank::addXp(float amount) {
//	xp += amount;
//	while (xp >= getXpForNextLevel()) {
//		xp -= getXpForNextLevel();
//		level++;
//		// Сбрасываем флаг выбора апгрейда при получении нового уровня
//		if (level % 5 != 0) {
//			upgradeSelected = false;
//		}
//	}
//}