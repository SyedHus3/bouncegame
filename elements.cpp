#include "elements.hpp"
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

void centerTextInRect(sf::Text& text, const sf::FloatRect& rect)
{
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setOrigin({bounds.position.x + bounds.size.x / 2.f,
                    bounds.position.y + bounds.size.y / 2.f});
    text.setPosition({rect.position.x + rect.size.x / 2.f,
                      rect.position.y + rect.size.y / 2.f});
}
