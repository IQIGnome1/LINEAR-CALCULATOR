#ifndef LINEAR_H
#define LINEAR_H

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

// ============================================================================
// User interaction
void user_input();

// ============================================================================
// Equation parsing
void parse_and_make_double(string part_of_equation);
void parseEquation(const string &line, map<string, double> &equations);

// ============================================================================
// Determinant calculations
double determinant3x3(double a1, double b1, double c1,
                      double a2, double b2, double c2,
                      double a3, double b3, double c3);
double determinant2x2(double a, double b, double c, double d);

// ============================================================================
// Equation solving
void solveEquationsCramersMethod(vector<map<string, double>> &equations);

// ============================================================================
// SFML Event Handlers for Linear Equations
bool handleLinearCountSelectMode(const std::string &btn,
                                 InputMode &mode,
                                 std::string &currentInput,
                                 int &linearTotal,
                                 int &linearIndex,
                                 std::vector<std::map<std::string, double>> &linearEqs,
                                 sf::Text &display);

bool handleLinearInputMode(const std::string &btn,
                           InputMode &mode,
                           std::string &currentInput,
                           int &linearTotal,
                           int &linearIndex,
                           std::vector<std::map<std::string, double>> &linearEqs,
                           sf::Text &display);

bool handleLinearTypeSelect(const std::string &btn, InputMode &mode, sf::Text &display);

#endif