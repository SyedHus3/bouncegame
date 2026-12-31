#include <SFML/Graphics.hpp>
#include <random>
#include <cmath>
#include <string>

// [ctrl F -> Later:] To find the things we need to work on later 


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

//Defining game state
enum class GameState
{
    MainMenu,
    Playing,
    GameOver
};

enum class GameMode
{
  Zen,
  BlockBuster  
};

//Creating a function that uses "MakeRoundedRect" to center text in it
void centerTextInRect(sf::Text& text, const sf::FloatRect& rect){
    sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin({textBounds.position.x + textBounds.size.x/2.f,
                    textBounds.position.y + textBounds.size.y/2.f});
    text.setPosition({rect.position.x + rect.size.x/2.f,
                    rect.position.y + rect.size.y/2.f});
     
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

    //Main menu screen
    GameState state = GameState::MainMenu;
    GameMode currentMode = GameMode::Zen;

    sf::Font font;
    if (!font.openFromFile("assets/LiberationSans-Regular.ttf"))
    {
        return -1;
    }

    //Title
    sf::Text title(font, "PADDLE", 64);
    title.setFillColor(sf::Color::Black);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({titleBounds.position.x + titleBounds.size.x / 2.f,
                 titleBounds.position.y + titleBounds.size.y / 2.f});
    title.setPosition({windowWidth / 2.f, 220.f});
    
    // Button dimensions
    const sf::Vector2f buttonSize(260.f, 65.f);
    const float buttonRadius = buttonSize.y / 2.f;

    // Zen Mode button
    sf::ConvexShape zenButton = makeRoundedRect(buttonSize, buttonRadius);
    zenButton.setFillColor(sf::Color::Black);
    zenButton.setPosition({(windowWidth - buttonSize.x) / 2.f, 360.f});

    sf::Text zenText(font, "ZEN MODE", 28);
    zenText.setFillColor(beige);
    centerTextInRect(zenText, zenButton.getGlobalBounds());

    // Block buster mode button
    sf::ConvexShape blockBusterButton = makeRoundedRect(buttonSize, buttonRadius);
    blockBusterButton.setFillColor(sf::Color::Black);
    blockBusterButton.setPosition({(windowWidth - buttonSize.x) / 2.f, 460.f});

    sf::Text blockBusterText(font, "BLOCK BUSTER", 28);
    blockBusterText.setFillColor(beige);
    centerTextInRect(blockBusterText, blockBusterButton.getGlobalBounds());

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
            


            // Implementing the main menu
            if(state == GameState::MainMenu)
            {
                if (const auto* mousePress = event->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mousePress->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f mousePos = window.mapPixelToCoords(mousePress->position);

                        if(zenButton.getGlobalBounds().contains(mousePos))
                        {
                            currentMode = GameMode::Zen;
                            state = GameState::Playing;
                            waiting = true;
                            score = 0;
                            window.setTitle("Zen Mode - Score: 0");
                        }
                        else if (blockBusterButton.getGlobalBounds().contains(mousePos))
                        {
                        currentMode = GameMode::BlockBuster;
                        state = GameState::Playing;
                        waiting = true;
                        score = 0;
                        window.setTitle("Block Buster - Score: 0");
                        // Later: reset/spawn your blocks here
                        }
                    }
                }
            }
            else if (state == GameState::Playing)
            {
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

                //Return to main menu with Escape
                if(const auto* key = event->getIf<sf::Event::KeyPressed>())
                {
                    if (key ->code == sf::Keyboard::Key::Escape)
                    {
                        state = GameState::MainMenu;
                        window.setTitle("Main Menu");
                    }
                }
            }
        
            ////////////////////////////////////////////////////////////// I CHANGE THE START EVENT TO BE INTEGTRATED WITH THE MAIN MENU, BUT ILL KEEP IT COMMENTED JIC CHANGED
            /* 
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
            */    
           /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        }
        // when you hover the buttons they light up
        if (state == GameState::MainMenu)
        {
        sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

        zenButton.setFillColor(
            zenButton.getGlobalBounds().contains(mousePos)
                ? sf::Color(70, 70, 70)
                : sf::Color::Black
        );

        blockBusterButton.setFillColor(
            blockBusterButton.getGlobalBounds().contains(mousePos)
                ? sf::Color(70, 70, 70)
                : sf::Color::Black
        );
        }
        else if (state == GameState::Playing)
        {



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
        }
        //display CHANGED
        window.clear(beige);
        if (state == GameState::MainMenu)
        {
            window.draw(title);
            window.draw(zenButton);
            window.draw(zenText);
            window.draw(blockBusterButton);
            window.draw(blockBusterText);
        }
        else if (state == GameState::Playing)
        {
            window.draw(paddle);
            window.draw(ball);
        }
        window.display();
        ////////////changing this too
        /*
        window.clear(beige);
        window.draw(paddle);
        window.draw(ball);
        window.display();
        */
    }

    // IM GOING to, and you know what im talking about
}