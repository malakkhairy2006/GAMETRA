
/**
 * @file Word_Tic_Tac_Toe.h
 * @brief Defines the Word Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Word_Board`: A specialized board class for Word Tic-Tac-Toe.
 * - `Word_AI_Player`: A smart computer player for this game.
 * - `Word_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef WORD_TIC_TAC_TOE_H
#define WORD_TIC_TAC_TOE_H

#include "../../../include/BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>
#include <set>

using namespace std;

// 1. Word_Board Class
//**************************************

class Word_Board : public bgf::Board<char>
{
private:
    // store all valid words
    set<string> dictionary;

    // check if the word is valid
    bool is_valid_word(const string& word) const;

    // check possible words for the smart AI
    int count_possible_words(const vector<vector<char>>& currentBoard) const;

public:
    Word_Board();

    bool update_board(const bgf::Move<char>& move) override; // update board
    bool is_win(const bgf::Player<char>& player) const override; // check which player won
    bool is_draw(const bgf::Player<char>& player) const override; // check التعادل

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    optional<bgf::Move<char>> get_smart_move() const;
};

// 2. Word_AI_Player Class
//**************************************

class Word_AI_Player : public bgf::Player<char>
{
public:
    Word_AI_Player(const string& name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

// 3. Word_UI Class
//***********************************

class Word_UI : public bgf::ConsoleUI<char>
{
private:
    bgf::PlayerType prompt_player_type_with_ai(const string& label);

public:
    Word_UI();
    ~Word_UI() = default;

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

#endif // WORD_TIC_TAC_TOE_H
