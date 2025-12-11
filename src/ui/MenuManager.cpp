#include "MenuManager.h"
#include <iostream>

MenuManager::MenuManager(sf::RenderWindow& window) : window(window), choosedMapName("Maze") {}

void MenuManager::initMenus(sf::Font& fontRef) {
	font = &fontRef;

	menus.clear();
	menuTitles.clear();
	menuBackgrounds.clear();

	initMainMenu();
	initGameModeMenu();
	initSettingsMenu();
	initStatsMenu();
	initUpgradeMenu();
	initMapSelectionMenu();
}

void MenuManager::setCurrentMenu(MenuType type) {
	currentMenu = type;
}

void MenuManager::handleKeyPress(sf::Keyboard::Key key) {
	auto& items = menus[currentMenu];

	if (items.empty()) return;

	int selectedIndex = -1;
	for (size_t i = 0; i < items.size(); ++i) {
		if (items[i].isSelected && items[i].isEnabled) {
			selectedIndex = static_cast<int>(i);
			break;
		}
	}

	if (key == sf::Keyboard::Key::Up || key == sf::Keyboard::Key::W) {
		if (selectedIndex > 0) {
			items[selectedIndex].isSelected = false;
			items[selectedIndex - 1].isSelected = true;
		}
	}
	else if (key == sf::Keyboard::Key::Down || key == sf::Keyboard::Key::S) {
		if (selectedIndex < static_cast<int>(items.size()) - 1) {
			items[selectedIndex].isSelected = false;
			items[selectedIndex + 1].isSelected = true;
		}
	}
	else if (key == sf::Keyboard::Key::Enter || key == sf::Keyboard::Key::Space) {
		if (selectedIndex >= 0) {
			executeMenuItem(items[selectedIndex]);
		}
	}
	else if (key == sf::Keyboard::Key::Escape) {
		if (currentMenu != MenuType::MainMenu && currentMenu != MenuType::UpgradeMenu) {
			currentMenu = MenuType::MainMenu;
		}
	}
}

void MenuManager::handleMouseMove(const sf::Vector2f& mousePos) {
	auto& items = menus[currentMenu];

	for (auto& item : items) {
		if (item.isEnabled && item.sfText->getGlobalBounds().contains(mousePos)) {
			item.isSelected = true;
		}
		else {
			item.isSelected = false;
		}
	}
}

void MenuManager::handleMouseClick(const sf::Vector2f& mousePos) {
	auto& items = menus[currentMenu];

	for (auto& item : items) {
		if (item.isEnabled && item.sfText->getGlobalBounds().contains(mousePos)) {
			executeMenuItem(item);
			break;
		}
	}
}

void MenuManager::update(float deltaTime) {
	// Анимация пульсации выбранного элемента
	selectionPulse += pulseSpeed * deltaTime;
	if (selectionPulse > 2 * 3.14159f) {
		selectionPulse -= 2 * 3.14159f;
	}

	updateSelectionVisuals();
}
void MenuManager::render() {
	// Отрисовываем фон меню
	auto bgIt = menuBackgrounds.find(currentMenu);
	if (bgIt != menuBackgrounds.end()) {
		window.draw(bgIt->second);  // Используем итератор вместо operator[]
	}

	// Отрисовываем заголовок
	auto titleIt = menuTitles.find(currentMenu);
	if (titleIt != menuTitles.end()) {
		window.draw(*titleIt->second);  // Используем итератор вместо operator[]
	}

	// Отрисовываем элементы меню
	auto& items = menus[currentMenu];
	for (const auto& item : items) {
		if (item.isEnabled) {
			window.draw(*item.sfText);
		}
	}

	// Отрисовываем статистику, если нужно
	if (currentMenu == MenuType::StatsMenu) {
		for (const auto& text : statsTexts) {
			window.draw(text);
		}
	}
}

void MenuManager::setStatsText(const std::vector<std::string>& stats) {
	statsTexts.clear();

	float startY = 200.0f;
	float spacing = 30.0f;

	for (size_t i = 0; i < stats.size(); ++i) {
		sf::Text text(*font, stats[i], 20);
		text.setFillColor(sf::Color::White);
		text.setPosition(sf::Vector2f(100.0f, startY + i * spacing));
		statsTexts.push_back(text);
	}
}

void MenuManager::setUpgradeOptions(const std::vector<std::string>& options,
	const std::vector<std::function<void()>>& actions) {
	menus[MenuType::UpgradeMenu].clear();

	for (size_t i = 0; i < options.size(); ++i) {
		createMenuItem(MenuType::UpgradeMenu, options[i],
			actions[i], true);
	}
}

