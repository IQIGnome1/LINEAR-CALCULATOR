#ifndef MathUtils_H
#define MathUtils_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

std::string replaceVariables(const std::string &expr, double x, double y, double z);

double evaluateSimple(const std::string &expr);

#endif