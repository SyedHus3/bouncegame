#include "zen_mode.hpp"
#include "common.hpp"
#include "elements.hpp"
#include "physics.hpp"
#include "highscore_calc.hpp"
#include <cmath>
#include <string>





namespace
{
    const float paddleWidth = 150.f;
    const float paddleHeight = 20.f;
    const float paddleSpeed = 400.f;    // pixels per second
    const float ballRadius = 12.f;
    const float launchSpeedY = 325.f;
    const float maxSpeedY = 1200.f;
}

ZenMode::ZenMode()
    : paddle(makeRoundedRect({paddleWidth, paddleHeight}, paddleHeight / 2.f)),
      ball(ballRadius),
      rng(std::random_device{}())
{
    paddle.setFillColor(sf::Color::Black);
    paddle.setPosition({(windowWidth - paddleWidth) / 2.f, windowHeight - 75.f});
    ball.setFillColor(sf::Color::Black);
}

void ZenMode::start(sf::RenderWindow& window)
{
    waiting = true;
    movingLeft = false;
    movingRight = false;
    score = 0;
    window.setTitle("Zen Mode");
}

void ZenMode::handleEvent(const sf::Event& event, sf::RenderWindow& window)
{
    // track the arrow keys with events (no macOS permission needed)
    if (const auto* key = event.getIf<sf::Event::KeyPressed>())
    {
        if (key->code == sf::Keyboard::Key::Left)
            movingLeft = true;
        if (key->code == sf::Keyboard::Key::Right)
            movingRight = true;
    }
    if (const auto* key = event.getIf<sf::Event::KeyReleased>())
    {
        if (key->code == sf::Keyboard::Key::Left)
            movingLeft = false;
        if (key->code == sf::Keyboard::Key::Right)
            movingRight = false;
    }
    // a release can be missed if the window loses focus
    if (event.is<sf::Event::FocusLost>())
    {
        movingLeft = false;
        movingRight = false;
    }

    if (waiting && event.is<sf::Event::KeyPressed>())
    {
        std::uniform_real_distribution<float> randomSpeed(300.f, 350.f);
        std::bernoulli_distribution goLeft(0.5);

        float x = randomSpeed(rng);
        if (goLeft(rng))
            x = -x;

        ballVelocity = {x, -launchSpeedY};
        score = 0;
        window.setTitle("Zen Mode");
        waiting = false;
    }
}

void ZenMode::update(float dt, sf::RenderWindow& window, HighScoreManager& highscore)
{
    // move the paddle
    if (movingLeft)
        paddle.move({-paddleSpeed * dt, 0.f});
    if (movingRight)
        paddle.move({paddleSpeed * dt, 0.f});

    // keep it on screen
    if (paddle.getPosition().x < 0.f)
        paddle.setPosition({0.f, paddle.getPosition().y});
    if (paddle.getPosition().x > windowWidth - paddleWidth)
        paddle.setPosition({windowWidth - paddleWidth, paddle.getPosition().y});

    // before launch, the ball rides on the paddle
    if (waiting)
    {
        ball.setPosition({paddle.getPosition().x + paddleWidth / 2.f - ballRadius,
                          paddle.getPosition().y - 2.f * ballRadius});
        return;
    }

    ball.move(ballVelocity * dt);

    // walls: only flip if the ball is heading into them
    const sf::Vector2f pos = ball.getPosition();
    if ((pos.x <= 0.f && ballVelocity.x < 0.f) ||
        (pos.x >= windowWidth - 2.f * ballRadius && ballVelocity.x > 0.f))
        ballVelocity.x = -ballVelocity.x;
    if (pos.y <= 0.f && ballVelocity.y < 0.f)
        ballVelocity.y = -ballVelocity.y;

    // paddle
    const bool touching = ball.getGlobalBounds().findIntersection(paddle.getGlobalBounds()).has_value();
    if (touching && ballVelocity.y > 0.f)
    {
        const float speed = std::sqrt(ballVelocity.x * ballVelocity.x +
                              ballVelocity.y * ballVelocity.y);
                            ballVelocity = paddleBounce(ball.getPosition().x + ballRadius,
                            paddle.getPosition().x + paddleWidth / 2.f,
                            paddleWidth, speed);
        score++;
        highscore.updateZen(score);
        if (score % 5 == 0 && std::abs(ballVelocity.y) < maxSpeedY)
            ballVelocity *= 1.2f;
            window.setTitle("Zen Mode");
    }

    // missed
    if (ball.getPosition().y >= windowHeight){
        highscore.scoreText.setString("Score: " + std::to_string(0));
        waiting = true;
    }
}

void ZenMode::draw(sf::RenderWindow& window, const HighScoreManager& highscore) const
{
    window.draw(paddle);
    window.draw(ball);
    window.draw(highscore.scoreText);
    window.draw(highscore.highScoreText);
}