void MenuManager::initMainMenu() {
	// Фон
	sf::RectangleShape background(sf::Vector2f(800, 600));
	background.setFillColor(sf::Color(0, 0, 0, 200));
	background.setPosition(sf::Vector2f(100, 100));
	menuBackgrounds[MenuType::MainMenu] = background;

	// Заголовок
	auto title = std::make_unique<sf::Text>(*font, "TANK.IO", 64);
	title->setFillColor(sf::Color::Yellow);
	centerText(*title, -150);
	menuTitles[MenuType::MainMenu] = std::move(title);

	// Элементы меню
	createMenuItem(MenuType::MainMenu, "PLAY", [this]() {
		currentMenu = MenuType::GameModeMenu;
		});

	createMenuItem(MenuType::MainMenu, "SETTINGS", [this]() {
		currentMenu = MenuType::SettingsMenu;
		});

	createMenuItem(MenuType::MainMenu, "STATS", [this]() {
		currentMenu = MenuType::StatsMenu;
		});

	createMenuItem(MenuType::MainMenu, "EXIT", [this]() {
		window.close();
		});

	// Выбираем первый элемент
	if (!menus[MenuType::MainMenu].empty()) {
		menus[MenuType::MainMenu][0].isSelected = true;
	}
}

void MenuManager::initMapSelectionMenu() {
	// Фон
	sf::RectangleShape background(sf::Vector2f(800, 600));
	background.setFillColor(sf::Color(0, 0, 0, 200));
	background.setPosition(sf::Vector2f(100, 100));
	menuBackgrounds[MenuType::MapSelectionMenu] = background;

	// Заголовок
	auto title = std::make_unique<sf::Text>(*font, "SELECT MAP", 48);
	title->setFillColor(sf::Color::Yellow);
	centerText(*title, -150);
	menuTitles[MenuType::MapSelectionMenu] = std::move(title);

	// Элементы меню - доступные карты
	createMenuItem(MenuType::MapSelectionMenu, "MAZE", [this]() {
		choosedMapName = "Maze";
		startGame = true;
		currentMenu = MenuType::MainMenu;
		});

	createMenuItem(MenuType::MapSelectionMenu, "TEST", [this]() {
		choosedMapName = "Test";
		startGame = true;
		currentMenu = MenuType::MainMenu;
		});

	createMenuItem(MenuType::MapSelectionMenu, "SHIELD STONE", [this]() {
		choosedMapName = "ShieldStone";
		startGame = true;
		currentMenu = MenuType::MainMenu;
		});

	createMenuItem(MenuType::MapSelectionMenu, "BACK", [this]() {
		currentMenu = MenuType::GameModeMenu;
		});

	// Выбираем первый элемент
	if (!menus[MenuType::MapSelectionMenu].empty()) {
		menus[MenuType::MapSelectionMenu][0].isSelected = true;
	}
}

void MenuManager::initGameModeMenu() {
	// Фон
	sf::RectangleShape background(sf::Vector2f(800, 600));
	background.setFillColor(sf::Color(0, 0, 0, 200));
	background.setPosition(sf::Vector2f(100, 100));
	menuBackgrounds[MenuType::GameModeMenu] = background;

	// Заголовок
	auto title = std::make_unique<sf::Text>(*font, "GAME MODES", 48);
	title->setFillColor(sf::Color::Yellow);
	centerText(*title, -150);
	menuTitles[MenuType::GameModeMenu] = std::move(title);

	// Элементы меню
	createMenuItem(MenuType::GameModeMenu, "COMMON GAME", [this]() {
		// Переходим к выбору карты
		currentMenu = MenuType::MapSelectionMenu;
		});

	createMenuItem(MenuType::GameModeMenu, "DEATH MATCH (soon)", []() {
		// Режим в разработке
		}, false);

	createMenuItem(MenuType::GameModeMenu, "FLAG CAPTURE (soon)", []() {
		// Режим в разработке
		}, false);

	createMenuItem(MenuType::GameModeMenu, "BACK", [this]() {
		currentMenu = MenuType::MainMenu;
		});
}


