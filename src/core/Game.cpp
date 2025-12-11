#include "Game.h"
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>
#include <string>
#include <iostream>
#include <random> 
#include "../utils/TankFactory.h"
#include "../utils/PathSmoother.h"
#include "../maps/MapLoader.h"
#include "../ui/MenuManager.h" 

Game::Game(sf::RenderWindow& win)
	: window(win),
	rng(std::random_device{}()),
	state(GameState::MainMenu),
	bulletPool(50),
	map("test"),
	menuManager(win),
	debugText(font, "", 20), // Инициализируем здесь
	statsText(font, "", 16)   // Инициализируем здесь
{
	init();
}

Game::~Game() {
	statsManager.endSession();
	statsManager.saveToFile();
	saveManager.saveSettings();
}

void Game::init() {
	// Загружаем настройки
	auto settings = saveManager.getSettings();

	// Настраиваем окно
	window.setFramerateLimit(settings.maxFPS);

	// Загружаем шрифт
	if (!font.openFromFile("assets/fonts/arial.ttf")) {
		std::cerr << "Failed to load font!" << std::endl;
		window.close();
	}

	// Инициализируем меню
	menuManager.initMenus(font);

	// Инициализируем UI
	initUI();

	// Инициализируем звуки
	initSounds();

	// Настраиваем камеры
	gameView = window.getDefaultView();
	uiView = window.getDefaultView();

	// Запускаем сессию статистики
	statsManager.startSession();
}

void Game::initGame() {
	// Создаем карту с выбранным именем
	currentMapName = menuManager.getMapName();
	map = Map(currentMapName);

	initSpawnPoints(); // Инициализируем точки спавна

	// Создаем игрока
	if (!availableSpawnPoints.empty()) {
		sf::Vector2f spawnPoint = availableSpawnPoints.front();
		availableSpawnPoints.pop();

		player = TankFactory::createTank(
			TankType::Basic,
			spawnPoint,
			true,
			rng,
			audioManager,
			1,
			0.0f
		);
	}

	// Создаем ботов
	for (int i = 0; i < 1; ++i) {
		if (!availableSpawnPoints.empty()) {
			sf::Vector2f spawnPoint = availableSpawnPoints.front();
			availableSpawnPoints.pop();

			auto bot = TankFactory::createTank(
				TankType::Basic,
				spawnPoint,
				false,
				rng,
				audioManager,
				1,
				0.0f
			);

			std::uniform_int_distribution<int> difficultyDist(1, 3);
			Tank::Difficulty diff = static_cast<Tank::Difficulty>(difficultyDist(rng));
			bot->setDifficulty(diff);

			bots.push_back(std::move(bot));
		}
	}

	// Возвращаем точки в очередь для будущих спавнов
	initSpawnPoints();

	// Начинаем игру
	statsManager.gameStarted();
	state = GameState::Playing;
}

void Game::initUI() {
	// Используем конструктор с параметрами
	debugText.setString("");
	debugText.setFillColor(sf::Color::White);
	debugText.setPosition(sf::Vector2f(10, 10));
	debugText.setCharacterSize(20); // Устанавливаем размер, если не задали в конструкторе

	statsText.setString("");
	statsText.setFillColor(sf::Color::Yellow);
	statsText.setPosition(sf::Vector2f(10, 40));
	statsText.setCharacterSize(16); // Устанавливаем размер
}

void Game::initSounds() {
	std::vector<std::pair<std::string, std::string>> soundFiles = {
		{"shoot", "assets/sounds/shoot.wav"},
		{"death", "assets/sounds/death.wav"}
	};

	for (const auto& [name, file] : soundFiles) {
		audioManager.loadSound(name, file);
	}
}

