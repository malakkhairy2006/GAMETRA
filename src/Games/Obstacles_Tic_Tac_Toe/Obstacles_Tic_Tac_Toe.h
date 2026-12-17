
/**
 * @file Obstacles_Tic_Tac_Toe.h
 * @brief Defines the Obstacles Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Obstacles_Board`: A specialized board class for Obstacles Tic-Tac-Toe.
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
#include <limits>
#include <random>
#include <utility>

using namespace std;

// 1. Obstacles_Board Class
//**************************************

class Obstacles_Board : public bgf::Board<char>
{
private:
    int roundMoves = 0;

    // add two random obstacles after each round
    void add_obstacles();

    // check if player has four in a row
    bool has_four(char symbol) const;

public:
    Obstacles_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. Obstacles_UI Class
//***********************************

class Obstacles_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_no_ai(const string& label);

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

#endif // OBSTACLES_TIC_TAC_TOE_H
