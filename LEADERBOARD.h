#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <string>
#include <iostream>
#include <cctype>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include "WELCOME.h"

using namespace std;
using namespace sf;


struct LeaderboardEntry {
    string time; // Play time in MM:SS format
    string name; // Player name
};

class lead {

public:

    std::string secondsToMinutes(int totalSeconds) {
        int minutes = totalSeconds / 60; // Calculate minutes
        int seconds = totalSeconds % 60; // Calculate remaining seconds

        std::stringstream ss;
        ss << std::setfill('0') << std::setw(2) << minutes << ":"  // Format minutes with leading zero
            << std::setfill('0') << std::setw(2) << seconds;        // Format seconds with leading zero

        return ss.str();
    }

    void appendNameToFile(const string& filename, const string& name, const string& time) {
        ofstream file(filename, ios::app);
        if (file.is_open()) {
            file << time << "," << name << "\n";
            file.close();
        }
        else {
            cerr << "Error opening file for writing\n";
        }
    }

    vector<LeaderboardEntry> loadAndSortLeaderboard(const string& filename) {
        vector<LeaderboardEntry> entries;
        ifstream file(filename);

        if (!file.is_open()) {
            cerr << "Error: Could not open file " << filename << endl;
            return entries; // Return empty if file can't be opened
        }

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string time, name;

            if (getline(ss, time, ',') && getline(ss, name)) {
                entries.push_back({ time, name });
            }
        }
        file.close();

        // Convert MM:SS to total seconds for sorting
        auto timeToSeconds = [](const string& time) -> int {
            int minutes = stoi(time.substr(0, 2));
            int seconds = stoi(time.substr(3, 2));
            return minutes * 60 + seconds;
            };

        // Sort entries by playtime
        sort(entries.begin(), entries.end(), [&](const LeaderboardEntry& a, const LeaderboardEntry& b) {
            return timeToSeconds(a.time) < timeToSeconds(b.time);
            });

        return entries;
    }
    
    
    void leaderboard(int a) {

        RectangleShape shape;
        shape.setSize(Vector2f((25 * 32), (16 * 32) + 100));
        shape.setFillColor(Color::Blue);

        Font fo;
        if (!fo.loadFromFile("C:\\prac1\\prac1\\Project 3 - Minesweeper Spring 2024\\files\\font.ttf")) {
            cerr << "Error loading font\n";
            return; // Exit if font loading fails
        }


        sf::RenderWindow windowlead(sf::VideoMode((16 * 16) + 50, 25 * 16), "Minesweeper");
        sf::RectangleShape shapes;
        shapes.setFillColor(sf::Color::Blue);
        shapes.setSize(Vector2f((16 * 16) + 50, 25 * 16));

        Text lead;
        lead.setString("LEADERBOARD");
        lead.setFont(fo);
        lead.setCharacterSize(20);
        lead.setStyle(Text::Underlined | Text::Bold);
        win.setText(lead, float(16 * 8 + 25), float(25 * 8 - 120));


        /*Text first;
        first.setFont(fo);
        first.setCharacterSize(18);
        first.setStyle(Text::Bold);
        win.setText(first, float(16 * 8 + 25), float(25 * 8 + 20));*/

        Text entryText;
        Text asap;
        vector<LeaderboardEntry> entries = loadAndSortLeaderboard("leaderboard.txt");

        int yPosition = 16 * 8 + 25 +20;
        entryText.setFont(fo);
        entryText.setCharacterSize(18);
        entryText.setFillColor(Color::White);
        entryText.setStyle(sf::Text::Bold);

        sf::Event event;
        while (windowlead.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
                windowlead.close();
        }
        windowlead.clear();
        windowlead.draw(shape);

        windowlead.draw(lead);

        for (size_t i = 0;a && i < 5 && i < entries.size(); ++i) {
            string txt = to_string(i+1) + ".\t" + entries[i].time + "\t" + entries[i].name;
            cout << txt << endl;
            entryText.setString(txt);
            entryText.setPosition(8 * 25-165 , yPosition);
            windowlead.draw(entryText);
            yPosition += 36;
        }

        a = 0;
        windowlead.display();

        while (windowlead.isOpen()) {
            sf::Event event;
            while (windowlead.pollEvent(event))
            {
                if (event.type == sf::Event::Closed)
                    windowlead.close();
            }
        }

        return;
    }
} lead;
