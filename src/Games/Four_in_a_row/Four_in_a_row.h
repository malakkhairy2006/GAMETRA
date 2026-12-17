
/**
 * @file Four_in_a_Row.h
 * @brief Defines the Four-in-a-row game specific classes.
 *
 * This file provides:
 * - `Four_Board`: A specialized board class for the Four-in-a-row game.
 * - `Four_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef FOUR_IN_A_ROW_H
#define FOUR_IN_A_ROW_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>

using namespace std;

// 1. Four_Board Class
//**************************************

class Four_Board : public bgf::Board<char>
{
private:
    // check if a symbol has four in a row
    bool has_four(char symbol) const;

public:
    Four_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_lose(const bgf::Player<char>& player) const override; // check if the other player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. Four_UI Class
//***********************************

class Four_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_no_ai(const string& label);

public:
    Four_UI();
    ~Four_UI() = default;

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

#endif // FOUR_IN_A_ROW_H
