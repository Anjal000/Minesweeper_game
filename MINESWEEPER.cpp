#include <SFML/Graphics.hpp>
#include <iostream>
#include <SFML/System.hpp>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <map>
#include <unordered_map>
#include "RANDOM.h"
#include "TEXTUREMANAGER.h"
#include "BOARD.h"
#include "ENUM.h"
#include "WELCOME.h"
#include "LEADERBOARD.h"
using namespace std;

void InitializeBoardFromFile(Board& board, const string& filename)
{
    ifstream file(filename);
    string line;

    if (!file.is_open())
    {
        cerr << "Error opening file: " << filename << endl;
        return;
    }

    // read the file and initialize the board
    for (int i = 0; i < board.numRows; ++i)
    {
        if (getline(file, line))
        {
            for (int j = 0; j < board.numCols && j < line.size(); ++j)
            {
                // '0' represents an empty space, and '1' represents a mine
                if (line[j] == '0')
                {
                    board.board[i][j].isMine = false;
                }
                else if (line[j] == '1')
                {
                    board.board[i][j].isMine = true;
                }
            }
        }
    }
    //board.minesRemaining = board.numMines;
    file.close();
}

Board ReadBoardFile(string configFile)
{
    ifstream file(configFile);
    string line;
    if (!file.is_open())
    {
        cerr << "Error opening file: " << configFile << endl;
        Board board;
        return board;
    }

    getline(file, line);
    int numCols = stoi(line);

    getline(file, line);
    int numRows = stoi(line);

    getline(file, line);
    int numMines = stoi(line);

    Board board(numCols, numRows, numMines);
    board.minesRemaining = numMines;


    return board;
}


bool isMouseClicked(sf::Sprite& sprite, sf::RenderWindow& window)
{
    sf::Vector2i mousePos = sf::Mouse::getPosition(window);
    return sprite.getGlobalBounds().contains(static_cast<sf::Vector2f>(mousePos)) && sf::Mouse::isButtonPressed(sf::Mouse::Left);
}


// for testing buttons
void InitializeTest(Board& board, const string& configFile)
{
    //board.RestartBoard();
    InitializeBoardFromFile(board, configFile);
}


GameState gameState = GameState::PLAYING;


void updateTimerSprites(vector<Sprite>& digitSprites, Texture& digitTexture, int timeInSeconds) {
    // Extract individual digits
    int minutes = timeInSeconds / 60;
    int seconds = timeInSeconds % 60;

    int digits[4] = {
        minutes / 10, // Tens of minutes
        minutes % 10, // Units of minutes
        seconds / 10, // Tens of seconds
        seconds % 10  // Units of seconds
    };

    // Update sprite texture rectangles
    for (int i = 0; i < 4; ++i) {
        digitSprites[i].setTextureRect(IntRect(digits[i] * 21, 0, 21, 32)); // Assuming each digit is 21x32
    }
}


// At the top of your file or within a class


int can = 1;