void Game::handleInput(sf::Event& event) {
	if (state == GameState::MainMenu) {
		handleMainMenuInput(event);
	}
	else if (state == GameState::Playing) {
		// Обработка игрового ввода
		if (event.is<sf::Event::KeyPressed>()) {
			auto* keyEvent = event.getIf<sf::Event::KeyPressed>();
			if (keyEvent->code == sf::Keyboard::Key::Escape) {
				// Возврат в главное меню
				resetGame();
				state = GameState::MainMenu;
				return;
			}
			else if (keyEvent->code == sf::Keyboard::Key::F2) {
				isPaused = !isPaused;
			}
			else if (keyEvent->code == sf::Keyboard::Key::F1) {
				showDebugInfo = !showDebugInfo;
			}
		}
	}
	else if (state == GameState::UpgradeMenu) {
		handleUpgradeMenu(event);
	}
}

void Game::handleMainMenuInput(sf::Event& event) {
	// Перенаправляем ввод в менеджер меню
	if (event.is<sf::Event::KeyPressed>()) {
		auto* keyEvent = event.getIf<sf::Event::KeyPressed>();
		menuManager.handleKeyPress(keyEvent->code);
	}
	else if (event.is<sf::Event::MouseMoved>()) {
		auto* mouseEvent = event.getIf<sf::Event::MouseMoved>();
		sf::Vector2f mousePos = window.mapPixelToCoords(mouseEvent->position);  // Используем position
		menuManager.handleMouseMove(mousePos);
	}
	else if (event.is<sf::Event::MouseButtonPressed>()) {
		auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();
		sf::Vector2f mousePos = window.mapPixelToCoords(mouseEvent->position);  // Используем position
		menuManager.handleMouseClick(mousePos);
	}

	// Проверяем, нужно ли начать игру
	if (menuManager.shouldStartGame()) {
		menuManager.resetGameStart();
		initGame();
	}
}

void Game::handleUpgradeMenu(sf::Event& event) {
	if (event.is<sf::Event::MouseButtonPressed>()) {
		auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>();

		if (mouseEvent->button == sf::Mouse::Button::Left) {
			// Важно: используем uiView для преобразования координат!
			sf::Vector2f mousePos = window.mapPixelToCoords(mouseEvent->position, uiView);

			std::cout << "=== Upgrade Menu Click Debug ===" << std::endl;
			std::cout << "Mouse pixel pos: " << mouseEvent->position.x << ", " << mouseEvent->position.y << std::endl;
			std::cout << "Mouse world pos (uiView): " << mousePos.x << ", " << mousePos.y << std::endl;

			// Получаем доступные улучшения для текущего танка
			auto currentType = player->getType();
			auto upgrades = TankFactory::getAvailableUpgrades(currentType);

			std::cout << "Clicked at: " << mousePos.x << ", " << mousePos.y << std::endl;

			for (size_t i = 0; i < upgradeOptions.size() && i < upgrades.size(); ++i) {
				//// Отладочная информация
				//sf::FloatRect bounds = upgradeOptions[i].getGlobalBounds();
				//std::cout << "Text bounds: left=" << bounds.left << ", top=" << bounds.top
				//	<< ", width=" << bounds.size.x << ", height=" << bounds.size.y << std::endl;

				if (upgradeOptions[i].getGlobalBounds().contains(mousePos)) {
					std::cout << "Selected upgrade: " << TankFactory::getTankName(upgrades[i]) << std::endl;
					// Обновляем танк игрока
					upgradePlayerTank(upgrades[i]);
					isUpgradeMenuActive = false;
					state = GameState::Playing;

					// После выбора апгрейда сбрасываем меню
					upgradeOptions.clear();
					return;
				}
			}
		}
	}
	else if (event.is<sf::Event::KeyPressed>()) {
		auto* keyEvent = event.getIf<sf::Event::KeyPressed>();
		if (keyEvent->code == sf::Keyboard::Key::Escape) {
			std::cout << "Upgrade menu cancelled" << std::endl;
			isUpgradeMenuActive = false;
			state = GameState::Playing;
			upgradeOptions.clear();
		}
	}
}

void Game::update(float deltaTime) {
	if (isPaused) return;

	gameTime += deltaTime;

	if (state == GameState::MainMenu) {
		menuManager.update(deltaTime);
	}
	else if (state == GameState::Playing || state == GameState::UpgradeMenu) {
		updateGame(deltaTime);
	}

	// Обновляем статистику времени игры
	statsManager.addPlayTime(deltaTime);
}

