
/**
 * @file Obstacles_Tic_Tac_Toe.h
 * @brief Defines the Obstacles Tic-Tac-Toe specific classes.
 *
 * Rules:
 * - 6x6 board, Player 1 is X and Player 2 is O.
 * - After every round (both players played) 2 random obstacles (#) are added on empty cells.
 * - Obstacles can't be used by any player.
 * - First player to make 4 in a row (horizontal, vertical or diagonal) wins.
 *
 * This file provides:
 * - `Obstacles_Board`: A specialized board class for the Obstacles Tic-Tac-Toe game.
 * - `Obstacles_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef OBSTACLES_TIC_TAC_TOE_H
#define OBSTACLES_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>
#include <random>

using namespace std;

// 1. Obstacles_Board Class
//**************************************

class Obstacles_Board : public bgf::Board<char>
{
private:
    // random generator used to choose the obstacles cells
    mt19937 rng;

    // add obstacles on random empty cells
    void add_obstacles(int count);

    // check if there is any empty cell left
    bool has_empty_cell() const;

    // check if a symbol has 4 in a row
    bool has_won(char symbol) const;

public:
    static constexpr char BLANK = ' ';
    static constexpr char OBSTACLE = '#';
    static constexpr int SIZE = 6;
    static constexpr int WIN_LENGTH = 4;
    static constexpr int OBSTACLES_PER_ROUND = 2;

    Obstacles_Board();

    bool update_board(const bgf::Move<char>& move) override; //update
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_draw(const bgf::Player<char>& player) const override; //check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    unique_ptr<bgf::Board<char>> clone() const override; // copy of the board (used by Smart AI)
};

//2. Obstacles_UI Class
//***********************************

class Obstacles_UI : public bgf::ConsoleUI<char>
{
public:
    Obstacles_UI();
    ~Obstacles_UI() = default;

    shared_ptr<bgf::Player<char>> create_player(
        const string& name,
        char symbol,
        bgf::PlayerType type
    );

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;
};

#endif //OBSTACLES_TIC_TAC_TOE_H