int main()
{
    static Clock debugModeClock;
    bool debugModeTimerActive = false;
    bool debugButtonClicked = false;

    unordered_map<string, sf::Texture> textures;
    sf::Sprite tileHidden(TextureManager::GetTexture("tile_hidden"));
    sf::Sprite tileRevealed(TextureManager::GetTexture("tile_revealed"));
    sf::Sprite flag(TextureManager::GetTexture("flag"));
    sf::Sprite faceWinSprite(TextureManager::GetTexture("face_win"));
    sf::Sprite faceLoseSprite(TextureManager::GetTexture("face_lose"));
    sf::Sprite mineSprite(TextureManager::GetTexture("mine"));
    sf::Sprite num1Sprite(TextureManager::GetTexture("number_1"));
    sf::Sprite num2Sprite(TextureManager::GetTexture("number_2"));
    sf::Sprite num3Sprite(TextureManager::GetTexture("number_3"));
    sf::Sprite num4Sprite(TextureManager::GetTexture("number_4"));
    sf::Sprite num5Sprite(TextureManager::GetTexture("number_5"));
    sf::Sprite num6Sprite(TextureManager::GetTexture("number_6"));
    sf::Sprite num7Sprite(TextureManager::GetTexture("number_7"));
    sf::Sprite num8Sprite(TextureManager::GetTexture("number_8"));
    sf::Sprite digitsSprite(TextureManager::GetTexture("digits"));

    int b = win.welcome();
    string name = win.givename();


    int a = 1;
    

    if (b) {
        auto board = ReadBoardFile("C:\\Project1\\Project1\\Project 3 - Minesweeper Spring 2024\\files\\config.cfg");
        sf::RenderWindow window(sf::VideoMode(board.numCols * 32, board.numRows * 32 + 100), "SFML works!");
        
        sf::Sprite faceHappySprite(TextureManager::GetTexture("face_happy"));
        faceHappySprite.setPosition(800 / 2 + 6, 600 - 74);

        sf::Sprite debugSprite(TextureManager::GetTexture("debug"));
        debugSprite.setPosition(800 / 2 + 104, 600 - 74);



        sf::Sprite test1Sprite;
        test1Sprite.setPosition(800 / 2 + 168, 600 - 74);

        // Declare two textures
        sf::Texture texture1;
        sf::Texture texture2;

        // Load textures
        texture1.loadFromFile("C:\\Project1\\Project1\\Project 3 - Minesweeper Spring 2024\\files\\images\\pause.png");
        texture2.loadFromFile("C:\\Project1\\Project1\\Project 3 - Minesweeper Spring 2024\\files\\images\\play.png");

        // Set initial texture
        test1Sprite.setTexture(texture1);

        // Variable to track current texture
        bool isTexture1 = true;


        sf::Sprite test2Sprite(TextureManager::GetTexture("leaderboard"));
        test2Sprite.setPosition(800 / 2 + 208 + 24, 600 - 74);

        sf::Sprite test3Sprite(TextureManager::GetTexture("digits"));
        test3Sprite.setPosition(800 / 2 + 208 + 64 + 40, 600 - 60);


        Texture digitTexture;

        digitTexture.loadFromFile("C:\\Project1\\Project1\\Project 3 - Minesweeper Spring 2024\\files\\images\\digits.png");

        // Create digit sprites
        vector<Sprite> digitSprites(4, Sprite(digitTexture));
        for (int i = 0; i < 4; ++i) {
            digitSprites[i].setPosition(800 / 2 + 208 + 64 + 27 + i * 25, 600 - 60); // Position digits horizontally
        }

        // Clock for timer
        Clock clock;
        int displayedTime = 0;
         // To save the original state of the board


        board.InitializeBoardWithMines(board);
        board.minesRemaining = board.numMines;
        bool mineClicked = false;
        bool gameEnded = false;
        bool debugButtonClicked = false;
        bool testButtonClicked = false;
        GameState gameState = GameState::PLAYING;


        while (b && window.isOpen())
        {
            if (board.IsGameWon())
            {
                gameState = GameState::WIN;
            }

            sf::Event event;
            while (window.pollEvent(event))
            {
                // HANDLING GAME LOGIC
                if (!gameEnded)
                {
                    if (event.type == sf::Event::Closed)
                        window.close();

                    if (event.type == sf::Event::MouseButtonPressed)
                    {
                        if (event.mouseButton.button == sf::Mouse::Left)
                        {

                            //get the row and column the user clicked on
                            int row = static_cast<int>(sf::Mouse::getPosition(window).y / 32.0f);
                            int col = static_cast<int>(sf::Mouse::getPosition(window).x / 32.0f);

                            if (isTexture1 && isMouseClicked(faceHappySprite, window))
                            {
                                gameState = GameState::PLAYING;
                                mineClicked = false;
                                gameEnded = false;
                                testButtonClicked = false;
                                board.RestartBoard();
                                board.debugMode = false;
                            }  
                            else if (isMouseClicked(test1Sprite, window))
                            {
                                Board b;
                                if (isTexture1)
                                {
                                    test1Sprite.setTexture(texture2);
                                }
                                else
                                {
                                    test1Sprite.setTexture(texture1);
                                }
                                isTexture1 = !isTexture1;

                                

                                // Reset other game variables if necessary
                                gameState = GameState::PLAYING;
                                mineClicked = false;
                                gameEnded = false;
                                /*board.RestartBoard();*/
                                board.debugMode = false;

                                // Handle debug mode as needed
                            }


                            else if (isTexture1 && isMouseClicked(test2Sprite, window))
                            {
                                gameState = GameState::PLAYING;
                                mineClicked = false;
                                gameEnded = false;
                                /*board.RestartBoard();*/
                                board.debugMode = false;
                                /*InitializeTest(board, "boards/testboard2.brd");*/
                                lead.leaderboard(a);

                            }
                            else if (isMouseClicked(test3Sprite, window))
                            {
                                gameState = GameState::PLAYING;
                                mineClicked = false;
                                gameEnded = false;
                                /*board.RestartBoard();*/
                                board.debugMode = false;
                                /*InitializeTest(board, "boards/testboard3.brd");*/
                            }

                            if (isTexture1 && row < board.numRows && col < board.numCols && board.board[row][col].isHidden)
                            {
                                // checks if the tile has a mine
                                if (board.board[row][col].isMine)
                                {
                                    // reveal the clicked mine
                                    board.board[row][col].isHidden = false;

                                    // reveal all mines on the board
                                    for (int r = 0; r < board.numRows; ++r)
                                    {
                                        for (int c = 0; c < board.numCols; ++c)
                                        {
                                            if (board.board[r][c].isMine)
                                            {
                                                board.board[r][c].isHidden = false;
                                                board.board[r][c].hasFlag = false;
                                            }
                                        }
                                    }

                                    mineClicked = true;
                                    gameEnded = true;
                                }

                                else
                                {
                                    board.AdjacentMines();

                                    if (board.board[row][col].adjacentMines == 0)
                                    {
                                        // recursively reveal adjacent spaces
                                        board.RevealAdjacentSpaces(col, row);
                                    }
                                    else
                                    {
                                        // reveal the clicked space
                                        board.RevealSpace(col, row);
                                    }


                                }

                            }

                        }

                        else if (event.mouseButton.button == sf::Mouse::Right)
                        {
                            //get the row and column the user clicked on
                            int row = (int)sf::Mouse::getPosition(window).y / 32.0f;
                            int col = (int)sf::Mouse::getPosition(window).x / 32.0f;
                            board.SetFlag(col, row);
                        }
                    }
                }
            }


            window.clear(sf::Color::White);

            // REPLACE THE FACES TO LOSING AND WINNING/USE TEST BUTTONS POST WIN OR LOSE

            if (mineClicked)
            {
                faceLoseSprite.setTexture(TextureManager::GetTexture("face_lose"));
                faceLoseSprite.setPosition(faceHappySprite.getPosition());
                window.draw(faceLoseSprite);

                

                if (isMouseClicked(faceLoseSprite, window))
                {
                    gameState = GameState::PLAYING;
                    mineClicked = false;
                    gameEnded = false;
                    board.RestartBoard();
                    board.debugMode = false;
                }
                

                else if (isMouseClicked(test1Sprite, window))
                {
                    //gameState = GameState::PLAYING;
                    //mineClicked = false;
                    //gameEnded = false;
                    ///*board.RestartBoard();*/
                    //board.debugMode = false;
                    /*InitializeTest(board, "C:\\Project1\\Project1\\Project 3 - Minesweeper Spring 2024\\files\\test11.brd");*/
                    

                }
                else if (isTexture1 && isMouseClicked(test2Sprite, window))
                {
                    gameState = GameState::PLAYING;
                    mineClicked = false;
                    gameEnded = false;
                    /*board.RestartBoard();*/
                    board.debugMode = false;
                    /*InitializeTest(board, "boards/testboard2.brd");*/
                    lead.leaderboard(a);
                }
                else if (isMouseClicked(test3Sprite, window))
                {
                    gameState = GameState::PLAYING;
                    mineClicked = false;
                    gameEnded = false;
                    /*board.RestartBoard();*/
                    board.debugMode = false;
                    /*InitializeTest(board, "boards/testboard3.brd");*/
                }
            }
            else if (gameState == GameState::WIN)
            {
                map<int, string> mp;

                faceWinSprite.setTexture(TextureManager::GetTexture("face_win"));
                faceWinSprite.setPosition(faceHappySprite.getPosition());
                window.draw(faceWinSprite);

                for (int r = 0; r < board.numRows; ++r)
                {
                    for (int c = 0; c < board.numCols; ++c)
                    {
                        if (board.board[r][c].isMine)
                        {
                            board.board[r][c].hasFlag = true;
                        }
                    }
                }
                string timee = lead.secondsToMinutes(displayedTime);
                lead.appendNameToFile("leaderboard.txt", name, timee);
                lead.leaderboard(a);
                can = 0;
                if (isMouseClicked(faceWinSprite, window))
                {
                    gameState = GameState::PLAYING;
                    mineClicked = false;
                    gameEnded = false;
                    board.RestartBoard();
                    board.debugMode = false;
                }

                else if (isMouseClicked(test1Sprite, window))
                {
                    //gameState = GameState::PLAYING;
                    //mineClicked = false;
                    //gameEnded = false;
                    ///*board.RestartBoard();*/
                    //board.debugMode = false;
                    /*InitializeTest(board, "C:\\Project1\\Project1\\Project 3 - Minesweeper Spring 2024\\files\\test11.brd");*/
                    
                }
                else if (isTexture1 && isMouseClicked(test2Sprite, window))
                {
                    gameState = GameState::PLAYING;
                    mineClicked = false;
                    gameEnded = false;
                   /* board.RestartBoard();*/
                    board.debugMode = false;
                    /*InitializeTest(board, "boards/testboard2.brd");*/
                    lead.leaderboard(a);
                }
                else if (isMouseClicked(test3Sprite, window))
                {
                    gameState = GameState::PLAYING;
                    mineClicked = false;
                    gameEnded = false;
                    /*board.RestartBoard();*/
                    board.debugMode = false;
                    /* InitializeTest(board, "boards/testboard3.brd");*/
                    
                }
            }

            else
            {
                window.draw(faceHappySprite);
            }

            // DRAWING TILES

            for (auto& row : board.board)
            {
                for (auto& tile : row)
                {
                    if (tile.isHidden)
                    {
                        tileHidden.setPosition(tile.col * 32.0f, tile.row * 32.0f);
                        window.draw(tileHidden);
                    }
                    else
                    {
                        tileRevealed.setPosition(tile.col * 32.0f, tile.row * 32.0f);
                        window.draw(tileRevealed);

                        if (!tile.isMine && tile.adjacentMines > 0 && !tile.isHidden)
                        {
                            int digit = tile.adjacentMines;
                            sf::Sprite digitSprite;

                            switch (digit)
                            {
                            case 1:
                                digitSprite = num1Sprite;
                                break;
                            case 2:
                                digitSprite = num2Sprite;
                                break;
                            case 3:
                                digitSprite = num3Sprite;
                                break;
                            case 4:
                                digitSprite = num4Sprite;
                                break;
                            case 5:
                                digitSprite = num5Sprite;
                                break;
                            case 6:
                                digitSprite = num6Sprite;
                                break;
                            case 7:
                                digitSprite = num7Sprite;
                                break;
                            case 8:
                                digitSprite = num8Sprite;
                                break;
                            default:
                                break;
                            }

                            digitSprite.setPosition(tile.col * 32.0f, tile.row * 32.0f);
                            window.draw(digitSprite);
                        }
                    }


                    if (tile.hasFlag)
                    {
                        flag.setPosition(tile.col * 32.0f, tile.row * 32.0f);
                        window.draw(flag);
                    }

                    if (tile.isMine && !tile.isHidden)
                    {
                        mineSprite.setPosition(tile.col * 32.0f, tile.row * 32.0f);
                        window.draw(mineSprite);
                    }
                }
            }

            // DEBUG MODE 

            if (isMouseClicked(debugSprite, window) && !debugButtonClicked && !mineClicked && !board.IsGameWon())
            {
                board.debugMode = true;
                debugModeClock.restart();
                debugModeTimerActive = true;
                debugButtonClicked = true;
            }

            if (!isMouseClicked(debugSprite, window))
            {
                debugButtonClicked = false;
            }

            // In your timing check
            if (board.debugMode && debugModeTimerActive)
            {
                sf::Time elapsed = debugModeClock.getElapsedTime();
                if (elapsed.asMilliseconds() >= 350)
                {
                    board.debugMode = false;
                    debugModeTimerActive = false;
                }
            }


          
            // draw mines over anything else if debug mode is active
            for (auto& row : board.board)
            {
                for (auto& tile : row)
                {
                    if (!board.debugMode && tile.isHidden)
                    {
                        // only draw hidden elements when debug mode is off
                        continue;
                    }
                }
            }

            if (board.debugMode)
            {
                // draw mines or flags based on game state and debug mode
                for (auto& row : board.board)
                {
                    for (auto& tile : row)
                    {
                        if (gameState == GameState::WIN && tile.isMine && tile.isHidden)
                        {
                            // draw flags instead of mines when the game is won
                            flag.setPosition(tile.col * 32.0f, tile.row * 32.0f);
                            window.draw(flag);
                        }
                        else if (!board.debugMode && tile.isHidden)
                        {
                            // draw hidden elements only when debug mode is off
                            continue;
                        }
                        else if (board.debugMode && tile.isMine && tile.isHidden)
                        {
                            // draw mines when debug mode is on
                            mineSprite.setPosition(tile.col * 32.0f, tile.row * 32.0f);
                            window.draw(mineSprite);
                        }
                    }
                }
            }

            // PLACING FLAG COUNTER DIGITS
            int numFlagsPlaced = board.NumFlagsPlaced();
            int digitWidth = 21;
            int digitOffset = 21;

            int hundredsDigit = board.minesRemaining / 100;
            int tensDigit = (board.minesRemaining / 10) % 10;
            int onesDigit = board.minesRemaining % 10;

            if (gameState == GameState::WIN)
            {
                // display "0" for the mine counter when the game is won
                digitsSprite.setTextureRect(sf::IntRect(0, 0, digitWidth, 32));
                digitsSprite.setPosition(800 / 2 - 370, 600 - 60);
                window.draw(digitsSprite);

                digitsSprite.setTextureRect(sf::IntRect(0, 0, digitWidth, 32));
                digitsSprite.setPosition(800 / 2 - 370 + digitOffset, 600 - 60);
                window.draw(digitsSprite);

                digitsSprite.setTextureRect(sf::IntRect(0, 0, digitWidth, 32));
                digitsSprite.setPosition(800 / 2 - 370 + 2 * digitOffset, 600 - 60);
                window.draw(digitsSprite);
            }

            else
            {
                digitsSprite.setTextureRect(sf::IntRect(hundredsDigit * digitWidth, 0, digitWidth, 32));
                digitsSprite.setPosition(800 / 2 - 370, 600 - 60);
                window.draw(digitsSprite);

                digitsSprite.setTextureRect(sf::IntRect(tensDigit * digitWidth, 0, digitWidth, 32));
                digitsSprite.setPosition(800 / 2 - 370 + digitOffset, 600 - 60);
                window.draw(digitsSprite);

                digitsSprite.setTextureRect(sf::IntRect(onesDigit * digitWidth, 0, digitWidth, 32));
                digitsSprite.setPosition(800 / 2 - 370 + 2 * digitOffset, 600 - 60);
                window.draw(digitsSprite);
            }

            

            if (isTexture1 && !mineClicked && !board.IsGameWon() && clock.getElapsedTime().asSeconds() >= 1.0f) {

                displayedTime++; // Increment the timer
                updateTimerSprites(digitSprites, digitTexture, displayedTime); // Update sprites
                clock.restart();
                can = 1;
            }
            else if (mineClicked || board.IsGameWon()) {
                displayedTime = 0;
            }

            for (auto& sprite : digitSprites) {
                window.draw(sprite);
            }


            //DRAWS BUTTONS
            window.draw(debugSprite);
            window.draw(test1Sprite);
            window.draw(test2Sprite);
            /*window.draw(test3Sprite);*/

    

            window.display();
        }
    }

    TextureManager::Clear(); // cleaning up the mess we made
    return 0;
}




