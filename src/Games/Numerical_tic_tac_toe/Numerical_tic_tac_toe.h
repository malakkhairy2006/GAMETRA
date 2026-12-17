/**
 * @file Numerical_Tic_Tac_Toe.h
 * @brief Defines the Numerical Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Numerical_Board`: A specialized board class for the Numerical Tic-Tac-Toe game.
 * - `Numerical_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef NUMERICAL_TIC_TAC_TOE_H
#define NUMERICAL_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>

using namespace std;

// 1. Numerical_Board Class
//**************************************

class Numerical_Board : public bgf::Board<int>
{
private:
    // store numbers used before
    vector<int> usedNumbers;

    // check if num used before or not
    bool isNumberUsed(int num) const;

public:
    Numerical_Board();

    bool update_board(const bgf::Move<int>& move) override; //update
    bool is_win(const bgf::Player<int>& player) const override; // check which player won
    bool is_draw(const bgf::Player<int>& player) const override; //check التعادل

    vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

    unique_ptr<bgf::Board<int>> clone() const override; // copy of the board (used by Smart AI)
};

//2. Numerical_UI Class
//***********************************

class Numerical_UI : public bgf::ConsoleUI<int>
{
private:
    //0 is blank not even or odd
    vector<int> odd_nums;  // (1, 3, 5, 7, 9)
    vector<int> even_nums; // (2, 4, 6, 8)

    bgf::PlayerType prompt_player_type_no_ai(const string& label);

    void display_available_nums(const bgf::Player<int>& player) const; // available options
    int get_valid_num(const bgf::Player<int>& player); // make user choose then check if correct

public:
    Numerical_UI();
    ~Numerical_UI() = default;

    shared_ptr<bgf::Player<int>> create_player(
        const string& name,
        int symbol,
        bgf::PlayerType type
    );

    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override;

    optional<bgf::Move<int>> get_human_move(
        const bgf::Player<int>& player
    ) override;
};

#endif //NUMERICAL_TIC_TAC_TOE_H
