
#include "Four_in_a_row.h"

#include <iostream>
#include <limits>

// ==================== FourInARowBoard ====================

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}


// Find the lowest empty position in the selected column.
int FourInARowBoard::find_available_row(int col) const {

    if (col < 0 || col >= columns)
        return -1;

    for (int row = rows - 1; row >= 0; row--) {

        if (board[row][col] == BLANK)
            return row;
    }

    return -1;
}


// Place the player's disc in the selected column.
bool FourInARowBoard::update_board(
    const bgf::Move<char>& move) {

    int col = move.get_y();
    char symbol = move.get_symbol();

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (n_moves >= rows * columns)
        return false;

    int row = find_available_row(col);

    if (row == -1)
        return false;

    board[row][col] = symbol;

    n_moves++;

    return true;
}


// Undo the highest placed disc in the selected column.
// This is intended for undoing the latest move.
bool FourInARowBoard::undo_move(
    const bgf::Move<char>& move) {

    int col = move.get_y();

    if (col < 0 || col >= columns)
        return false;

    for (int row = 0; row < rows; row++) {

        if (board[row][col] != BLANK) {

            if (board[row][col] != move.get_symbol())
                return false;

            board[row][col] = BLANK;

            n_moves--;

            return true;
        }
    }

    return false;
}


// Check four connected cells in a specific direction.
bool FourInARowBoard::check_direction(
    int row,
    int col,
    int dr,
    int dc,
    char symbol) const {

    for (int i = 0; i < 4; i++) {

        int r = row + i * dr;
        int c = col + i * dc;

        if (!in_bounds(r, c))
            return false;

        if (board[r][c] != symbol)
            return false;
    }

    return true;
}


// Check horizontal, vertical and diagonal directions.
bool FourInARowBoard::is_win(
    const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();

    const int directions[4][2] = {
        {0, 1},   // Horizontal
        {1, 0},   // Vertical
        {1, 1},   // Main diagonal
        {1, -1}   // Anti-diagonal
    };

    for (int row = 0; row < rows; row++) {

        for (int col = 0; col < columns; col++) {

            if (board[row][col] != symbol)
                continue;

            for (const auto& direction : directions) {

                if (check_direction(
                    row,
                    col,
                    direction[0],
                    direction[1],
                    symbol
                )) {
                    return true;
                }
            }
        }
    }

    return false;
}


// The board is full when all 42 cells are occupied.
bool FourInARowBoard::is_draw(
    const bgf::Player<char>& /*player*/) const {

    return n_moves == rows * columns;
}


// Create a copy of the board.
std::unique_ptr<bgf::Board<char>>
FourInARowBoard::clone() const {

    return std::make_unique<FourInARowBoard>(*this);
}


// Return one valid move for every non-full column.
// The row is not important because update_board
// calculates the lowest available row.
std::vector<bgf::Move<char>>
FourInARowBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    if (symbol != 'X' && symbol != 'O')
        return moves;

    for (int col = 0; col < columns; col++) {

        if (find_available_row(col) != -1) {

            moves.emplace_back(0, col, symbol);
        }
    }

    return moves;
}


// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(6) {
}


// Set up two human players.
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players() {

    std::string name1 = prompt_player_name("Player 1");
    std::string name2 = prompt_player_name("Player 2");

    return {
        std::make_shared<bgf::Player<char>>(
            name1,
            'X',
            bgf::PlayerType::HUMAN
        ),

        std::make_shared<bgf::Player<char>>(
            name2,
            'O',
            bgf::PlayerType::HUMAN
        )
    };
}


// Ask the player to select a column.
std::optional<bgf::Move<char>>
FourInARowConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int col;

    std::cout << "\n"
              << player.get_name()
              << " (" << player.get_symbol() << ")";

    std::cout << "\nChoose a column (0-6): ";

    while (!(std::cin >> col) ||
           col < 0 || col > 6) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid column. Choose from 0 to 6: ";
    }

    return bgf::Move<char>(
        0,
        col,
        player.get_symbol()
    );
}
