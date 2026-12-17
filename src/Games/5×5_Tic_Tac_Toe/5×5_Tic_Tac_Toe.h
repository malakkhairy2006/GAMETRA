#pragma once

#include "BoardGame_Framework.h"

class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    char get_opponent_symbol(char symbol) const;
    int count_sequences(char symbol) const;

public:
    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    bool undo_move(const bgf::Move<char>& move) override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
