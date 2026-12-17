
#include "SUS.h"

#include <cctype>
#include <iostream>
#include <limits>
#include <stdexcept>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK),
      owners(3, std::vector<char>(3, BLANK)),
      move_order(3, std::vector<int>(3, -1)) {
}


// Place S or U on an empty cell.
bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    char letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(move.get_symbol()))
    );

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != BLANK)
        return false;

    if (letter != 'S' && letter != 'U')
        return false;

    if (n_moves >= 9)
        return false;

    board[row][col] = letter;

    // The letter also identifies the player:
    // Player 1 uses S, Player 2 uses U.
    owners[row][col] = letter;

    move_order[row][col] = n_moves;

    n_moves++;

    return true;
}


// Undo the most recent move.
bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != move.get_symbol())
        return false;

    if (move_order[row][col] != n_moves - 1)
        return false;

    board[row][col] = BLANK;
    owners[row][col] = BLANK;
    move_order[row][col] = -1;

    n_moves--;

    return true;
}


// Count SUS sequences and award each sequence
// to the player who placed its final letter.
std::array<int, 2> SUSBoard::calculate_scores() const {
    std::array<int, 2> scores = {0, 0};

    const int lines[8][3][2] = {
        // Rows
        {{0,0}, {0,1}, {0,2}},
        {{1,0}, {1,1}, {1,2}},
        {{2,0}, {2,1}, {2,2}},

        // Columns
        {{0,0}, {1,0}, {2,0}},
        {{0,1}, {1,1}, {2,1}},
        {{0,2}, {1,2}, {2,2}},

        // Diagonals
        {{0,0}, {1,1}, {2,2}},
        {{0,2}, {1,1}, {2,0}}
    };

    for (const auto& line : lines) {
        int r1 = line[0][0];
        int c1 = line[0][1];

        int r2 = line[1][0];
        int c2 = line[1][1];

        int r3 = line[2][0];
        int c3 = line[2][1];

        if (board[r1][c1] == 'S' &&
            board[r2][c2] == 'U' &&
            board[r3][c3] == 'S') {

            // Find the last move in this sequence.
            int latest_row = r1;
            int latest_col = c1;

            if (move_order[r2][c2] >
                move_order[latest_row][latest_col]) {
                latest_row = r2;
                latest_col = c2;
            }

            if (move_order[r3][c3] >
                move_order[latest_row][latest_col]) {
                latest_row = r3;
                latest_col = c3;
            }

            char scorer = owners[latest_row][latest_col];

            if (scorer == 'S')
                scores[0]++;
            else if (scorer == 'U')
                scores[1]++;
        }
    }

    return scores;
}


// Get the score of a player.
int SUSBoard::get_score(char player_symbol) const {
    auto scores = calculate_scores();

    if (player_symbol == 'S')
        return scores[0];

    if (player_symbol == 'U')
        return scores[1];

    return 0;
}


// Check if the board is full and the player has the higher score.
bool SUSBoard::is_win(
    const bgf::Player<char>& player) const {

    if (n_moves != 9)
        return false;

    auto scores = calculate_scores();

    char symbol = player.get_symbol();

    if (symbol == 'S')
        return scores[0] > scores[1];

    if (symbol == 'U')
        return scores[1] > scores[0];

    return false;
}


// Draw if the board is full and scores are equal.
bool SUSBoard::is_draw(
    const bgf::Player<char>& /*player*/) const {

    if (n_moves != 9)
        return false;

    auto scores = calculate_scores();

    return scores[0] == scores[1];
}


// Create a copy of the board.
std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}


// Return all empty cells.
std::vector<bgf::Move<char>>
SUSBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    if (symbol != 'S' && symbol != 'U')
        return moves;

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {

            if (board[row][col] == BLANK) {
                moves.emplace_back(row, col, symbol);
            }
        }
    }

    return moves;
}


// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


// Create two human players.
std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {

    std::string name1 = prompt_player_name("Player 1");
    std::string name2 = prompt_player_name("Player 2");

    return {
        std::make_shared<bgf::Player<char>>(
            name1, 'S', bgf::PlayerType::HUMAN
        ),

        std::make_shared<bgf::Player<char>>(
            name2, 'U', bgf::PlayerType::HUMAN
        )
    };
}


// Ask the active player for a cell.
std::optional<bgf::Move<char>>
SUSConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int row, col;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << ")";

    std::cout << "\nEnter row and column (0-2): ";

    while (!(std::cin >> row >> col) ||
           row < 0 || row > 2 ||
           col < 0 || col > 2) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );

        std::cout << "Invalid position. Enter row and column (0-2): ";
    }

    return bgf::Move<char>(
        row,
        col,
        player.get_symbol()
    );
}
