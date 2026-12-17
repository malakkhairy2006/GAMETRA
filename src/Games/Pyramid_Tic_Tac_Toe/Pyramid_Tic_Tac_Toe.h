
/**
 * @file Pyramid_Tic_Tac_Toe.h
 * @brief Defines the Pyramid Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Pyramid_Board`: A specialized board class for Pyramid Tic-Tac-Toe.
 * - `Pyramid_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef PYRAMID_TIC_TAC_TOE_H
#define PYRAMID_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>
#include <limits>

using namespace std;

// 1. Pyramid_Board Class
//**************************************

class Pyramid_Board : public bgf::Board<char>
{
private:
    // check if cell belongs to the pyramid shape
    bool is_valid_cell(int x, int y) const;

    // check if player has three in a row
    bool has_three(char symbol) const;

public:
    Pyramid_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. Pyramid_UI Class
//***********************************

class Pyramid_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_no_ai(const string& label);

public:
    Pyramid_UI();
    ~Pyramid_UI() = default;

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

#endif // PYRAMID_TIC_TAC_TOE_H
