
/**
 * @file Four_by_Four_Tic_Tac_Toe.h
 * @brief Defines the Four by Four Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Four_by_Four_Board`: A specialized board class for Four by Four Tic-Tac-Toe.
 * - `Four_by_Four_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef FOUR_BY_FOUR_TIC_TAC_TOE_H
#define FOUR_BY_FOUR_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>
#include <limits>
#include <utility>
#include <cstdlib>

using namespace std;

// 1. Four_by_Four_Board Class
//**************************************

class Four_by_Four_Board : public bgf::Board<char>
{
private:
    // check if player has three in a row
    bool has_three(char symbol) const;

public:
    Four_by_Four_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. Four_by_Four_UI Class
//***********************************

class Four_by_Four_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_no_ai(const string& label);

public:
    Four_by_Four_UI();
    ~Four_by_Four_UI() = default;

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

#endif // FOUR_BY_FOUR_TIC_TAC_TOE_H
