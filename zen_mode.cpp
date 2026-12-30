#include <SFML/Graphics.hpp>
#include <random>
#include <cmath>
#include <string>


sf::ConvexShape makeRoundedRect(sf::Vector2f size, float radius)
{
    const int pointsPerCorner = 16;
    const float pi = 3.14159265f;

    sf::ConvexShape shape;
    shape.setPointCount(pointsPerCorner * 4);

    //corner circle edges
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
    // Defining Time
    sf::Clock clock;


    // constants
    const sf::Color beige(0xF5F0DCFF);
    const float windowWidth = 800.f;
    const float windowHeight = 800.f;
    const float paddleWidth = 150.f;
    const float paddleHeight = 20.f;
    const float ballRadius = 12.f;
 

    // random number generator
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> randomSpeed(300.f, 350.f);
    std::bernoulli_distribution goLeft(0.5);

    // make the ball
    sf::CircleShape ball(ballRadius);
    ball.setFillColor(sf::Color::Black);
    ball.setPosition({388.f, 650.f});

    // creating my window
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 16;

    sf::RenderWindow window(sf::VideoMode({800, 800}), "Zen Mode",
                            sf::State::Windowed, settings);
    window.setFramerateLimit(500);

    //veloicity and score ini
    sf::Vector2 ballVelocity(0.f, 0.f);
    bool waiting = true;
    int score = 0;
    window.setKeyRepeatEnabled(false);

    // creating the paddle
    sf::ConvexShape paddle = makeRoundedRect({paddleWidth, paddleHeight}, paddleHeight / 2.f);
    paddle.setFillColor(sf::Color::Black);
    paddle.setPosition({(windowWidth - paddleWidth) / 2.f, windowHeight - 75.f});

    // run the program as long as the window is open
    while (window.isOpen())
    {
        //Changing constants
        float dt = clock.restart().asSeconds();
        float paddleSpeed = 400.f * dt;

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            
            if (waiting && event->is<sf::Event::KeyPressed>())
            {
                float x = randomSpeed(rng);
                if (goLeft(rng))
                    x = -x;

                ballVelocity = {x  * dt, -325.f * dt};
                score = 0;
                window.setTitle("Zen Mode - Score: 0");
                waiting = false;
            }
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

        //move the ball
        ball.move(ballVelocity);

        //check right and left edge
        if (ball.getPosition().x >= 776)
        {
            ballVelocity.x = -ballVelocity.x;
        }

        if (ball.getPosition().x <= 0)
        {
            ballVelocity.x = -ballVelocity.x;
        }

        //check top
        if (ball.getPosition().y <= 0)
        {
            ballVelocity.y = -ballVelocity.y;
        }

        //bounce the ball
        bool touching = ball.getGlobalBounds().findIntersection(paddle.getGlobalBounds()).has_value();

        if (touching && ballVelocity.y > 0.f)
        {
            ballVelocity.y = -ballVelocity.y;
            //add score
            score++;
            if (score % 5 == 0 && std::abs(ballVelocity.y) < 800.f * dt)
            {
                ballVelocity.x *= 1.2f;
                ballVelocity.y *= 1.2f;
            }
            window.setTitle("Zen Mode - Score: " + std::to_string(score));
            
        }

        //stop the ball if you miss it
        if (ball.getPosition().y >= windowHeight)
            waiting = true;

        if (waiting)
        {
            ball.setPosition({paddle.getPosition().x + paddleWidth / 2.f - ballRadius,
                            paddle.getPosition().y - 2.f * ballRadius});
        }

        //display
        window.clear(beige);
        window.draw(paddle);
        window.draw(ball);
        window.display();
    }

    // IM GOING to, and you know what im talking about
}