void Game::initSpawnPoints() {
	auto allSpawns = map.getSpawnPoints();
	// Перемешиваем точки спавна
	std::shuffle(allSpawns.begin(), allSpawns.end(), rng);

	// Заполняем очередь
	for (const auto& spawn : allSpawns) {
		availableSpawnPoints.push(spawn);
	}
}

void Game::updateGame(float deltaTime) {
	// Обновляем камеру
	updateCamera(deltaTime);

	// Обновляем UI
	updateUI(deltaTime);

	if (!player || !player->isAlive()) {
		gameOver(false);
		return;
	}

	// Получаем позицию курсора В МИРОВЫХ КООРДИНАТАХ
	sf::Vector2i mousePixelPos = sf::Mouse::getPosition(window);
	sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePixelPos, gameView);

	// Обновляем игрока с правильными координатами
	player->update(deltaTime, mouseWorldPos, bulletPool.getBullets(), map, bots);

	// Проверяем, нужно ли показывать меню улучшения
	if (player->needsUpgrade() && !isUpgradeMenuActive && state != GameState::UpgradeMenu) {
		std::cout << "Player reached level " << player->getLevel() << " - showing upgrade menu" << std::endl;
		std::cout << "Current tank type: " << TankFactory::getTankName(player->getType()) << std::endl;
		showUpgradeMenu();
	}

	// Обновляем ботов
	updateBots(deltaTime);

	// Обновляем пули
	bulletPool.update(deltaTime);

	// Проверяем коллизии
	checkCollisions();

	// Удаляем мертвых ботов
	bots.erase(std::remove_if(bots.begin(), bots.end(),
		[](const auto& bot) { return !bot->isAlive(); }), bots.end());

	// Добавляем новых ботов, если нужно
	if (bots.size() < 1) {
		spawnBots(1 - bots.size());
	}
}

void Game::updateBots(float deltaTime) {
	sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

	for (auto& bot : bots) {
		if (bot->isAlive()) {
			bot->update(deltaTime, mousePos, bulletPool.getBullets(), map, bots, player.get());

			// Проверяем апгрейд для ботов
			if (bot->needsUpgrade()) {
				upgradeBotTank(bot.get());
			}
		}
	}
}

void Game::updateCamera(float deltaTime) {
	if (!player) return;

	sf::Vector2f playerPos = player->getPosition();
	gameView.setCenter(playerPos);

	// Используем Rect из SFML 3
	sf::Rect<float> mapBounds({ 0, 0 }, {
		static_cast<float>(map.getWidth() * Config::TILE_SIZE),
		static_cast<float>(map.getHeight() * Config::TILE_SIZE)
		});

	sf::Vector2f viewSize = gameView.getSize();

	// Проверяем, чтобы viewSize не был больше карты
	if (viewSize.x > mapBounds.size.x) {
		// Если view больше карты по ширине, центрируем камеру
		playerPos.x = mapBounds.position.x + mapBounds.size.x / 2;
	}
	else {
		// Иначе используем clamp с проверкой границ
		float minX = mapBounds.position.x + viewSize.x / 2;
		float maxX = mapBounds.position.x + mapBounds.size.x - viewSize.x / 2;

		// Проверяем, чтобы minX <= maxX
		if (minX <= maxX) {
			playerPos.x = std::clamp(playerPos.x, minX, maxX);
		}
		else {
			// Если view больше карты (или почти), центрируем
			playerPos.x = mapBounds.position.x + mapBounds.size.x / 2;
		}
	}

	if (viewSize.y > mapBounds.size.y) {
		// Если view больше карты по высоте, центрируем камеру
		playerPos.y = mapBounds.position.y + mapBounds.size.y / 2;
	}
	else {
		float minY = mapBounds.position.y + viewSize.y / 2;
		float maxY = mapBounds.position.y + mapBounds.size.y - viewSize.y / 2;

		if (minY <= maxY) {
			playerPos.y = std::clamp(playerPos.y, minY, maxY);
		}
		else {
			playerPos.y = mapBounds.position.y + mapBounds.size.y / 2;
		}
	}

	gameView.setCenter(playerPos);
}

