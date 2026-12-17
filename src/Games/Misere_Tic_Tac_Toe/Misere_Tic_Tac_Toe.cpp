
#include "Misere_Tic_Tac_Toe.h"

#include <iostream>

using namespace std;

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, ' ') {
}

bool MisereBoard::has_three_in_a_row(char symbol) const {

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == symbol &&
            board[1][j] == symbol &&
            board[2][j] == symbol) {
            return true;
        }
    }

    // Check main diagonal
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {
        return true;
    }

    // Check secondary diagonal
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {
        return true;
    }

    return false;
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {

    // In Misere, completing three marks means losing.
    // Therefore, the opponent wins.
    char opponent =
        (player.get_symbol() == 'X') ? 'O' : 'X';

    return has_three_in_a_row(opponent);
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {

    return has_three_in_a_row(player.get_symbol());
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {

    return n_moves == 9 &&
           !has_three_in_a_row('X') &&
           !has_three_in_a_row('O');
}

vector<bgf::Move<char>>
MisereBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = ' ';

    if (n_moves > 0)
        n_moves--;

    return true;
}

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

optional<bgf::Move<char>>
MisereConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;

    cout << player.get_name()
         << " (" << player.get_symbol() << ")"
         << ", enter row and column (0-2): ";

    if (!(cin >> row >> col))
        return nullopt;

    return bgf::Move<char>(row, col, player.get_symbol());
}
