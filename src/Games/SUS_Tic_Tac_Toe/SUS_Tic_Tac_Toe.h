
/**
 * @file SUS.h
 * @brief Defines the SUS game specific classes.
 *
 * This file provides:
 * - `SUS_Board`: A specialized board class for the SUS game.
 * - `SUS_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef SUS_TIC_TAC_TOE_H
#define SUS_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>

using namespace std;

// 1. SUS_Board Class
//**************************************

class SUS_Board : public bgf::Board<char>
{
private:
    // store scores for each player
    int scoreS = 0;
    int scoreU = 0;

public:
    SUS_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board and count SUS sequences
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

// 2. SUS_UI Class
//***********************************

class SUS_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_no_ai(const string& label);

public:
    SUS_UI();
    ~SUS_UI() = default;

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

#endif // SUS_H
