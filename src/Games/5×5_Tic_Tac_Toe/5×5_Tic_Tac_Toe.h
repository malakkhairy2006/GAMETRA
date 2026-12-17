#include "5x5_Tic_Tac_Toe.h"

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}

char FiveByFiveBoard::get_opponent_symbol(char symbol) const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveBoard::count_sequences(char symbol) const {
    int count = 0;
    const int directions[4][2] = {
        {0, 1},   // horizontal
        {1, 0},   // vertical
        {1, 1},   // diagonal down-right
        {1, -1}   // diagonal down-left
    };

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (board[row][col] != symbol)
                continue;

            for (const auto& direction : directions) {
                const int dr = direction[0];
                const int dc = direction[1];
                const int r2 = row + dr;
                const int c2 = col + dc;
                const int r3 = row + 2 * dr;
                const int c3 = col + 2 * dc;

                if (in_bounds(r2, c2) && in_bounds(r3, c3) &&
                    board[r2][c2] == symbol && board[r3][c3] == symbol) {
                    ++count;
                }
            }
        }
    }

    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();
    const char symbol = move.get_symbol();

    if (n_moves >= 24 || !in_bounds(row, col))
        return false;
    if (board[row][col] != BLANK)
        return false;
    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves != 24)
        return false;

    const char symbol = player.get_symbol();
    const char opponent = get_opponent_symbol(symbol);
    return count_sequences(symbol) > count_sequences(opponent);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != 24)
        return false;

    const char symbol = player.get_symbol();
    const char opponent = get_opponent_symbol(symbol);
    return count_sequences(symbol) < count_sequences(opponent);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves != 24)
        return false;

    const char symbol = player.get_symbol();
    const char opponent = get_opponent_symbol(symbol);
    return count_sequences(symbol) == count_sequences(opponent);
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    const int row = move.get_x();
    const int col = move.get_y();

    if (!in_bounds(row, col) || board[row][col] != move.get_symbol())
        return false;

    board[row][col] = BLANK;
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    auto copy = std::make_unique<FiveByFiveBoard>();
    copy->board = board;
    copy->n_moves = n_moves;
    return copy;
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24)
        return moves;

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            if (board[row][col] == BLANK)
                moves.emplace_back(row, col, symbol);
        }
    }
    return moves;
}
