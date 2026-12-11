#include <iostream>

#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Text.hpp"

#define YELLOW sf::Color(215, 215, 0)
#define RED sf::Color(215, 0, 0)
#define ORANGE sf::Color(215, 105, 30)
#define GREEN sf::Color(20, 200, 50)

constexpr int rows{20};
constexpr int cols{20};
constexpr int cell_size{20};

namespace {
    enum class Direction {
        Left = -1,
        Right = 1,
        Up = -2,
        Down = 2
    };
}

static std::vector colors = {
    RED, YELLOW, ORANGE, GREEN
};

static void move_apple(sf::RectangleShape& apple) {
    auto x = static_cast<float>((rand() % cols) * cell_size);
    auto y = static_cast<float>((rand() % rows) * cell_size);
    const auto color = colors[(rand() % colors.size())];
    apple.setPosition({x, y});
    apple.setFillColor(color);
}

int main() {
    uint16_t window_width       = cols * cell_size;
    uint16_t window_height      = rows * cell_size;

    static bool game_over = false;

    sf::RenderWindow window(sf::VideoMode({window_width, window_height}), "My window");
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(10);

    int score_value = 0;
    const sf::Font arial(ASSETS_PATH "fonts/arial.ttf");
    sf::Text score_text(arial);
    score_text.setCharacterSize(18);
    score_text.setPosition({20, 20});
    score_text.setFillColor(sf::Color::Yellow);
    score_text.setString("Score: 0");

    auto snake_element = sf::RectangleShape({cell_size, cell_size});
    snake_element.setFillColor(sf::Color::Green);
    snake_element.setOutlineColor(sf::Color::Black);
    snake_element.setOutlineThickness(-1);

    std::vector<std::unique_ptr<sf::RectangleShape>> snake_elements;

    constexpr int start_length = 3;
    constexpr sf::Vector2f start_position = {5 * cell_size, 5 * cell_size};
    for (int i = 0; i < start_length; i++) {
        snake_element.setPosition(start_position);
        snake_elements.push_back(std::make_unique<sf::RectangleShape>(snake_element));
    }

    sf::RectangleShape* snake_head = snake_elements.front().get();
    sf::RectangleShape* snake_tail = snake_elements.back().get();

    const auto apple = std::make_unique<sf::RectangleShape>(sf::Vector2f( cell_size, cell_size));
    apple->setFillColor(sf::Color::Red);
    move_apple(*apple);

    Direction requested_direction{Direction::Right};
    Direction current_direction{Direction::Right};

    while (window.isOpen()) {

        // Event Loop
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (event->is<sf::Event::KeyPressed>()) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
                    requested_direction = Direction::Right;
                } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
                    requested_direction = Direction::Left;
                } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
                    requested_direction = Direction::Up;
                } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
                    requested_direction = Direction::Down;
                }
            }
        }

        if (game_over) {
            return 0;
        }

        // Get the head position
        const sf::Vector2f head_position = snake_head->getPosition();
        // Move the tail to the head position + offset
        const sf::Vector2f tail_position = snake_tail->getPosition();
        snake_tail->setPosition(head_position);
        // Validate the requested direction to prevent 180 degree turns
        if (static_cast<int>(requested_direction) != -static_cast<int>(current_direction))
            current_direction = requested_direction;

        // Calculate the movement vector
        sf::Vector2f movement_vector{ 0, 0 };
        switch (current_direction) {
            case Direction::Left:
                movement_vector = { -1 * cell_size, 0 };
                break;
            case Direction::Right:
                movement_vector = { 1 * cell_size, 0 };
                break;
            case Direction::Up:
                movement_vector = { 0, -1 * cell_size };
                break;
            case Direction::Down:
                movement_vector = { 0, 1 * cell_size };
                break;
            default:
                break;
        };
        snake_tail->move(movement_vector);

        // Swap places of head and tail within the snake_elements vector
        std::rotate(snake_elements.rbegin(), snake_elements.rbegin() + 1, snake_elements.rend());

        // Reassign the head
        snake_head = snake_elements.front().get();

        // Apple collision, so we create a new segment
        if (snake_head->getPosition() == apple->getPosition() ) {
            move_apple(*apple);
            auto new_element = sf::RectangleShape({cell_size, cell_size});
            new_element.setFillColor(sf::Color::Green);
            new_element.setOutlineColor(sf::Color::Black);
            new_element.setOutlineThickness(-1);
            new_element.setPosition(tail_position);
            snake_elements.push_back(std::make_unique<sf::RectangleShape>(new_element));
            score_value += 10;
            std::string score_value_string = std::to_string(score_value);
            score_text.setString("Score: " + score_value_string);
        }

        // Get the new segment as tail
        snake_tail = snake_elements.back().get();

        // Out of bounds check
        if (snake_head->getPosition().x < 0
            || snake_head->getPosition().x >= cols * cell_size
            || snake_head->getPosition().y < 0
            || snake_head->getPosition().y >= rows * cell_size
        ) game_over = true;

        // Self collision check (after everything else)
        for (int i = 0; i < snake_elements.size(); i++) {
            if (snake_head->getGlobalBounds().findIntersection(
                snake_elements[i]->getGlobalBounds())
                && i != 0) {
                game_over = true;
            }
        }

        window.clear(sf::Color::Black);
        window.draw(*apple);

        for (const auto& element : snake_elements) {
            window.draw(*element);
        }

        window.draw(score_text); // draw text last so it stays on top

        window.display();
    }
}
