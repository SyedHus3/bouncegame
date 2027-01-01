#include <SFML/Graphics.hpp>
#include "common.hpp"
#include "main_menu.hpp"
#include "zen_mode.hpp"
#include "standard_mode.hpp"
#include "highscore_calc.hpp"
#include <filesystem>

int main(int argc, char* argv[])
{
    const auto folder = std::filesystem::path(argv[0]).parent_path();
    if (!folder.empty())
        std::filesystem::current_path(folder);

    sf::ContextSettings settings;
    settings.antiAliasingLevel = 16;

    sf::Font font;
    if (!font.openFromFile("assets/LiberationSans-Regular.ttf"))
        return -1;


    HighScoreManager highscore(font);

    sf::RenderWindow window(sf::VideoMode({800, 800}), "Main Menu",
                            sf::State::Windowed, settings);
    window.setFramerateLimit(500); 
    window.setKeyRepeatEnabled(false); 

    //Logo print
    sf::Image logo;
    if(logo.loadFromFile("assets/logo.png"))
    {
    window.setIcon(logo);
    }



    MainMenu menu(font);
    ZenMode zen;
    StandardMode standard(font);
    GameState state = GameState::MainMenu;
    sf::Clock clock;

    while (window.isOpen())
    {
        const float dt = clock.restart().asSeconds();

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            // Escape returns to the menu from any mode
            const auto* key = event->getIf<sf::Event::KeyPressed>();
            if (key && key->code == sf::Keyboard::Key::Escape && state != GameState::MainMenu)
            {
                state = GameState::MainMenu;
                window.setTitle("Main Menu");
                continue;
            }

            if (state == GameState::MainMenu)
            {
                if (const auto choice = menu.handleEvent(*event, window))
                {
                    state = *choice;
                    if (state == GameState::Zen)
                        zen.start(window);
                    else
                        standard.start(window);
                }
            }
            else if (state == GameState::Zen)
                zen.handleEvent(*event, window);
            else
                standard.handleEvent(*event, window);
        }

        if (state == GameState::MainMenu)
            menu.update(window);
        else if (state == GameState::Zen)
            zen.update(dt, window, highscore);
        else if (state == GameState::Standard)
            standard.update(dt, window);

        window.clear(beige);
        if (state == GameState::MainMenu)
            menu.draw(window);
        else if (state == GameState::Zen)
            zen.draw(window, highscore);
        else if (state == GameState::Standard)
            standard.draw(window);
        
        
        
        window.display();
        
    }
}
