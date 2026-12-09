```cpp
#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Text.hpp"

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My window");
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(240);

    std::vector<std::unique_ptr<sf::Drawable>> drawables;       // this is a vector of smart pointers (unique_ptr)
    std::vector<sf::Drawable*> drawables_two;                   // this is just a vector of raw pointers

    sf::Font font(ASSETS_PATH "fonts/arial.ttf");
    sf::Text text(font);
    text.setString("Hello, world!");
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::Blue);
    text.setPosition({100, 100});
    text.setStyle(sf::Text::Bold | sf::Text::Italic);
    
    drawables.push_back(std::make_unique<sf::Text>(std::move(text)));       // this moves the ownership to the vector
    drawables.push_back(std::make_unique<sf::Text>(text));                  // this creates a copy!
    drawables_two.push_back(&text);                                           // does not affect the ownership

    sf::CircleShape shape(50.f);
    shape.setFillColor(sf::Color::Green);
    drawables.push_back(std::make_unique<sf::CircleShape>(std::move(shape)));

    while (window.isOpen()) {
        // Close if close is requested
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }



        window.clear(sf::Color::Black);

        for (const auto& drawable : drawables) {
            window.draw(*drawable);
        }

        window.display();
    }
}

```