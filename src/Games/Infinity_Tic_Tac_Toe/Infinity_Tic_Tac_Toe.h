
/**
 * @file Infinity_Tic_Tac_Toe.h
 * @brief Defines the Infinity Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Infinity_Board`: A specialized board class for the Infinity Tic-Tac-Toe game.
 * - `Infinity_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef INFINITY_TIC_TAC_TOE_H
#define INFINITY_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>
#include <deque>
#include <utility>

using namespace std;

// 1. Infinity_Board Class
//**************************************

class Infinity_Board : public bgf::Board<char>
{
private:
    // store positions in order
    deque<pair<int, int>> movesOrder;

public:
    Infinity_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board and remove oldest mark
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. Infinity_UI Class
//***********************************

class Infinity_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_no_ai(const string& label);

public:
    Infinity_UI();
    ~Infinity_UI() = default;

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

#endif // INFINITY_TIC_TAC_TOE_H
