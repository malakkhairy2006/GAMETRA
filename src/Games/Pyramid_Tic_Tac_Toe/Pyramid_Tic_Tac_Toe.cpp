
#include "Pyramid_Tic_Tac_Toe.h"

#include <iostream>

using namespace std;

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, ' ') {
}

bool PyramidBoard::is_valid_cell(
    int row,
    int col
) const {

    if (row == 0)
        return col == 2;

    if (row == 1)
        return col >= 1 && col <= 3;

    if (row == 2)
        return col >= 0 && col <= 4;

    return false;
}

bool PyramidBoard::update_board(
    const bgf::Move<char>& move
) {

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

bool PyramidBoard::has_three_in_a_row(
    char symbol
) const {

    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {

            if (!is_valid_cell(i, j))
                continue;

            for (int d = 0; d < 4; d++) {

                bool found = true;

                for (int k = 0; k < 3; k++) {

                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (!in_bounds(x, y) ||
                        !is_valid_cell(x, y) ||
                        board[x][y] != symbol) {

                        found = false;
                        break;
                    }
                }

                if (found)
                    return true;
            }
        }
    }

    return false;
}

bool PyramidBoard::is_win(
    const bgf::Player<char>& player
) const {

    return has_three_in_a_row(
        player.get_symbol()
    );
}

bool PyramidBoard::is_draw(
    const bgf::Player<char>& player
) const {

    return n_moves == 9 &&
           !has_three_in_a_row('X') &&
           !has_three_in_a_row('O');
}

vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 5; j++) {

            if (is_valid_cell(i, j) &&
                board[i][j] == ' ') {

                moves.emplace_back(
                    i, j, symbol
                );
            }
        }
    }

    return moves;
}

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int row, col;

    cout << player.get_name()
         << " (" << player.get_symbol() << ")"
         << ", enter row and column: ";

    if (!(cin >> row >> col))
        return nullopt;

    return bgf::Move<char>(
        row, col, player.get_symbol()
    );
}
