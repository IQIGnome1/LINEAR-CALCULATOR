#include "../inc/MathUtils.h"

//==============================================================================================
// Replaces all occurrences of 'x', 'y', and 'z' in the expression with the given numeric values.
// Parameters:
// - expr: A mathematical expression as a string (e.g. "x + y * z").
// - x, y, z: Values to substitute for the variables.
// Returns:
// - The expression string with variables replaced by their numeric string equivalents.
std::string replaceVariables(const std::string &expr, double x, double y, double z) {
    std::string result;
    for (char ch : expr) {
        if (ch == 'x')
            result += std::to_string(x);
        else if (ch == 'y')
            result += std::to_string(y);
        else if (ch == 'z')
            result += std::to_string(z);
        else
            result += ch;
    }
    return result;
}

//==============================================================================================
// Evaluates a basic math expression from left to right using +, -, *, /.
// Assumes no parentheses or operator precedence — all operations are evaluated in order.
// Parameters:
// - expr: The expression string (e.g. "2 + 3 * 4").
// Returns:
// - Result as a double.
// Note:
// - This is a very simplistic parser and doesn't follow normal operator precedence.
double evaluateSimple(const std::string &expr) {
    std::istringstream iss(expr);
    double result = 0, num;
    char op = '+';
    while (iss >> num) {
        if (op == '+')
            result += num;
        else if (op == '-')
            result -= num;
        else if (op == '*')
            result *= num;
        else if (op == '/')
            result /= num;
        iss >> op;
    }
    return result;
}