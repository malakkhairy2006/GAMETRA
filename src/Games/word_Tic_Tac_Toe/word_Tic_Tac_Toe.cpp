#include "Word_Tic_Tac_Toe.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

// ==================== WordBoard ====================

WordBoard::WordBoard(const std::string& dictionary_path)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dictionary_path);
}

void WordBoard::load_dictionary(const std::string& dictionary_path) {
    std::ifstream file(dictionary_path);

    // Also support common working directories when launching from a build folder.
    if (!file) {
        const std::vector<std::string> fallback_paths = {
            "../dic.txt",
            "../../dic.txt",
            "../../../dic.txt",
            "../data/dic.txt",
            "../../data/dic.txt"
        };

        for (const std::string& path : fallback_paths) {
            file.clear();
            file.open(path);
            if (file) {
                break;
            }
        }
    }

    if (!file) {
        throw std::runtime_error(
            "Cannot open dic.txt. Put dic.txt in the project root "
            "or pass its correct path to WordBoard."
        );
    }

    std::string word;
    while (file >> word) {
        std::transform(word.begin(), word.end(), word.begin(),
            [](unsigned char ch) {
                return static_cast<char>(std::toupper(ch));
            });

        if (word.size() == 3 &&
            std::all_of(word.begin(), word.end(),
                [](unsigned char ch) { return std::isalpha(ch) != 0; })) {
            dictionary.insert(word);
        }
    }
}

bool WordBoard::is_dictionary_loaded() const {
    return !dictionary.empty();
}

std::size_t WordBoard::dictionary_size() const {
    return dictionary.size();
}

std::string WordBoard::get_line_word(
    int row, int col, int dr, int dc) const {

    std::string word;
    word.reserve(3);

    for (int i = 0; i < 3; ++i) {
        int r = row + i * dr;
        int c = col + i * dc;

        if (!in_bounds(r, c)) {
            return "";
        }

        char letter = board[r][c];

        if (letter == BLANK) {
            return "";
        }

        word += letter;
    }

    return word;
}

bool WordBoard::contains_valid_word() const {
    // Each direction is checked once, starting from its first cell.
    const int directions[8][4] = {
        // Horizontal rows
        {0, 0, 0, 1},
        {1, 0, 0, 1},
        {2, 0, 0, 1},

        // Vertical columns
        {0, 0, 1, 0},
        {0, 1, 1, 0},
        {0, 2, 1, 0},

        // Diagonals
        {0, 0, 1, 1},
        {0, 2, 1, -1}
    };

    for (const auto& direction : directions) {
        std::string word = get_line_word(
            direction[0], direction[1],
            direction[2], direction[3]
        );

        if (!word.empty() && dictionary.find(word) != dictionary.end()) {
            return true;
        }
    }

    return false;
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    unsigned char raw_letter =
        static_cast<unsigned char>(move.get_symbol());
    char letter = static_cast<char>(std::toupper(raw_letter));

    if (!in_bounds(row, col)) {
        return false;
    }

    // A cell can be filled only once; letters from both players
    // can be combined to form a word.
    if (board[row][col] != BLANK) {
        return false;
    }

    if (!std::isalpha(static_cast<unsigned char>(letter))) {
        return false;
    }

    board[row][col] = letter;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int row = move.get_x();
    int col = move.get_y();

    if (!in_bounds(row, col) || board[row][col] == BLANK) {
        return false;
    }

    board[row][col] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& /*player*/) const {
    return contains_valid_word();
}

bool WordBoard::is_draw(const bgf::Player<char>& /*player*/) const {
    return n_moves == 9 && !contains_valid_word();
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>>
WordBoard::get_valid_moves(char letter) const {
    std::vector<bgf::Move<char>> moves;

    if (!std::isalpha(static_cast<unsigned char>(letter))) {
        return moves;
    }

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < columns; ++col) {
            if (board[row][col] == BLANK) {
                moves.emplace_back(row, col, letter);
            }
        }
    }

    return moves;
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
WordConsoleUI::setup_players() {
    std::string first_name = prompt_player_name("Player 1");
    std::string second_name = prompt_player_name("Player 2");

    // X and O identify the players only. The actual board cells contain
    // the letters entered by the players on each turn.
    return {
        std::make_shared<bgf::Player<char>>(
            first_name, 'X', bgf::PlayerType::HUMAN),
        std::make_shared<bgf::Player<char>>(
            second_name, 'O', bgf::PlayerType::HUMAN)
    };
}

std::optional<bgf::Move<char>>
WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row = -1;
    int col = -1;
    char letter = '\0';

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol() << ")"
              << ", enter row, column, and a letter (0-2 A-Z): ";

    while (!(std::cin >> row >> col >> letter) ||
           row < 0 || row > 2 ||
           col < 0 || col > 2 ||
           !std::isalpha(static_cast<unsigned char>(letter))) {

        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Enter row and column from 0 to 2 "
                     "and one letter A-Z: ";
    }

    letter = static_cast<char>(
        std::toupper(static_cast<unsigned char>(letter)));

    return bgf::Move<char>(row, col, letter);
}
