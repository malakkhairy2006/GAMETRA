
#pragma once

#include "BoardGame_Framework.h"
#include <vector>
#include <memory>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    // Get the opponent's symbol
    char get_opponent_symbol(char symbol) const {
        return (symbol == 'X') ? 'O' : 'X';
    }

    // Count all possible 3-in-a-row sequences for a symbol
    int count_sequences(char symbol) const {
        int count = 0;

        // Four directions:
        // Horizontal, Vertical, Main diagonal, Anti-diagonal
        const int directions[4][2] = {
            {0, 1},
            {1, 0},
            {1, 1},
            {1, -1}
        };

        for (int row = 0; row < 5; row++) {
            for (int col = 0; col < 5; col++) {

                if (board[row][col] != symbol)
                    continue;

                for (const auto& direction : directions) {
                    int dr = direction[0];
                    int dc = direction[1];

                    int r2 = row + dr;
                    int c2 = col + dc;

                    int r3 = row + 2 * dr;
                    int c3 = col + 2 * dc;

                    if (in_bounds(r2, c2) && in_bounds(r3, c3)) {
                        if (board[r2][c2] == symbol &&
                            board[r3][c3] == symbol) {
                            count++;
                        }
                    }
                }
            }
        }

        return count;
    }

public:
    FiveByFiveBoard()
        : bgf::Board<char>(5, 5, BLANK) {
    }

    bool update_board(const bgf::Move<char>& move) override {
        int row = move.get_x();
        int col = move.get_y();
        char symbol = move.get_symbol();

        if (!in_bounds(row, col))
            return false;

        if (board[row][col] != BLANK)
            return false;

        if (symbol != 'X' && symbol != 'O')
            return false;

        // The game stops after 24 moves
        if (n_moves >= 24)
            return false;

        board[row][col] = symbol;
        n_moves++;

        return true;
    }

    bool undo_move(const bgf::Move<char>& move) override {
        int row = move.get_x();
        int col = move.get_y();

        if (!in_bounds(row, col))
            return false;

        if (board[row][col] != move.get_symbol())
            return false;

        board[row][col] = BLANK;
        n_moves--;

        return true;
    }

    bool is_win(const bgf::Player<char>& player) const override {
        if (n_moves < 24)
            return false;

        char symbol = player.get_symbol();
        char opponent = get_opponent_symbol(symbol);

        return count_sequences(symbol) >
               count_sequences(opponent);
    }

    bool is_draw(const bgf::Player<char>& player) const override {
        if (n_moves < 24)
            return false;

        char symbol = player.get_symbol();
        char opponent = get_opponent_symbol(symbol);

        return count_sequences(symbol) ==
               count_sequences(opponent);
    }

    std::unique_ptr<bgf::Board<char>> clone() const override {
        auto copied_board = std::make_unique<FiveByFiveBoard>();

        copied_board->board = board;
        copied_board->n_moves = n_moves;

        return copied_board;
    }

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override {
        std::vector<bgf::Move<char>> moves;

        if (n_moves >= 24)
            return moves;

        for (int row = 0; row < 5; row++) {
            for (int col = 0; col < 5; col++) {
                if (board[row][col] == BLANK) {
                    moves.emplace_back(row, col, symbol);
                }
            }
        }

        return moves;
    }
};