void Game::updateUI(float deltaTime) {
	if (!player) return;

	// Обновляем отладочный текст
	std::string debugStr = "Level: " + std::to_string(player->getLevel()) +
		" | XP: " + std::to_string(static_cast<int>(player->getXp())) +
		" | HP: " + std::to_string(static_cast<int>(player->getHp())) +
		"/" + std::to_string(static_cast<int>(player->getMaxHealth())) +
		" | Bots: " + std::to_string(bots.size());

	if (showDebugInfo) {
		debugStr += "\nFPS: " + std::to_string(static_cast<int>(1.0f / deltaTime)) +
			" | Pos: (" + std::to_string(static_cast<int>(player->getPosition().x)) +
			", " + std::to_string(static_cast<int>(player->getPosition().y)) + ")";

		// Добавляем информацию о сложности ботов
		for (size_t i = 0; i < bots.size(); ++i) {
			if (bots[i]->isAlive()) {
				std::string diffStr;
				switch (bots[i]->getDifficulty()) {
				case Tank::Difficulty::Easy: diffStr = "Easy"; break;
				case Tank::Difficulty::Medium: diffStr = "Medium"; break;
				case Tank::Difficulty::Hard: diffStr = "Hard"; break;
				}
				debugStr += "\nBot " + std::to_string(i) + ": " + diffStr;
			}
		}
	}

	debugText.setString(debugStr);

	// Обновляем статистику
	std::string statsStr = "Kills: " + std::to_string(statsManager.getStats().sessionKills) +
		" | Deaths: " + std::to_string(statsManager.getStats().sessionDeaths) +
		" | Time: " + std::to_string(static_cast<int>(gameTime)) + "s";
	statsText.setString(statsStr);
}

void Game::checkCollisions() {
	auto& bullets = bulletPool.getBullets();

	for (auto& bullet : bullets) {
		if (!bullet->isActive()) continue;

		// Коллизии с игроком
		if (player->isAlive()) {
			sf::Vector2f bulletPos = bullet->getPosition();
			sf::Vector2f playerPos = player->getPosition();
			float distance = std::hypot(bulletPos.x - playerPos.x, bulletPos.y - playerPos.y);

			if (distance < player->getRadius() && bullet->getOwner() != player.get()) {
				if (player->takeDamage(bullet->getDamage())) {
					statsManager.addDeath();
					audioManager.playSound("death");
					bullet->setLifetime(0);
					continue;
				}
				bullet->setLifetime(0);
			}
		}

		// Коллизии с ботами
		for (auto& bot : bots) {
			if (bot->isAlive()) {
				sf::Vector2f bulletPos = bullet->getPosition();
				sf::Vector2f botPos = bot->getPosition();
				float distance = std::hypot(bulletPos.x - botPos.x, bulletPos.y - botPos.y);

				if (distance < bot->getRadius() && bullet->getOwner() != bot.get()) {
					if (bot->takeDamage(bullet->getDamage())) {
						if (bullet->getOwner() == player.get()) {
							statsManager.addKill();
							player->addXp(100.0f);
						}
						bullet->setLifetime(0);
						continue;
					}
					bullet->setLifetime(0);
				}
			}
		}

		// Коллизии с картой
		map.checkCollisions(bullets);
	}
}

void Game::showUpgradeMenu() {
	isUpgradeMenuActive = true;
	state = GameState::UpgradeMenu;

	// Получаем доступные улучшения
	auto currentType = player->getType();
	auto upgrades = TankFactory::getAvailableUpgrades(currentType);

	if (upgrades.empty()) {
		std::cout << "No upgrades available! Returning to game." << std::endl;
		player->setUpgradeSelected(true);
		isUpgradeMenuActive = false;
		state = GameState::Playing;
		return;
	}

	// Создаем панель
	upgradePanel.setSize(sf::Vector2f(400, 300));
	upgradePanel.setFillColor(sf::Color(50, 50, 50, 230));
	upgradePanel.setOrigin(sf::Vector2f(200, 150));

	// Создаем опции
	upgradeOptions.clear();

	for (size_t i = 0; i < upgrades.size(); ++i) {
		sf::Text option(font, TankFactory::getTankName(upgrades[i]), 24);
		option.setFillColor(sf::Color::White);

		// Позиционирование будет установлено в renderUpgradeMenu()
		upgradeOptions.push_back(option);
	}
}

