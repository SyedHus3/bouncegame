#include <SFML/Graphics.hpp>
#include <iostream>
#include <cmath>

sf::ConvexShape makeRoundedRect(sf::Vector2f size, float radius)
{
    const int pointsPerCorner = 16;
    const float pi = 3.14159265f;

    sf::ConvexShape shape;
    shape.setPointCount(pointsPerCorner * 4);

    // circle centres: top left, top right, bottom right, bottom left
    const sf::Vector2f centres[4] = {
        {radius, radius},
        {size.x - radius, radius},
        {size.x - radius, size.y - radius},
        {radius, size.y - radius}
    };
    const float startAngles[4] = {180.f, 270.f, 0.f, 90.f};

    int index = 0;
    for (int corner = 0; corner < 4; corner++)
    {
        for (int i = 0; i < pointsPerCorner; i++)
        {
            float degrees = startAngles[corner] + 90.f * i / (pointsPerCorner - 1);
            float radians = degrees * pi / 180.f;

            shape.setPoint(index, {centres[corner].x + radius * std::cos(radians),
                                   centres[corner].y + radius * std::sin(radians)});
            index++;
        }
    }

    return shape;
}

int main() 
{
    // constants
    const sf::Color beige(0xF5F0DCFF);
    const float windowWidth = 800.f;
    const float windowHeight = 800.f;
    const float paddleWidth = 150.f;
    const float paddleHeight = 20.f;
    const float paddleSpeed = 8.f;

    // creating my window
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 16;

    sf::RenderWindow window(sf::VideoMode({800, 800}), "Zen Mode",
                            sf::State::Windowed, settings);
    window.setFramerateLimit(60);

    // creating the paddle
    sf::ConvexShape paddle = makeRoundedRect({paddleWidth, paddleHeight}, paddleHeight / 2.f);
    paddle.setFillColor(sf::Color::Black);
    paddle.setPosition({(windowWidth - paddleWidth) / 2.f, windowHeight - 75.f});

    // run the program as long as the window is open
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        // move left
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        {
            paddle.move({-paddleSpeed, 0.f});
        }

        // move right
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        {
            paddle.move({paddleSpeed, 0.f});
        }

        // keep the paddle on screen
        if (paddle.getPosition().x < 0.f)
        {
            paddle.setPosition({0.f, paddle.getPosition().y});
        }
        if (paddle.getPosition().x > windowWidth - paddleWidth)
        {
            paddle.setPosition({windowWidth - paddleWidth, paddle.getPosition().y});
        }

        window.clear(beige);
        window.draw(paddle);
        window.display();
    }
}