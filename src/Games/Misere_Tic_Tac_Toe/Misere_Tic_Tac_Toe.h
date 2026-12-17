/**
 * @file Misere_Tic_Tac_Toe.h
 * @brief Defines the Misere Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Misere_Board`: A specialized board class for Misere Tic-Tac-Toe.
 * - `Misere_AI_Player`: A smart computer player for this game.
 * - `Misere_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef MISERE_TIC_TAC_TOE_H
#define MISERE_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>
#include <limits>

using namespace std;

// 1. Misere_Board Class
//**************************************

class Misere_Board : public bgf::Board<char>
{
private:
    // check if a player has three in a row
    bool has_three(char symbol) const;

public:
    Misere_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_lose(const bgf::Player<char>& player) const override; // check if player completed a line
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. Misere_AI_Player Class
//**************************************

class Misere_AI_Player : public bgf::Player<char>
{
private:
    // check if a player has three in a row
    bool has_three(const vector<vector<char>>& currentBoard, char symbol) const;

    // calculate the best move using minimax
    int minimax(
        vector<vector<char>>& currentBoard,
        char currentSymbol,
        char aiSymbol,
        int depth
    ) const;

public:
    Misere_AI_Player(const string& name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

// 3. Misere_UI Class
//***********************************

class Misere_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_with_ai(const string& label);

public:
    Misere_UI();
    ~Misere_UI() = default;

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

#endif // MISERE_TIC_TAC_TOE_H