void Game::upgradePlayerTank(TankType newType) {
	if (!player) return;

	auto newTank = TankFactory::upgradeTank(player.get(), newType, rng, audioManager);
	player = std::move(newTank);

	// Устанавливаем флаг, что апгрейд был выбран на этом уровне
	player->setUpgradeSelected(true);

	// Если мы апгрейдимся на том же уровне (5), добавляем немного XP 
	// чтобы не попасть в бесконечный цикл
	if (player->getLevel() % 5 == 0) {
		player->addXp(10.0f);
	}

	// Обновляем статистику
	statsManager.levelUp(player->getLevel());
}

void Game::upgradeBotTank(Tank* bot) {
	if (!bot) return;

	auto currentType = bot->getType();
	auto newType = TankFactory::getRandomUpgrade(currentType, rng);

	if (newType != currentType) {
		auto newTank = TankFactory::upgradeTank(bot, newType, rng, audioManager);

		// Устанавливаем флаг, что апгрейд был выбран на этом уровне
		newTank->setUpgradeSelected(true);

		// Добавляем немного XP для бота
		if (newTank->getLevel() % 5 == 0) {
			newTank->addXp(0.0f);
		}

		// Заменяем бота в векторе
		for (auto& b : bots) {
			if (b.get() == bot) {
				b = std::move(newTank);
				break;
			}
		}
	}
}

void Game::spawnBots(int count) {
	for (int i = 0; i < count; ++i) {
		if (!availableSpawnPoints.empty()) {
			sf::Vector2f spawnPoint = availableSpawnPoints.front();
			availableSpawnPoints.pop();

			auto bot = TankFactory::createTank(
				TankType::Basic,
				spawnPoint,
				false,
				rng,
				audioManager,
				1,
				0.0f
			);

			std::uniform_int_distribution<int> difficultyDist(1, 3);
			Tank::Difficulty diff = static_cast<Tank::Difficulty>(difficultyDist(rng));
			bot->setDifficulty(diff);

			bots.push_back(std::move(bot));
		}
	}
}

void Game::gameOver(bool won) {
	statsManager.gameEnded(won);
	resetGame();
	state = GameState::MainMenu;
}

void Game::resetGame() {
	player.reset();
	bots.clear();
	bulletPool = BulletPool(50);
	gameTime = 0.0f;
	isUpgradeMenuActive = false;
	isPaused = false;
	upgradeOptions.clear();
}

//void Game::render() {
//	if (state == GameState::MainMenu) {
//		window.setView(uiView);
//		menuManager.render();
//	}
//	else if (state == GameState::Playing) {
//		// Отрисовываем игровой мир
//		window.setView(gameView);
//		renderGame();
//
//		// Отрисовываем UI
//		window.setView(uiView);
//		renderUI();
//
//		// Отрисовываем меню улучшения, если активно
//		if (isUpgradeMenuActive) {
//			renderUpgradeMenu();
//		}
//
//		// Отрисовываем отладочную информацию
//		if (showDebugInfo) {
//			renderDebugInfo();
//		}
//	}
//}

void Game::render() {
	if (state == GameState::MainMenu) {
		window.setView(uiView);
		menuManager.render();
	}
	else if (state == GameState::Playing || state == GameState::UpgradeMenu) {
		// Отрисовываем игровой мир с gameView
		window.setView(gameView);
		renderGame();

		// Отрисовываем отладочную информацию тоже с gameView
		if (showDebugInfo) {
			renderDebugInfo();
		}

		// Переключаемся на UI вид для интерфейса
		window.setView(uiView);
		renderUI();

		// Отрисовываем меню улучшения, если активно
		if (state == GameState::UpgradeMenu) {
			renderUpgradeMenu();
		}
	}
}

