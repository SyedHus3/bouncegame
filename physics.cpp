#include "physics.hpp"
#include <algorithm>
#include <cmath>

sf::Vector2f paddleBounce(float ballX, float paddleX,
                          float paddleWidth, float speed)
                          {
                            float offset = (ballX - paddleX) / (paddleWidth / 2.f);
                            offset = std::clamp(offset, -1.f, 1.f);
                            const float maxAngle = 60.f * 3.14159f / 180.f;   // 60 degrees in radians
                            float angle = offset * maxAngle;
                            return {speed * std::sin(angle), -speed * std::cos(angle)};
                          }