
#include "Diamond_Tic_Tac_Toe.h"

#include <iostream>

using namespace std;

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(5, 5, ' ') {
}

bool DiamondBoard::is_valid_cell(int row, int col) const {

    if (row == 0 || row == 4)
        return col == 2;

    if (row == 1 || row == 3)
        return col >= 1 && col <= 3;

    if (row == 2)
        return col >= 0 && col <= 4;

    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (!is_valid_cell(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool DiamondBoard::has_line(
    char symbol,
    int length,
    int direction
) const {

    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (!is_valid_cell(i, j))
                continue;

            bool valid = true;

            for (int k = 0; k < length; k++) {

                int x = i + k * dx[direction];
                int y = j + k * dy[direction];

                if (!in_bounds(x, y) ||
                    !is_valid_cell(x, y) ||
                    board[x][y] != symbol) {

                    valid = false;
                    break;
                }
            }

            if (valid)
                return true;
        }
    }

    return false;
}

bool DiamondBoard::is_win(
    const bgf::Player<char>& player
) const {

    char symbol = player.get_symbol();

    // Directions:
    // 0 = Horizontal
    // 1 = Vertical
    // 2 = Diagonal down-right
    // 3 = Diagonal down-left

    bool lines3[4];
    bool lines4[4];

    for (int d = 0; d < 4; d++) {
        lines3[d] = has_line(symbol, 3, d);
        lines4[d] = has_line(symbol, 4, d);
    }

    // A line of 3 and a line of 4
    // must exist in different directions.

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (i != j && lines3[i] && lines4[j])
                return true;
        }
    }

    return false;
}

bool DiamondBoard::is_draw(
    const bgf::Player<char>& player
) const {

    return n_moves == 13 &&
           !is_win(player);
}

vector<bgf::Move<char>>
DiamondBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (is_valid_cell(i, j) &&
                board[i][j] == ' ') {

                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(5) {
}

optional<bgf::Move<char>>
DiamondConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int row, col;

    cout << player.get_name()
         << " (" << player.get_symbol() << ")"
         << ", enter row and column (0-4): ";

    if (!(cin >> row >> col))
        return nullopt;

    return bgf::Move<char>(
        row, col, player.get_symbol()
    );
}
