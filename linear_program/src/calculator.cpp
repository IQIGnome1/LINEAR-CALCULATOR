#include "../inc/calculator.h"

#include <SFML/Graphics.hpp>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

#include "../inc/ExecutableUtils.h"
#include "../inc/MathUtils.h"
#include "../inc/linear.h"
#include "../inc/quadratic.h"
#include "../inc/ui.h"

//==============================================================================================
// Initializes the entire calculator UI: font, display, numeric and special buttons.
void setupCalculatorUI(sf::Font &font, std::vector<sf::RectangleShape> &buttons,
                       std::vector<sf::Text> &texts, sf::Text &display) {
    auto exeDir = getExecutableDir();
    std::filesystem::path fontPath = exeDir / "Share-Tech-CYR.otf";

    if (!font.openFromFile(fontPath.string())) {
        std::cerr << "file opening failed\n";
        return;
    }

    sf::RectangleShape lBtn({100.f, 100.f});
    lBtn.setPosition({450.f, 180.f});
    lBtn.setFillColor(sf::Color(255, 178, 102));
    buttons.push_back(lBtn);
    texts.push_back(createButtonText(font, "L", {450.f, 180.f}));

    std::vector<int> nums = {7, 8, 9, 4, 5, 6, 1, 2, 3};
    for (int i = 0; i < 9; ++i) {
        int col = i % 3;
        int row = i / 3;
        sf::Vector2f pos(10.f + col * 110.f, 180.f + row * 110.f);
        buttons.push_back(createButton(pos));
        texts.push_back(createButtonText(font, std::to_string(nums[i]), pos));
    }

    buttons.push_back(createButton({10.f, 510.f}));
    texts.push_back(createButtonText(font, "0", {10.f, 510.f}));
    buttons.push_back(createButton({120.f, 510.f}));
    texts.push_back(createButtonText(font, ".", {120.f, 510.f}));

    display.setFillColor(sf::Color::Black);
    display.setPosition({10.f, 10.f});

    setupSpecialButtons(buttons, font, texts);

    display.setFont(font);
    display.setCharacterSize(30);
    display.setFillColor(sf::Color::Black);
    display.setPosition({10.f, 10.f});
    display.setString("");
}

//==============================================================================================
bool handleCalcMode(const std::string &btn, std::string &currentInput, sf::Text &display, bool isDegrees) {
    if ((btn >= "0" && btn <= "9") || btn == "." || btn == "+" ||
        btn == "-" || btn == "*" || btn == "/" || btn == "x" ||
        btn == "y" || btn == "z") {
        currentInput += btn;
        display.setString(currentInput);
        return true;
    }

    if (btn == "<-") {
        if (!currentInput.empty()) {
            currentInput.pop_back();
        }
        display.setString(currentInput);
        return true;
    }

    if (btn == "AC") {
        currentInput.clear();
        display.setString("");
        return true;
    }

    if (btn == "x^2") {
        if (!currentInput.empty()) {
            int i = currentInput.size() - 1;
            while (i >= 0 && (isdigit(currentInput[i]) || currentInput[i] == '.')) {
                i--;
            }
            i++;
            std::string lastNumberStr = currentInput.substr(i);
            try {
                double lastNumber = std::stod(lastNumberStr);
                double square = lastNumber * lastNumber;
                std::string squareStr = std::to_string(square);
                squareStr.erase(squareStr.find_last_not_of('0') + 1);
                if (!squareStr.empty() && squareStr.back() == '.') {
                    squareStr.pop_back();
                }
                currentInput.replace(i, lastNumberStr.size(), squareStr);
            } catch (...) {
                currentInput = "Error";
            }
        }
        display.setString(currentInput);
        return true;
    }

    if (btn == "sin" || btn == "cos" || btn == "tan") {
        currentInput += btn;
        display.setString(currentInput);
        return true;
    }

    if (btn == "=") {
        std::string expr = currentInput;
        std::regex re(R"((sin|cos|tan)([0-9]+(?:\.[0-9]+)?))");
        std::smatch m;
        while (std::regex_search(expr, m, re)) {
            std::string func = m[1];
            double val = std::stod(m[2]);
            double rad = isDegrees ? val * M_PI / 180.0 : val;
            double res = 0;
            if (func == "sin")
                res = std::sin(rad);
            else if (func == "cos")
                res = std::cos(rad);
            else if (func == "tan")
                res = std::tan(rad);
            std::string rep = std::to_string(res);
            rep.erase(rep.find_last_not_of('0') + 1);
            if (!rep.empty() && rep.back() == '.')
                rep.pop_back();
            expr.replace(m.position(0), m.length(0), rep);
        }

        double xv = 0, yv = 0, zv = 0;
        if (expr.find('x') != std::string::npos) {
            std::cout << "x:";
            std::cin >> xv;
        }
        if (expr.find('y') != std::string::npos) {
            std::cout << "y:";
            std::cin >> yv;
        }
        if (expr.find('z') != std::string::npos) {
            std::cout << "z:";
            std::cin >> zv;
        }

        expr = replaceVariables(expr, xv, yv, zv);

        try {
            double res = evaluateSimple(expr);
            currentInput = std::to_string(res);
            currentInput.erase(currentInput.find_last_not_of('0') + 1);
            if (!currentInput.empty() && currentInput.back() == '.')
                currentInput.pop_back();
        } catch (...) {
            currentInput = "Error";
        }
        display.setString(currentInput);
        return true;
    }

    return false;
}

