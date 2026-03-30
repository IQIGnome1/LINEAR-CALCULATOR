#include "../inc/ui.h"

//==============================================================================================
// Creates a calculator button using a given position and optional color.
// Parameters:
// - position: Top-left corner where the button should be placed in the window.
// - color: (Optional) Color of the button (default: teal tone).
// Returns:
// - A rectangle shape representing the button.
sf::RectangleShape createButton(const sf::Vector2f &position,
                                const sf::Color &color = sf::Color(0, 128, 128),
                                const sf::Vector2f &size = {100.f, 100.f}) {
    sf::RectangleShape button(size);
    button.setPosition(position);
    button.setFillColor(color);
    return button;
}

//==============================================================================================
// Creates centered text to be placed on a calculator button.
// Parameters:
// - font: Font used to render the text
// - str: The string to display on the button (e.g. "7", "+", "AC").
// - position: The top-left corner of the button; text will be centered inside.
// Returns:
// - A styled sf::Text object ready to draw over the button.
sf::Text createButtonText(const sf::Font &font, const std::string &str,
                          const sf::Vector2f &position) {
    sf::Text text(font, str, 45);
    text.setFillColor(sf::Color::White);
    auto bounds = text.getLocalBounds();
    sf::Vector2f origin{bounds.position.x + bounds.size.x / 2.f,
                        bounds.position.y + bounds.size.y / 2.f};
    text.setOrigin(origin);
    text.setPosition(position + sf::Vector2f(50.f, 50.f));
    return text;
}

//==============================================================================================================
// Adds special operation buttons to the calculator (e.g. "+", "-", "*", "/", "AC", "=", "<-", "x", "y", "z").
void setupSpecialButtons(std::vector<sf::RectangleShape> &buttons,
                         sf::Font &font, std::vector<sf::Text> &texts) {
    std::vector<std::string> ops = {"*", "/", "+", "-"};
    for (int i = 0; i < 4; ++i) {
        sf::Vector2f pos(340.f, 180.f + i * 110.f);
        buttons.push_back(createButton(pos));
        texts.push_back(createButtonText(font, ops[i], pos));
    }

    sf::RectangleShape eqBtn({430.f, 70.f});
    eqBtn.setFillColor(sf::Color(255, 178, 102));
    eqBtn.setPosition({10.f, 725.f});
    buttons.push_back(eqBtn);
    texts.push_back(createButtonText(font, "=", {170.f, 715.f}));

    buttons.push_back(createButton({230.f, 510.f}));
    texts.push_back(createButtonText(font, "<-", {230.f, 510.f}));

    sf::RectangleShape acBtn = createButton({340.f, 620.f});
    acBtn.setFillColor(sf::Color(255, 178, 102));
    buttons.push_back(acBtn);
    texts.push_back(createButtonText(font, "AC", {340.f, 620.f}));

    buttons.push_back(createButton({10.f, 620.f}));
    texts.push_back(createButtonText(font, "x", {10.f, 620.f}));
    buttons.push_back(createButton({120.f, 620.f}));
    texts.push_back(createButtonText(font, "y", {120.f, 620.f}));
    buttons.push_back(createButton({230.f, 620.f}));
    texts.push_back(createButtonText(font, "z", {230.f, 620.f}));

    // sin, cos, tan buttons
    buttons.push_back(createButton({450.f, 290.f}));
    texts.push_back(createButtonText(font, "sin", {450.f, 290.f}));
    buttons.push_back(createButton({450.f, 400.f}));
    texts.push_back(createButtonText(font, "cos", {450.f, 400.f}));
    buttons.push_back(createButton({450.f, 510.f}));
    texts.push_back(createButtonText(font, "tan", {450.f, 510.f}));

    // Mode
    buttons.push_back(createButton({450.f, 620.f}));
    texts.push_back(createButtonText(font, "Mode", {450.f, 620.f}));

    // Square
    buttons.push_back(createButton({450.f, 725.f}, sf::Color(0, 128, 128), {430.f, 70.f}));
    texts.push_back(createButtonText(font, "x^2", {450.f, 725.f}));
}