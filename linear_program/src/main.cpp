#include <SFML/Graphics.hpp>

#include "../inc/calculator.h"

int main() {
    sf::RenderWindow window(sf::VideoMode({550u, 800u}), "Kalkulaator",
                            sf::Style::Close);
    runCalculator(window);
    return 0;
}
