#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <string>
#include <iostream>
#include <cctype>

using namespace std;
using namespace sf;

class window {
public:

    string name;

    string givename() {
        return name;
    }

    void setText(sf::Text& text, float x, float y) {
        sf::FloatRect textRect = text.getLocalBounds();
        text.setOrigin(textRect.left + textRect.width / 2.0f,
            textRect.top + textRect.height / 2.0f);
        text.setPosition(sf::Vector2f(x, y));
    }

    string formatName(const string& input) {
        if (input.empty()) return "";

        string formatted = input;
        formatted[0] = toupper(formatted[0]); // Capitalize the first letter
        for (size_t i = 1; i < formatted.size(); ++i) {
            formatted[i] = tolower(formatted[i]); // Lowercase for the rest
        }
        return formatted;
    }


    int welcome() {

        int a = 0;

        RenderWindow window(VideoMode((25 * 32), (16 * 32) + 100), "Minesweeper");

        RectangleShape shape;
        shape.setSize(Vector2f((25 * 32), (16 * 32) + 100));
        shape.setFillColor(Color::Blue);

        Font fo;
        if (!fo.loadFromFile("C:\\prac1\\prac1\\Project 3 - Minesweeper Spring 2024\\files\\font.ttf")) {
            cerr << "Error loading font\n";
            return -1; // Exit if font loading fails
        }

        // Welcome Text
        Text te;
        te.setFont(fo);
        te.setString("WELCOME TO MINESWEEPER!");
        te.setCharacterSize(24);
        te.setStyle(Text::Bold | Text::Underlined);
        setText(te, float(25 * 16), float((16 * 16) - 100));

        // Prompt Text
        Text tex;
        tex.setFont(fo);
        tex.setString("Enter your name:");
        tex.setCharacterSize(20);
        tex.setStyle(Text::Bold);
        setText(tex, float(25 * 16), float((16 * 16) - 25));

        // User Input Text
        Text userText;
        userText.setFont(fo);
        userText.setCharacterSize(18);
        userText.setFillColor(Color::Yellow);
        userText.setStyle(Text::Bold);
        setText(userText, float(25 * 16), float((16 * 16) + 10));

        // Cursor Text
        Text cursorText;
        cursorText.setFont(fo);
        cursorText.setCharacterSize(18);
        cursorText.setFillColor(Color::Yellow);
        cursorText.setString("|");

        string userInput; // String to store raw user input
        bool showCursor = true;
        sf::Clock clock; // Timer for blinking effect

        while (window.isOpen()) {
            Event event;
            while (window.pollEvent(event)) {
                if (event.type == Event::Closed) {
                    window.close();
                }

                // Handle text input
                if (event.type == sf::Event::TextEntered) {
                    if (!userInput.empty() && event.text.unicode == 13) { 
                        name = userInput;
                        window.close();
                        a = 1;

                    }
                    else if (event.text.unicode == '\b') { // Backspace
                        if (!userInput.empty()) {
                            userInput.pop_back();
                        }
                    }
                    else if (isalpha(event.text.unicode) && userInput.size() < 10) { // Only accept letters, max 10 chars
                        userInput += static_cast<char>(event.text.unicode);
                    }

                    // Update the user text to display formatted input
                    userText.setString(formatName(userInput));

                    // Recalculate position to keep text centered
                    sf::FloatRect userTextBounds = userText.getGlobalBounds();
                    userText.setPosition(
                        (window.getSize().x - userTextBounds.width) / 2, // Center horizontally
                        float((16 * 16) + 10)                           // Keep vertical position constant
                    );
                }
            }

            // Blink cursor logic
            if (clock.getElapsedTime().asMilliseconds() > 500) {
                showCursor = !showCursor;
                clock.restart();
            }

            // Update cursor position (right after the user input)
            sf::FloatRect userTextBounds = userText.getGlobalBounds();
            cursorText.setPosition(userTextBounds.left + userTextBounds.width, userTextBounds.top - 5);

            // Draw everything
            window.clear();
            window.draw(shape);
            window.draw(te);
            window.draw(tex);
            window.draw(userText);

            if (showCursor) {
                window.draw(cursorText);
            }

            window.display();
        }
        return a;

    }

} win;

// Function to center text at a specific position


// Function to format input: Capitalize the first letter, make the rest lowercase



