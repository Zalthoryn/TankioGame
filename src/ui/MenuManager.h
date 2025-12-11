#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <functional>
#include <memory>
#include <unordered_map>

struct MenuItem {
	std::string text;
	std::unique_ptr<sf::Text> sfText;
	std::function<void()> action;
	bool isSelected = false;
	bool isEnabled = true;

	MenuItem() = delete;

	MenuItem(const std::string& t, const sf::Font& font, unsigned int size = 32,
		std::function<void()> a = nullptr, bool enabled = true)
		: text(t)
		, sfText(std::make_unique<sf::Text>(font, t, size))
		, action(std::move(a))
		, isEnabled(enabled)
	{
		sfText->setFillColor(sf::Color::White);
	}

	MenuItem(const MenuItem&) = delete;
	MenuItem& operator=(const MenuItem&) = delete;

	MenuItem(MenuItem&&) noexcept = default;
	MenuItem& operator=(MenuItem&&) noexcept = default;
};

class MenuManager {
public:
	MenuManager(sf::RenderWindow& window);

	enum class MenuType {
		MainMenu,
		GameModeMenu,
		SettingsMenu,
		StatsMenu,
		UpgradeMenu,
		PauseMenu,
		MapSelectionMenu
	};

	void initMenus(sf::Font& font);

	void setCurrentMenu(MenuType type);
	MenuType getCurrentMenu() const { return currentMenu; }

	void handleKeyPress(sf::Keyboard::Key key);
	void handleMouseMove(const sf::Vector2f& mousePos);
	void handleMouseClick(const sf::Vector2f& mousePos);

	void update(float deltaTime);
	void render();

	std::string getMapName() { return choosedMapName; }

	bool isInMenu() const { return currentMenu != MenuType::MainMenu; }
	bool shouldStartGame() const { return startGame; }
	void resetGameStart() { startGame = false; }

	void setStatsText(const std::vector<std::string>& stats);
	void setUpgradeOptions(const std::vector<std::string>& options,
		const std::vector<std::function<void()>>& actions);

private:
	sf::RenderWindow& window;
	sf::Font* font = nullptr;
	MenuType currentMenu = MenuType::MainMenu;
	bool startGame = false;

	std::unordered_map<MenuType, std::vector<MenuItem>> menus;
	std::unordered_map<MenuType, std::unique_ptr<sf::Text>> menuTitles;  // Изменено на unique_ptr
	std::unordered_map<MenuType, sf::RectangleShape> menuBackgrounds;

	std::vector<sf::Text> statsTexts;

	std::string choosedMapName;

	float selectionPulse = 0.0f;
	const float pulseSpeed = 3.0f;

	void initMainMenu();
	void initGameModeMenu();
	void initSettingsMenu();
	void initStatsMenu();
	void initUpgradeMenu();
	void initMapSelectionMenu();

	void updateSelectionVisuals();
	void executeMenuItem(MenuItem& item);

	void centerText(sf::Text& text, float yOffset = 0.0f);
	void createMenuItem(MenuType type, const std::string& text,
		std::function<void()> action, bool enabled = true);
};