//==============================================================================================
bool handleEvent(sf::RenderWindow &window, const sf::Event &ev,
                 std::vector<sf::RectangleShape> &buttons,
                 std::vector<sf::Text> &texts, std::string &currentInput,
                 InputMode &mode, int &linearTotal, int &linearIndex,
                 std::vector<std::map<std::string, double>> &linearEqs,
                 sf::Text &display, bool &isDegrees) {
    if (!ev.is<sf::Event::MouseButtonPressed>()) {
        return false;
    }

    sf::Vector2f mp = (sf::Vector2f)sf::Mouse::getPosition(window);

    for (size_t i = 0; i < buttons.size(); ++i) {
        if (buttons[i].getGlobalBounds().contains(mp)) {
            std::string btn = texts[i].getString();

            if (btn == "L" && mode == InputMode::CALC) {
                mode = InputMode::LINEAR_COUNT_SELECT;
                display.setString("Mitu v6rrandit soovite sisestada (1-3)?");
                currentInput.clear();
                return true;
            }
            if (btn == "Mode" && mode == InputMode::CALC) {
                mode = InputMode::MODE_SELECT;
                display.setString("Vali režiim:\n1. Deg/Rad\n2. Lineaarne");
                currentInput.clear();
                return true;
            }

            if (mode == InputMode::MODE_SELECT) {
                return handleModeSelect(btn, mode, display);
            } else if (mode == InputMode::TRIG_MODE_SELECT) {
                return handleTrigModeSelect(btn, mode, isDegrees, display);
            } else if (mode == InputMode::LINEAR_COUNT_SELECT) {
                return handleLinearCountSelectMode(btn, mode, currentInput, linearTotal, linearIndex, linearEqs, display);
            } else if (mode == InputMode::LINEAR_INPUT) {
                return handleLinearInputMode(btn, mode, currentInput, linearTotal, linearIndex, linearEqs, display);
            } else if (mode == InputMode::CALC) {
                return handleCalcMode(btn, currentInput, display, isDegrees);
            } else if (mode == InputMode::QUADRATIC_MODE) {
                return handleQuadraticInputMode(btn, mode, currentInput, linearIndex, linearEqs, display);
            } else if (mode == InputMode::LINEAR_TYPE_SELECT) {
                return handleLinearTypeSelect(btn, mode, display);
            }
        }
    }

    return false;
}

//==============================================================================================
bool handleModeSelect(const std::string &btn, InputMode &mode, sf::Text &display) {
    if (btn == "1") {
        mode = InputMode::TRIG_MODE_SELECT;
        display.setString("Vali:\n1. Deg\n2. Rad");
        return true;
    } else if (btn == "2") {
        mode = InputMode::LINEAR_TYPE_SELECT;
        display.setString("Vali tyyp:\n1. Ruutv6rrand\n2. Lineaarv6rrand");
        return true;
    } else if (btn == "AC") {
        mode = InputMode::CALC;
        display.setString("");
        return true;
    }
    return false;
}

//==============================================================================================
bool handleTrigModeSelect(const std::string &btn, InputMode &mode, bool &isDegrees, sf::Text &display) {
    if (btn == "1") {
        isDegrees = true;
        mode = InputMode::CALC;
        display.setString("Reziim: Deg");
        return true;
    } else if (btn == "2") {
        isDegrees = false;
        mode = InputMode::CALC;
        display.setString("Reziim: Rad");
        return true;
    } else if (btn == "AC") {
        mode = InputMode::CALC;
        display.setString("");
        return true;
    }
    return false;
}

//==============================================================================================
void runCalculator(sf::RenderWindow &window) {
    std::string currentInput;
    InputMode mode = InputMode::CALC;
    int linearTotal = 0, linearIndex = 0;
    std::vector<std::map<std::string, double>> linearEqs;
    bool isDegrees = true;

    sf::Font font;
    std::vector<sf::RectangleShape> buttons;
    std::vector<sf::Text> texts;
    sf::Text display(font, "", 30);

    setupCalculatorUI(font, buttons, texts, display);

    while (window.isOpen()) {
        while (true) {
            auto maybeEvt = window.pollEvent();
            if (!maybeEvt)
                break;
            auto &ev = *maybeEvt;
            if (ev.is<sf::Event::Closed>()) {
                window.close();
                break;
            }
            handleEvent(window, ev, buttons, texts, currentInput, mode, linearTotal, linearIndex, linearEqs, display, isDegrees);
        }

        window.clear(sf::Color(243, 243, 223));
        window.draw(display);
        for (size_t i = 0; i < buttons.size(); ++i) {
            window.draw(buttons[i]);
            window.draw(texts[i]);
        }
        window.display();
    }
}