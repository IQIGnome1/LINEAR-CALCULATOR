#ifndef UI_H
#define UI_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

sf::RectangleShape createButton(const sf::Vector2f &position,
                                const sf::Color &color = sf::Color(0, 128, 128),
                                const sf::Vector2f &size = {100.f, 100.f});

sf::Text createButtonText(const sf::Font &font, const std::string &str, const sf::Vector2f &position);

void setupSpecialButtons(std::vector<sf::RectangleShape> &buttons, sf::Font &font, std::vector<sf::Text> &texts);

#endif