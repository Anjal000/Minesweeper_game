#pragma once
// tracks what state the game is in 
enum class GameState
{
    PLAYING,
    WIN,
    LOSE
};
extern GameState gameState;