void MenuManager::initSettingsMenu() {
	// Фон
	sf::RectangleShape background(sf::Vector2f(800, 600));
	background.setFillColor(sf::Color(0, 0, 0, 200));
	background.setPosition(sf::Vector2f(100, 100));
	menuBackgrounds[MenuType::SettingsMenu] = background;

	// Заголовок
	auto title = std::make_unique<sf::Text>(*font, "SETTINGS", 48);
	title->setFillColor(sf::Color::Yellow);
	centerText(*title, -150);
	menuTitles[MenuType::SettingsMenu] = std::move(title);

	// Элементы меню
	createMenuItem(MenuType::SettingsMenu, "RESOLUTION: 1920x1080", []() {
		// Переключение разрешения
		});

	createMenuItem(MenuType::SettingsMenu, "SOUND: ON", []() {
		// Переключение звука
		});

	createMenuItem(MenuType::SettingsMenu, "VOLUME: 100%", []() {
		// Регулировка громкости
		});

	createMenuItem(MenuType::SettingsMenu, "SETTINGS RESET", []() {
		// Сброс настроек
		});

	createMenuItem(MenuType::SettingsMenu, "SAVE AND EXIT", [this]() {
		currentMenu = MenuType::MainMenu;
		});
}


void MenuManager::initStatsMenu() {
	// Фон
	sf::RectangleShape background(sf::Vector2f(800, 600));
	background.setFillColor(sf::Color(0, 0, 0, 200));
	background.setPosition(sf::Vector2f(100, 100));
	menuBackgrounds[MenuType::StatsMenu] = background;

	// Заголовок
	auto title = std::make_unique<sf::Text>(*font, "STATS", 48);
	title->setFillColor(sf::Color::Yellow);
	centerText(*title, -200);
	menuTitles[MenuType::StatsMenu] = std::move(title);

	// Элементы меню
	createMenuItem(MenuType::StatsMenu, "ALL STATS", []() {
		// Показывает общую статистику
		});

	createMenuItem(MenuType::StatsMenu, "SESSION STATS", []() {
		// Показывает статистику сессии
		});

	createMenuItem(MenuType::StatsMenu, "STATS RESET", []() {
		// Сброс статистики
		});

	createMenuItem(MenuType::StatsMenu, "BACK", [this]() {
		currentMenu = MenuType::MainMenu;
		});
}

void MenuManager::initUpgradeMenu() {
	// Фон
	sf::RectangleShape background(sf::Vector2f(800, 600));
	background.setFillColor(sf::Color(0, 0, 0, 200));
	background.setPosition(sf::Vector2f(100, 100));
	menuBackgrounds[MenuType::UpgradeMenu] = background;

	// Заголовок
	auto title = std::make_unique<sf::Text>(*font, "TANK UPGRADE", 48);
	title->setFillColor(sf::Color::Yellow);
	centerText(*title, -200);
	menuTitles[MenuType::UpgradeMenu] = std::move(title);
}

void MenuManager::updateSelectionVisuals() {
	auto& items = menus[currentMenu];

	for (auto& item : items) {
		if (item.isSelected && item.isEnabled) {
			// Пульсирующий эффект
			float pulse = std::sin(selectionPulse) * 0.3f + 0.7f;
			item.sfText->setFillColor(sf::Color(255, 255, 0, 255));
			item.sfText->setScale({ 1.0f + pulse * 0.1f, 1.0f + pulse * 0.1f });
		}
		else if (item.isEnabled) {
			item.sfText->setFillColor(sf::Color::White);
			item.sfText->setScale({ 1.0f, 1.0f });
		}
		else {
			item.sfText->setFillColor(sf::Color(100, 100, 100, 255));
			item.sfText->setScale({ 1.0f, 1.0f });
		}
	}
}


void MenuManager::executeMenuItem(MenuItem& item) {
	if (item.isEnabled && item.action) {
		item.action();
	}
}

void MenuManager::centerText(sf::Text& text, float yOffset) {
	sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin({ bounds.position.x + bounds.size.x / 2.0f,
					bounds.position.y + bounds.size.y / 2.0f });
	text.setPosition({ window.getSize().x / 2.0f,
					  window.getSize().y / 2.0f + yOffset });
}


//void MenuManager::addMapSelection() {
//	// Заглушка
//	choosedMapName = "Maze";
//	// Создайте меню выбора карты
//	// При выборе карты сохраняйте ее название и передавайте в Game
//}


void MenuManager::createMenuItem(MenuType type, const std::string& textStr,
	std::function<void()> action, bool enabled) {
	if (!font) {
		std::cerr << "Error: Font not loaded in MenuManager!" << std::endl;
		return;
	}

	menus[type].emplace_back(textStr, *font, 32, action, enabled);

	MenuItem& item = menus[type].back();

	size_t index = menus[type].size() - 1;
	float startY = 300.0f;
	float spacing = 50.0f;

	item.sfText->setPosition({ window.getSize().x / 2.0f, startY + index * spacing });

	sf::FloatRect textRect = item.sfText->getLocalBounds();
	item.sfText->setOrigin({ textRect.position.x + textRect.size.x / 2.0f,
							textRect.position.y });
	item.sfText->setPosition({ window.getSize().x / 2.0f, startY + index * spacing });
}