void Game::renderGame() {
	map.render(window);

	if (player) {
		player->render(window);
	}

	for (auto& bot : bots) {
		bot->render(window);
	}

	bulletPool.render(window);
}

void Game::renderUI() {
	window.draw(debugText);
	window.draw(statsText);
}

void Game::renderUpgradeMenu() {
	// Получаем текущий центр UI View
	sf::Vector2f viewCenter = uiView.getCenter();
	sf::Vector2f viewSize = uiView.getSize();

	// Позиционируем панель по центру экрана
	upgradePanel.setPosition(viewCenter);
	window.draw(upgradePanel);

	// Отрисовываем заголовок
	sf::Text title(font, "CHOOSE UPGRADE", 32);
	title.setFillColor(sf::Color::Yellow);
	sf::FloatRect titleBounds = title.getLocalBounds();
	title.setOrigin(sf::Vector2f(titleBounds.size.x / 2, titleBounds.size.y / 2));
	title.setPosition(sf::Vector2f(viewCenter.x, viewCenter.y - 120));
	window.draw(title);

	// Отрисовываем опции и обновляем их позиции в векторе
	for (size_t i = 0; i < upgradeOptions.size(); ++i) {
		sf::Text& option = upgradeOptions[i]; // Работаем с ссылкой, чтобы изменить в векторе

		// Устанавливаем позицию
		sf::FloatRect bounds = option.getLocalBounds();
		option.setOrigin(sf::Vector2f(bounds.size.x / 2, bounds.size.y / 2));
		option.setPosition(sf::Vector2f(viewCenter.x, viewCenter.y - 50 + i * 50));

		// Подсветка при наведении
		sf::Vector2i mousePos = sf::Mouse::getPosition(window);
		sf::Vector2f mouseWorldPos = window.mapPixelToCoords(mousePos, uiView);
		if (option.getGlobalBounds().contains(mouseWorldPos)) {
			option.setFillColor(sf::Color::Yellow);
		}
		else {
			option.setFillColor(sf::Color::White);
		}

		window.draw(option);
	}
}

void Game::renderDebugInfo() {
	// Отображаем сглаженные пути ботов
	for (auto& bot : bots) {
		if (!bot->patrolPath.empty()) {
			for (const auto& point : bot->patrolPath) {
				sf::CircleShape marker(5);
				marker.setFillColor(sf::Color::Blue);
				marker.setOrigin({ 5, 5 }); // Центрируем
				marker.setPosition(point);
				window.draw(marker);
			}
		}
	}

	// Отображаем полные пути ботов
	for (auto& bot : bots) {
		if (!bot->fullPatrolPath.empty()) {
			for (const auto& point : bot->fullPatrolPath) {
				sf::CircleShape marker(3);
				marker.setFillColor(sf::Color::Green);
				marker.setOrigin({ 3, 3 }); // Центрируем
				marker.setPosition(point);
				window.draw(marker);
			}
		}
	}

	// Также можно добавить линии между точками для лучшей визуализации
	for (auto& bot : bots) {
		if (!bot->patrolPath.empty()) {
			for (size_t i = 0; i < bot->patrolPath.size() - 1; ++i) {
				// Используем массив фиксированного размера или вектор
				std::array<sf::Vertex, 2> line = {
					sf::Vertex{bot->patrolPath[i], sf::Color::Blue},
					sf::Vertex{bot->patrolPath[i + 1], sf::Color::Blue}
				};
				window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
			}
		}

		if (!bot->fullPatrolPath.empty()) {
			for (size_t i = 0; i < bot->fullPatrolPath.size() - 1; ++i) {
				std::array<sf::Vertex, 2> line = {
					sf::Vertex{bot->fullPatrolPath[i], sf::Color::Green},
					sf::Vertex{bot->fullPatrolPath[i + 1], sf::Color::Green}
				};
				window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
			}
		}
	}
}