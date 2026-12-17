#pragma once

#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <string>
#include <unordered_set>
#include <vector>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;

    void load_dictionary(const std::string& dictionary_path);
    bool contains_valid_word() const;
    std::string get_line_word(int row, int col, int dr, int dc) const;

public:
    explicit WordBoard(const std::string& dictionary_path = "dic.txt");

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char letter) const override;

    bool is_dictionary_loaded() const;
    std::size_t dictionary_size() const;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
