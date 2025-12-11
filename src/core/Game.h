#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "GameState.h"
#include "../managers/AudioManager.h"
#include "../entities/Tank.h"
#include "../entities/Bullet.h"
#include "../entities/BulletPool.h"
#include "../maps/Map.h"
#include "../managers/StatsManager.h"
#include "../managers/SaveManager.h"
#include "../ui/MenuManager.h"
#include "../utils/TankFactory.h"
#include <vector>
#include <memory>
#include <random>
#include <queue>

class Game {
public:
	Game(sf::RenderWindow& win);
	~Game();

	void handleInput(sf::Event& event);
	void update(float deltaTime);
	void render();

private:
	std::string currentMapName = "Maze";

	std::queue<sf::Vector2f> availableSpawnPoints;
	void initSpawnPoints();

	// Основные компоненты
	sf::RenderWindow& window;
	std::mt19937 rng;
	GameState state;

	// Менеджеры
	StatsManager statsManager;
	SaveManager saveManager;
	MenuManager menuManager;
	AudioManager audioManager;

	// Игровые объекты
	BulletPool bulletPool;
	std::unique_ptr<Tank> player;
	std::vector<std::unique_ptr<Tank>> bots;
	Map map;

	// Камеры
	sf::View gameView;
	sf::View uiView;

	// UI элементы
	sf::Font font;
	sf::Text debugText;
	sf::Text statsText;
	sf::RectangleShape upgradePanel;
	std::vector<sf::Text> upgradeOptions;

	// Флаги состояния
	bool isUpgradeMenuActive = false;
	bool isPaused = false;
	bool showDebugInfo = false;

	// Таймеры
	float gameTime = 0.0f;
	float upgradeMenuTimer = 0.0f;

	// Инициализация
	void init();
	void initGame();
	void initUI();
	void initSounds();

	// Обработка меню
	void handleMainMenuInput(sf::Event& event);
	void handleGameModeMenu();
	void handleSettingsMenu();
	void handleStatsMenu();
	void handleUpgradeMenu(sf::Event& event);

	// Игровая логика
	void updateGame(float deltaTime);
	void updateBots(float deltaTime);
	void updateCamera(float deltaTime);
	void updateUI(float deltaTime);

	// Коллизии
	void checkCollisions();
	void handlePlayerCollision(Tank* player, Bullet* bullet);
	void handleBotCollision(Tank* bot, Bullet* bullet);

	// Система прокачки
	void showUpgradeMenu();
	void hideUpgradeMenu();
	void upgradePlayerTank(TankType newType);
	void upgradeBotTank(Tank* bot);

	// Вспомогательные методы
	void spawnBots(int count);
	void resetGame();
	void gameOver(bool won);

	// Отрисовка
	void renderGame();
	void renderUI();
	void renderUpgradeMenu();
	void renderDebugInfo();
};