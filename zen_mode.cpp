#include <SFML/Graphics.hpp>
#include <iostream>

int main() 
{
    // creating my window
    sf::RenderWindow window(sf::VideoMode({800, 800}), "Zen Mode");

    const sf::Color beige(0xF5F0DCFF);

    // run the program as long as the window is open
    while (window.isOpen())
    {
        // check all the window events triggered since the last iteration
        while (const std::optional event = window.pollEvent())
        {
            // close the window if requested
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        window.clear(beige);
        // draw things here
        window.display();
    }
}