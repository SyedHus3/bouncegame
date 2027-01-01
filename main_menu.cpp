#include "main_menu.hpp"
#include "elements.hpp"

namespace
{
    const sf::Vector2f buttonSize(260.f, 65.f);
}

// implemeniting main menu
MainMenu::MainMenu(const sf::Font& font)
    : title(font, "PADDLE", 64),
      zenButton(makeRoundedRect(buttonSize, buttonSize.y / 2.f)),
      zenText(font, "Zen", 28),
      standardButton(makeRoundedRect(buttonSize, buttonSize.y / 2.f)),
      standardText(font, "Standard", 28)
{
    title.setFillColor(sf::Color::Black);
    centerTextInRect(title, {{0.f, 220.f}, {windowWidth, 0.f}});

    zenButton.setPosition({(windowWidth - buttonSize.x) / 2.f, 360.f});
    zenText.setFillColor(beige);
    centerTextInRect(zenText, zenButton.getGlobalBounds());

    standardButton.setPosition({(windowWidth - buttonSize.x) / 2.f, 460.f});
    standardText.setFillColor(beige);
    centerTextInRect(standardText, standardButton.getGlobalBounds());
}

std::optional<GameState> MainMenu::handleEvent(const sf::Event& event, const sf::RenderWindow& window)
{
    if (const auto* press = event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (press->button == sf::Mouse::Button::Left)
        {
            const sf::Vector2f mouse = window.mapPixelToCoords(press->position);

            if (zenButton.getGlobalBounds().contains(mouse))
                return GameState::Zen;
            if (standardButton.getGlobalBounds().contains(mouse))
                return GameState::Standard;
        }
    }
    return std::nullopt;
}

void MainMenu::update(const sf::RenderWindow& window)
{
    // light up the button under the mouse
    const sf::Vector2f mouse = window.mapPixelToCoords(sf::Mouse::getPosition(window));
    const sf::Color hover(70, 70, 70);

    zenButton.setFillColor(zenButton.getGlobalBounds().contains(mouse) ? hover : sf::Color::Black);
    standardButton.setFillColor(standardButton.getGlobalBounds().contains(mouse) ? hover : sf::Color::Black);
}

void MainMenu::draw(sf::RenderWindow& window) const
{
    window.draw(title);
    window.draw(zenButton);
    window.draw(zenText);
    window.draw(standardButton);
    window.draw(standardText);
}
