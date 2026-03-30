#include "../inc/linear.h"

double answer_x = 0.0;
double answer_y = 0.0;
double answer_z = 0.0;
double constantLeft = 0.0;

// ============================================================================
// Function: user_input
// Description:
// - This function prompts the user to input an equation string.
// - Currently unused; could be extended for manual input in console mode.
void user_input() {
    string input;
    cout << "sisestage võrrandit" << endl;
    cin >> input;
}

// ============================================================================
// Function: parseEquation
// Description:
// - Parses a linear equation in the form "3x - 2y + z = 4"
// - Extracts coefficients and stores them in a map (x/y/z -> coefficient)
// - The right-hand-side constant is also stored under key "constant"
// Parameters:
// - line: input string representing the equation
// - equations: output map that will store the parsed coefficients and RHS
// Notes:
// - Supports implicit coefficients like "x" or "-y" (interpreted as 1x, -1y)
void parseEquation(const string &line, map<string, double> &equations) {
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
        char sign = '+';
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

        string var = "";
        while (i < left.size() && isalpha(left[i])) {
            var += left[i];
            i++;
        }

        if (var.empty()) {
            constantLeft += coef;
        } else {
            equations[var] += coef;
        }
    }
    equations["constant"] = stod(right) - constantLeft;
}

// ============================================================================
// Function: determinant3x3
// Description:
// - Computes the determinant of a 3x3 matrix using the rule of Sarrus
double determinant3x3(double a1, double b1, double c1, double a2, double b2,
                      double c2, double a3, double b3, double c3) {
    return a1 * (b2 * c3 - b3 * c2) - b1 * (a2 * c3 - a3 * c2) +
           c1 * (a2 * b3 - a3 * b2);
}

// ============================================================================
// Function: determinant2x2
// Description:
// - Computes the determinant of a 2x2 matrix
double determinant2x2(double a, double b, double c, double d) {
    return a * d - b * c;
}

// ============================================================================
// Function: solveEquationsCramersMethod
// Description:
// - Solves a system of 1–3 linear equations using Cramer's Rule
// - Prints the solution to console or message if there’s no unique solution
void solveEquationsCramersMethod(vector<map<string, double>> &equations) {
    if (equations.size() > 3) {
        cout << "too much equations" << endl;
        return;
    }

    if (equations.size() == 1) {
        double a = equations[0]["x"];
        double b = equations[0]["constant"];
        if (a == 0) {
            if (b == 0)
                cout << "Infinite solutions" << endl;
            else
                cout << "No solution" << endl;
        } else {
            cout << "x = " << b / a << endl;
        }
        return;
    }

    if (equations.size() == 2) {
        double a1 = equations[0]["x"];
        double b1 = equations[0]["y"];
        double c1 = equations[0]["constant"];

        double a2 = equations[1]["x"];
        double b2 = equations[1]["y"];
        double c2 = equations[1]["constant"];

        double D = determinant2x2(a1, b1, a2, b2);
        if (D == 0) {
            cout << "No unique solution (either infinite or none)" << endl;
        } else {
            double Dx = determinant2x2(c1, b1, c2, b2);
            double Dy = determinant2x2(a1, c1, a2, c2);
            answer_x = Dx / D;
            answer_y = Dy / D;
            cout << "x = " << answer_x << endl;
            cout << "y = " << answer_y << endl;
        }
        return;
    }

    if (equations.size() == 3) {
        double a1 = equations[0]["x"];
        double b1 = equations[0]["y"];
        double c1 = equations[0]["z"];
        double d1 = equations[0]["constant"];

        double a2 = equations[1]["x"];
        double b2 = equations[1]["y"];
        double c2 = equations[1]["z"];
        double d2 = equations[1]["constant"];

        double a3 = equations[2]["x"];
        double b3 = equations[2]["y"];
        double c3 = equations[2]["z"];
        double d3 = equations[2]["constant"];

        double D = determinant3x3(a1, b1, c1, a2, b2, c2, a3, b3, c3);
        if (D == 0) {
            cout << "No unique solution (either infinite or none)" << endl;
        } else {
            double Dx = determinant3x3(d1, b1, c1, d2, b2, c2, d3, b3, c3);
            double Dy = determinant3x3(a1, d1, c1, a2, d2, c2, a3, d3, c3);
            double Dz = determinant3x3(a1, b1, d1, a2, b2, d2, a3, b3, d3);

            answer_x = Dx / D;
            answer_y = Dy / D;
            answer_z = Dz / D;

            cout << "x = " << answer_x << endl;
            cout << "y = " << answer_y << endl;
            cout << "z = " << answer_z << endl;
        }
    }
}

// ============================================================================
// handleLinearCountSelectMode
bool handleLinearCountSelectMode(const std::string &btn, InputMode &mode,
                                 std::string &currentInput, int &linearTotal,
                                 int &linearIndex,
                                 std::vector<std::map<std::string, double>> &linearEqs,
                                 sf::Text &display) {
    if (btn == "AC") {
        mode = InputMode::CALC;
        currentInput.clear();
        display.setString("");
        return true;
    } else if (btn >= "1" && btn <= "3") {
        linearTotal = btn[0] - '0';
        linearIndex = 1;
        linearEqs.clear();
        currentInput.clear();
        mode = InputMode::LINEAR_INPUT;
        display.setString("Võrrand 1:");
        return true;
    }
    return false;
}

// ============================================================================
// handleLinearInputMode
bool handleLinearInputMode(const std::string &btn, InputMode &mode,
                           std::string &currentInput, int &linearTotal,
                           int &linearIndex,
                           std::vector<std::map<std::string, double>> &linearEqs,
                           sf::Text &display) {
    if (btn == "AC") {
        currentInput.clear();
        display.setString("V6rrand " + std::to_string(linearIndex) + ":");
        return true;
    }

    if (btn == "<-") {
        if (!currentInput.empty())
            currentInput.pop_back();
        display.setString(currentInput);
        return true;
    }

    if (btn == "=") {
        if (currentInput.find('=') == std::string::npos) {
            currentInput += "=";
            display.setString(currentInput);
            return true;
        }

        std::map<std::string, double> mpw;
        parseEquation(currentInput, mpw);

        if (linearTotal == 1 && mpw.size() != 2) {
            display.setString("Viga: peab olema ainult yks tundmatu");
            currentInput.clear();
            return true;
        }

        linearEqs.push_back(mpw);
        if (linearIndex < linearTotal) {
            linearIndex++;
            currentInput.clear();
            display.setString("V6rrand " + std::to_string(linearIndex) + ":");
        } else {
            std::ostringstream oss;
            auto *prev = std::cout.rdbuf(oss.rdbuf());
            solveEquationsCramersMethod(linearEqs);
            std::cout.rdbuf(prev);
            display.setString(oss.str());
            mode = InputMode::CALC;
        }

        return true;
    }

    currentInput += btn;
    display.setString(currentInput);
    return true;
}

// ============================================================================
// handleLinearTypeSelect
bool handleLinearTypeSelect(const std::string &btn, InputMode &mode, sf::Text &display) {
    if (btn == "1") {
        mode = InputMode::QUADRATIC_MODE;
        display.setString("x^2 + bx + c = 0");
        return true;
    } else if (btn == "2") {
        mode = InputMode::LINEAR_COUNT_SELECT;
        display.setString("Mitu v6rrandit soovite sisestada (1-3)?");
        return true;
    } else if (btn == "AC") {
        mode = InputMode::CALC;
        display.setString("");
        return true;
    }
    return false;
}