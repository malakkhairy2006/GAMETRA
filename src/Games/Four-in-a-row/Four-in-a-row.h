
#pragma once

#include "BoardGame_Framework.h"

#include <memory>
#include <vector>
#include <string>

class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    // Find the lowest empty row in a column.
    int find_available_row(int col) const;

    // Check four connected cells in a direction.
    bool check_direction(
        int row,
        int col,
        int dr,
        int dc,
        char symbol
    ) const;

public:
    FourInARowBoard();

    bool update_board(
        const bgf::Move<char>& move
    ) override;

    bool undo_move(
        const bgf::Move<char>& move
    ) override;

    bool is_win(
        const bgf::Player<char>& player
    ) const override;

    bool is_draw(
        const bgf::Player<char>& player
    ) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>>
    get_valid_moves(char symbol) const override;
};


class FourInARowConsoleUI : public bgf::ConsoleUI<char> {
public:
    FourInARowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
    setup_players() override;

    std::optional<bgf::Move<char>>
    get_human_move(
        const bgf::Player<char>& player
    ) override;
};
