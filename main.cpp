#include <SFML/Graphics.hpp>
#include "src/core/Game.h"
#include <random> 

int main() {
	// Загружаем настройки
	SaveManager saveManager;
	auto settings = saveManager.getSettings();

	// Создаем окно с сохраненными настройками
	sf::RenderWindow window(
		sf::VideoMode({ static_cast<unsigned int>(settings.windowWidth),
					  static_cast<unsigned int>(settings.windowHeight) }),
		"Tank.io",
		settings.fullscreen ? sf::State::Fullscreen : sf::State::Windowed
	);

	window.setFramerateLimit(settings.maxFPS);

	// Создаем игру
	Game game(window);

	sf::Clock clock;
	while (window.isOpen()) {
		float deltaTime = clock.restart().asSeconds();

		// Обработка событий
		while (auto event = window.pollEvent()) {
			if (event) {
				if (event->is<sf::Event::Closed>()) {
					window.close();
				}
				game.handleInput(*event);
			}
		}

		// Обновление игры
		game.update(deltaTime);

		// Отрисовка
		window.clear(sf::Color::Black);
		game.render();
		window.display();
	}

	// Сохраняем настройки перед выходом
	saveManager.saveSettings();

	return 0;
}