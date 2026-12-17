
/**
 * @file Diamond_Tic_Tac_Toe.h
 * @brief Defines the Diamond Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Diamond_Board`: A specialized board class for Diamond Tic-Tac-Toe.
 * - `Diamond_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef DIAMOND_TIC_TAC_TOE_H
#define DIAMOND_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>
#include <limits>

using namespace std;

// 1. Diamond_Board Class
//**************************************

class Diamond_Board : public bgf::Board<char>
{
private:
    // check if cell belongs to the diamond shape
    bool is_valid_cell(int x, int y) const;

    // store all lines of three and four
    vector<vector<pair<int, int>>> get_lines(int length) const;

    // check if player completed two lines
    bool has_winning_combination(char symbol) const;

public:
    Diamond_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_lose(const bgf::Player<char>& player) const override; // check if the other player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. Diamond_UI Class
//***********************************

class Diamond_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_no_ai(const string& label);

public:
    Diamond_UI();
    ~Diamond_UI() = default;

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

#endif // DIAMOND_TIC_TAC_TOE_H
