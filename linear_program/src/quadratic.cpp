#include "../inc/quadratic.h"

// ==============================================================================================
// Function: parseQuadraticEquation
// Description:
// - Parses a quadratic equation in the form "ax^2 + bx + c = d"
// - Extracts coefficients and stores them in a map
// - Handles variables with "^2" notation
// Parameters:
// - line: input string representing the quadratic equation
// - equations: output map storing the parsed coefficients and RHS
void parseQuadraticEquation(const string &line, map<string, double> &equations) {
    string left, right;
    size_t eq_pos = line.find('=');
    left = line.substr(0, eq_pos);
    right = line.substr(eq_pos + 1);

    left.erase(remove(left.begin(), left.end(), ' '), left.end());
    right.erase(remove(right.begin(), right.end(), ' '), right.end());

    if (left[0] != '-' && left[0] != '+') {
        left = "+" + left;
    }

    size_t i = 0;
    double constantLeft = 0.0;

    while (i < left.size()) {
        char sign = '+';  // default sign
        if (left[i] == '+' || left[i] == '-') {
            sign = left[i];
            i++;
        }

        string number = "";
        while (i < left.size() && (isdigit(left[i]) || left[i] == '.')) {
            number += left[i];
            i++;
        }

        double coef = number.empty() ? 1.0 : stod(number);
        if (sign == '-')
            coef *= -1;

        std::string var = "";
        while (i < left.size() && isalpha(left[i])) {
            var += left[i];
            i++;
        }

        // Check for "^2"
        if (i < left.size() && left[i] == '^') {
            i++;  // skip '^'
            while (i < left.size() && left[i] == ' ') {
                i++;
            }
            if (i < left.size() && left[i] == '2') {
                var += "^2";
                i++;
            }
        }

        if (var.empty()) {
            constantLeft += coef;
        } else {
            equations[var] += coef;
        }
    }
    equations["constant"] = stod(right) - constantLeft;
}

// ==============================================================================================
// Function: solveQuadraticEquations
// Description:
// - Solves a quadratic equation or prints appropriate messages
// - Handles only one quadratic equation at a time
// Parameters:
// - equations: vector of maps containing parsed coefficients and RHS
void solveQuadraticEquations(std::vector<std::map<std::string, double>> &equations) {
    if (equations.size() == 1) {
        const auto &eq = equations[0];
        std::string var;
        for (const auto &[key, _] : eq) {
            if (key != "constant" && key.find("^2") != std::string::npos) {
                var = key.substr(0, 1);
                break;
            }
        }

        if (var.empty()) {
            std::cout << "Could not determine the variable." << std::endl;
            return;
        }

        double a = eq.at(var + "^2");
        double b = eq.at(var);
        double c = eq.at("constant");

        if (a == 0) {
            if (b == 0) {
                if (c == 0)
                    std::cout << "Infinite number of solutions." << std::endl;
                else
                    std::cout << "No solutions." << std::endl;
            } else {
                double x = -c / b;
                std::cout << "Linear solution: " << var << " = " << x << std::endl;
            }
        } else {
            double discriminant = b * b - 4 * a * c;
            if (discriminant > 0) {
                double x1 = (-b + std::sqrt(discriminant)) / (2 * a);
                double x2 = (-b - std::sqrt(discriminant)) / (2 * a);
                std::cout << "Two real solutions: " << var << " = " << x1
                          << ", " << var << " = " << x2 << std::endl;
            } else if (discriminant == 0) {
                double x = -b / (2 * a);
                std::cout << "One real solution: " << var << " = " << x << std::endl;
            } else {
                std::cout << "No real solutions." << std::endl;
            }
        }
    } else {
        std::cout << "Too many equations to solve!" << std::endl;
    }
}

// ==============================================================================================
// Function: handleQuadraticInputMode
// Description:
// - Handles user input for quadratic equations in the calculator
// - Supports adding characters, clearing, backspacing, and evaluating the equation
// Parameters:
// - btn: button text pressed
// - mode: current input mode (updated if needed)
// - currentInput: current input string (updated)
// - linearIndex: index of the current equation
// - linearEqs: storage for equations
// - display: SFML text to display input/output
// Returns:
// - true if input was handled, false otherwise
bool handleQuadraticInputMode(const std::string &btn,
                              InputMode &mode,
                              std::string &currentInput,
                              int &linearIndex,
                              std::vector<std::map<std::string, double>> &linearEqs,
                              sf::Text &display) {
    if (btn == "AC") {
        currentInput.clear();
        display.setString("Equation " + std::to_string(linearIndex) + ":");
        return true;
    }

    if (btn == "<-") {
        if (!currentInput.empty()) {
            currentInput.pop_back();
        }
        display.setString(currentInput);
        return true;
    }

    if (btn == "=") {
        if (currentInput.find('=') == std::string::npos) {
            currentInput += "=";
            display.setString(currentInput);
            return true;
        }

        std::map<std::string, double> parsedEquation;
        parseQuadraticEquation(currentInput, parsedEquation);
        linearEqs.push_back(parsedEquation);

        std::ostringstream oss;
        auto *prev = std::cout.rdbuf(oss.rdbuf());
        solveQuadraticEquations(linearEqs);
        std::cout.rdbuf(prev);

        display.setString(oss.str());
        mode = InputMode::CALC;
        return true;
    }

    if (btn == "x^2") {
        if (!currentInput.empty() && (currentInput.back() == 'x' || currentInput.back() == 'y' || currentInput.back() == 'z')) {
            currentInput.pop_back();
        }
        currentInput += "x^2";
        display.setString(currentInput);
        return true;
    }

    currentInput += btn;
    display.setString(currentInput);
    return true;
}