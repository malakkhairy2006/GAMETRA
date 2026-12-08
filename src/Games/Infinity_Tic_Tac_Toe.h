
/**
 * @file Infinity_Tic_Tac_Toe.h
 * @brief Defines the Infinity Tic-Tac-Toe specific classes.
 *
 * Rules:
 * - 3x3 board, Player 1 is X and Player 2 is O.
 * - After 6 total moves (on the 7th move), the oldest mark on the board disappears after each turn,
 *   so each player has 3 marks on the board at most.
 * - First player to make 3 in a row before any of those marks vanish wins (the game has no draw).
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
#include <deque>
#include <optional>
#include <utility>

using namespace std;

// 1. Infinity_Board Class
//**************************************

class Infinity_Board : public bgf::Board<char>
{
private:
    // positions of all marks on the board (oldest first)
    deque<pair<int, int>> history;

    // check if a symbol has 3 in a row
    bool has_won(char symbol) const;

public:
    static constexpr char BLANK = ' ';
    static constexpr int SIZE = 3;
    static constexpr int MAX_MARKS = 6; // total marks allowed on the board

    Infinity_Board();

    bool update_board(const bgf::Move<char>& move) override; //update
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_draw(const bgf::Player<char>& player) const override; //check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    unique_ptr<bgf::Board<char>> clone() const override; // copy of the board (used by Smart AI)

    // the mark that will disappear after the next move (if the board already has 6 marks)
    optional<pair<int, int>> get_next_to_disappear() const;
};

//2. Infinity_UI Class
//***********************************

class Infinity_UI : public bgf::ConsoleUI<char>
{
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

#endif //INFINITY_TIC_TAC_TOE_H
