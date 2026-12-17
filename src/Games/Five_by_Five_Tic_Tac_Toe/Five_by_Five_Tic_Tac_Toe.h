
/**
 * @file Five_by_Five_Tic_Tac_Toe.h
 * @brief Defines the 5x5 Tic-Tac-Toe game specific classes.
 *
 * This file provides:
 * - `Five_Board`: A specialized board class for the 5x5 Tic-Tac-Toe game.
 * - `Five_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef FIVE_BY_FIVE_TIC_TAC_TOE_H
#define FIVE_BY_FIVE_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>

using namespace std;

// 1. Five_Board Class
//**************************************

class Five_Board : public bgf::Board<char>
{
private:
    // store scores for each player
    int scoreX = 0;
    int scoreO = 0;

public:
    Five_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board and count three in a row
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_lose(const bgf::Player<char>& player) const override; // check if the other player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. Five_UI Class
//***********************************

class Five_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_no_ai(const string& label);

public:
    Five_UI();
    ~Five_UI() = default;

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

#endif // FIVE_BY_FIVE_TIC_TAC_TOE_H
