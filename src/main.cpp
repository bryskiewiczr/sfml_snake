#include <iostream>

#include "SFML/Graphics/CircleShape.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/Font.hpp"
#include "SFML/Graphics/RenderWindow.hpp"
#include "SFML/Graphics/Text.hpp"


/*
 * TODO: Clean up the code because right now this is just a work in progress mess. God bless C++.
 * TODO: Snake Body: Store the snake as a list of (x, y) coordinates where index 0 is the head.
 * TODO: Movement: On each tick, add a new head position in the current direction and remove the last tail segment—unless the snake eats food, in which case you keep the tail so it grows.
 * TODO: Input Guard: Listen for arrow or WASD keys, and block direct 180-degree reversals (like going left immediately while moving right) so the snake does not instantly run into its own neck.
 **/

constexpr int rows{20};
constexpr int cols{20};
constexpr int cell_size{20};


enum class Direction {
    Left,
    Right,
    Up,
    Down,
    None
};

struct Point {
    float x{x * cell_size};
    float y{y * cell_size};

    Point(float x, float y) : x{x * cell_size}, y{y * cell_size} {
    }
};


static float get_delta_time(sf::Clock& clock) {
    return clock.restart().asSeconds();
}


void move_apple(sf::RectangleShape& apple) {
    auto x = static_cast<float>((rand() % cols) * cell_size);
    auto y = static_cast<float>((rand() % rows) * cell_size);
    apple.setPosition({x, y});
}


static sf::Vector2i get_direction(Direction& direction) {
    sf::Vector2i movement_direction{0, 0};
    switch (direction) {
        case Direction::Left:
            movement_direction = {-1, 0};
            break;
        case Direction::Right:
            movement_direction = {1, 0};
            break;
        case Direction::Up:
            movement_direction = {0, -1};
            break;
        case Direction::Down:
            movement_direction = {0, 1};
            break;
        default:
            break;
    }
    return movement_direction;
}


int main() {


    uint16_t window_width       = cols * cell_size;
    uint16_t window_height      = rows * cell_size;

    sf::RenderWindow window(sf::VideoMode({window_width, window_height}), "My window");
    window.setVerticalSyncEnabled(true);
    window.setFramerateLimit(10);



    std::vector<std::unique_ptr<sf::Drawable>> drawables;
    auto square = std::make_unique<sf::RectangleShape>(sf::Vector2f(cell_size, cell_size));
    square->setFillColor(sf::Color::Green);
    Point start_point = {1, 1};
    square->setPosition({start_point.x, start_point.y});
    sf::RectangleShape* snake_head = square.get();
    drawables.push_back(std::move(square));


    std::vector<std::unique_ptr<sf::Vector2f>> snake_positions;

    auto apple = std::make_unique<sf::RectangleShape>(sf::Vector2f(cell_size, cell_size));
    apple->setFillColor(sf::Color::Red);
    move_apple(*apple);
    std::unique_ptr<sf::RectangleShape>::pointer apple_ptr = apple.get();
    drawables.push_back(std::move(apple));

    sf::Clock clock;
    Direction direction{Direction::Right};

    while (window.isOpen()) {
        // Close if close is requested
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        float delta_time = get_delta_time(clock);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            direction = Direction::Right;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            direction = Direction::Left;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
            direction = Direction::Up;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
            direction = Direction::Down;
        }

        sf::Vector2i movement_direction = get_direction(direction);
        Point new_position = Point(
            (snake_head->getPosition().x / cell_size) + movement_direction.x,
            (snake_head->getPosition().y / cell_size) + movement_direction.y
        );
        snake_head->setPosition({new_position.x, new_position.y});

        if (snake_head->getPosition() == apple_ptr->getPosition()) {
            move_apple(*apple_ptr);
        }

        window.clear(sf::Color::Black);
        for (const auto& drawable : drawables) {
            window.draw(*drawable);
        }


        window.display();
    }
}
