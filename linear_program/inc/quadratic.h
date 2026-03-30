#ifndef QUADRATIC_H
#define QUADRATIC_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#include "../inc/calculator.h"

using namespace std;

// ==============================================================================================
// Function: parseQuadraticEquation
// Description:
// - Parses a quadratic equation in the form "ax^2 + bx + c = d"
// - Extracts coefficients and stores them in a map
void parseQuadraticEquation(const string &line, map<string, double> &equations);

// ==============================================================================================
// Function: solveQuadraticEquations
// Description:
// - Solves a quadratic equation or prints appropriate messages
void solveQuadraticEquations(vector<map<string, double>> &equations);

// ==============================================================================================
// Function: handleQuadraticInputMode
// Description:
// - Handles user input for quadratic equations in the calculator
// - Supports adding characters, clearing, backspacing, and evaluating the equation
bool handleQuadraticInputMode(const std::string &btn,
                              InputMode &mode,
                              std::string &currentInput,
                              int &linearIndex,
                              std::vector<std::map<std::string, double>> &linearEqs,
                              sf::Text &display);

#endif  // QUADRATIC_H