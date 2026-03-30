#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <map>

// ============================================================================
// Enum: InputMode
// Description:
// - Represents the different states the calculator can be in.
enum class InputMode {
    CALC,
    LINEAR_COUNT_SELECT,
    LINEAR_INPUT,
    MODE_SELECT,         // Mode selection: Deg/Rad or Linear
    TRIG_MODE_SELECT,    // Submenu for selecting Deg or Rad
    LINEAR_TYPE_SELECT,  // Submenu for selecting type of linear equations
    QUADRATIC_MODE       // Quadratic equation input mode
};

// ============================================================================
// Core functions
void runCalculator(sf::RenderWindow &window);

// ============================================================================
// UI Setup
void setupSpecialButtons(std::vector<sf::RectangleShape> &buttons,
                         sf::Font &font,
                         std::vector<sf::Text> &texts);

void setupCalculatorUI(sf::Font &font,
                       std::vector<sf::RectangleShape> &buttons,
                       std::vector<sf::Text> &texts,
                       sf::Text &display);

// ============================================================================
// Input/Interaction Handling
bool handleCalcMode(const std::string &btn,
                    std::string &currentInput,
                    sf::Text &display,
                    bool isDegrees);

bool handleEvent(sf::RenderWindow &window, const sf::Event &ev,
                 std::vector<sf::RectangleShape> &buttons,
                 std::vector<sf::Text> &texts,
                 std::string &currentInput,
                 InputMode &mode,
                 int &linearTotal,
                 int &linearIndex,
                 std::vector<std::map<std::string, double>> &linearEqs,
                 sf::Text &display,
                 bool &isDegrees);

bool handleModeSelect(const std::string &btn, InputMode &mode, sf::Text &display);

bool handleTrigModeSelect(const std::string &btn, InputMode &mode, bool &isDegrees, sf::Text &display);

#endif  // CALCULATOR_H