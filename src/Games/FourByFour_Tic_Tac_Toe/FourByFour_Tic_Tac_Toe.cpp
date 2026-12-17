
#include "FourByFour_Tic_Tac_Toe.h"

#include <iostream>

using namespace std;

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, ' ') {

    // Player X starting positions
    board[0][0] = 'X';
    board[0][1] = 'X';
    board[1][0] = 'X';
    board[1][1] = 'X';

    // Player O starting positions
    board[2][2] = 'O';
    board[2][3] = 'O';
    board[3][2] = 'O';
    board[3][3] = 'O';

    n_moves = 8;
}

bool FourByFourBoard::is_adjacent(
    int from_x,
    int from_y,
    int to_x,
    int to_y
) const {

    int dx = abs(from_x - to_x);
    int dy = abs(from_y - to_y);

    // Only horizontal or vertical movement.
    return (dx + dy == 1);
}

bool FourByFourBoard::update_board(
    const bgf::Move<char>& move
) {

    if (!move.has_origin())
        return false;

    auto origin = move.get_origin();

    int from_x = origin->x;
    int from_y = origin->y;

    int to_x = move.get_x();
    int to_y = move.get_y();

    char symbol = move.get_symbol();

    if (!in_bounds(from_x, from_y) ||
        !in_bounds(to_x, to_y)) {
        return false;
    }

    if (board[from_x][from_y] != symbol)
        return false;

    if (board[to_x][to_y] != ' ')
        return false;

    if (!is_adjacent(
        from_x, from_y, to_x, to_y
    )) {
        return false;
    }

    board[from_x][from_y] = ' ';
    board[to_x][to_y] = symbol;

    return true;
}

bool FourByFourBoard::has_three_in_a_row(
    char symbol
) const {

    const int dx[4] = {0, 1, 1, 1};
    const int dy[4] = {1, 0, 1, -1};

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            for (int d = 0; d < 4; d++) {

                bool found = true;

                for (int k = 0; k < 3; k++) {

                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (!in_bounds(x, y) ||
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

bool FourByFourBoard::is_win(
    const bgf::Player<char>& player
) const {

    return has_three_in_a_row(
        player.get_symbol()
    );
}

bool FourByFourBoard::is_draw(
    const bgf::Player<char>& player
) const {

    return get_valid_moves(
        player.get_symbol()
    ).empty();
}

vector<bgf::Move<char>>
FourByFourBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    const int dx[4] = {0, 0, 1, -1};
    const int dy[4] = {1, -1, 0, 0};

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (board[i][j] != symbol)
                continue;

            for (int d = 0; d < 4; d++) {

                int new_x = i + dx[d];
                int new_y = j + dy[d];

                if (in_bounds(new_x, new_y) &&
                    board[new_x][new_y] == ' ') {

                    moves.emplace_back(
                        new_x,
                        new_y,
                        symbol,
                        bgf::CellPos{i, j}
                    );
                }
            }
        }
    }

    return moves;
}

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(4) {
}

optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int from_x, from_y;
    int to_x, to_y;

    cout << player.get_name()
         << " (" << player.get_symbol() << ")\n";

    cout << "Enter token starting row and column: ";

    if (!(cin >> from_x >> from_y))
        return nullopt;

    cout << "Enter destination row and column: ";

    if (!(cin >> to_x >> to_y))
        return nullopt;

    return bgf::Move<char>(
        to_x,
        to_y,
        player.get_symbol(),
        bgf::CellPos{from_x, from_y}
    );
}
