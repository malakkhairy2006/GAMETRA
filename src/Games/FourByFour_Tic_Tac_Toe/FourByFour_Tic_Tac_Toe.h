
#ifndef FOUR_BY_FOUR_TIC_TAC_TOE_H
#define FOUR_BY_FOUR_TIC_TAC_TOE_H

#include "BoardGame_Framework.h"

#include <optional>
#include <vector>

class FourByFourBoard : public bgf::Board<char> {
private:
    bool has_three_in_a_row(char symbol) const;

    bool is_adjacent(
        int from_x,
        int from_y,
        int to_x,
        int to_y
    ) const;

public:
    FourByFourBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>>
    get_valid_moves(char symbol) const;
};

class FourByFourConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourByFourConsoleUI();

    std::optional<bgf::Move<char>>
    get_human_move(const bgf::Player<char>& player) override;
};

#endif
