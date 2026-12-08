
#include "Numerical_tic_tac_toe.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>

using namespace std;

// 1. Numerical_Board Class
//**************************************

Numerical_Board::Numerical_Board()
    : bgf::Board<int>(3, 3, 0)
{
}

// check if num used before or not
bool Numerical_Board::isNumberUsed(int num) const
{
    return find(usedNumbers.begin(), usedNumbers.end(), num) != usedNumbers.end();
}

// update
bool Numerical_Board::update_board(const bgf::Move<int>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != 0)
        return false;

    if (num < 1 || num > 9)
        return false;

    if (isNumberUsed(num))
        return false;

    board[row][col] = num;
    usedNumbers.push_back(num);
    n_moves++;

    return true;
}

// check which player won
bool Numerical_Board::is_win(const bgf::Player<int>& player) const
{
    // Check rows
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] != 0 &&
            board[i][1] != 0 &&
            board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15)
        {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] != 0 &&
            board[1][j] != 0 &&
            board[2][j] != 0 &&
            board[0][j] + board[1][j] + board[2][j] == 15)
        {
            return true;
        }
    }

    // Check main diagonal
    if (board[0][0] != 0 &&
        board[1][1] != 0 &&
        board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15)
    {
        return true;
    }

    // Check secondary diagonal
    if (board[0][2] != 0 &&
        board[1][1] != 0 &&
        board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15)
    {
        return true;
    }

    return false;
}

//check التعادل
bool Numerical_Board::is_draw(const bgf::Player<int>& player) const
{
    return n_moves == 9 && !is_win(player);
}

vector<bgf::Move<int>> Numerical_Board::get_valid_moves(int symbol) const
{
    vector<bgf::Move<int>> validMoves;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] != 0)
                continue;

            for (int num = 1; num <= 9; num++)
            {
                if (isNumberUsed(num))
                    continue;

                // Player 1 uses odd numbers, Player 2 uses even numbers.
                if (symbol == 1 && num % 2 == 1)
                    validMoves.emplace_back(row, col, num);

                else if (symbol == 2 && num % 2 == 0)
                    validMoves.emplace_back(row, col, num);
            }
        }
    }

    return validMoves;
}

// copy of the board (used by Smart AI)
unique_ptr<bgf::Board<int>> Numerical_Board::clone() const
{
    return make_unique<Numerical_Board>(*this);
}

// 2. Numerical_UI Class
//***********************************

Numerical_UI::Numerical_UI()
    : bgf::ConsoleUI<int>(3),
      odd_nums{1, 3, 5, 7, 9},
      even_nums{2, 4, 6, 8}
{
}

// available options
void Numerical_UI::display_available_nums(const bgf::Player<int>& player) const
{
    cout << "\nAvailable numbers: ";

    const auto& numbers = (player.get_symbol() == 1) ? odd_nums : even_nums;

    auto board = dynamic_cast<const Numerical_Board*>(player.get_board_ptr());

    if (!board)
        return;

    bool found = false;

    auto validMoves = board->get_valid_moves(player.get_symbol());

    for (int num : numbers)
    {
        for (const auto& move : validMoves)
        {
            if (move.get_symbol() == num)
            {
                cout << num << " ";
                found = true;
                break;
            }
        }
    }

    if (!found)
        cout << "None";

    cout << '\n';
}

// make user choose then check if correct
int Numerical_UI::get_valid_num(const bgf::Player<int>& player)
{
    int num;

    while (true)
    {
        display_available_nums(player);

        cout << "Choose a number: ";

        if (!(cin >> num))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (num < 1 || num > 9)
        {
            cout << "Please choose a number between 1 and 9.\n";
            continue;
        }

        if (player.get_symbol() == 1 && num % 2 == 0)
        {
            cout << "Player 1 must choose an odd number.\n";
            continue;
        }

        if (player.get_symbol() == 2 && num % 2 != 0)
        {
            cout << "Player 2 must choose an even number.\n";
            continue;
        }

        auto board = dynamic_cast<const Numerical_Board*>(player.get_board_ptr());

        if (!board)
            return -1;

        bool available = false;

        for (const auto& move : board->get_valid_moves(player.get_symbol()))
        {
            if (move.get_symbol() == num)
            {
                available = true;
                break;
            }
        }

        if (!available)
        {
            cout << "This number has already been used. Choose another number.\n";
            continue;
        }

        return num;
    }
}

shared_ptr<bgf::Player<int>> Numerical_UI::create_player(
    const string& name,
    int symbol,
    bgf::PlayerType type
)
{
    if (type == bgf::PlayerType::RANDOM)
    {
        return make_shared<bgf::RandomPlayer<int>>(name, symbol);
    }

    if (type == bgf::PlayerType::AI)
    {
        class NumericalAI : public bgf::Player<int>
        {
        public:
            NumericalAI(const string& name, int symbol)
                : bgf::Player<int>(name, symbol, bgf::PlayerType::AI)
            {
            }

            optional<bgf::Move<int>> choose_move() override
            {
                auto currentBoard = dynamic_cast<const Numerical_Board*>(
                    this->get_board_ptr()
                );

                if (!currentBoard)
                    return nullopt;

                auto moves = currentBoard->get_valid_moves(this->symbol);

                if (moves.empty())
                    return nullopt;

                int opponentSymbol = (this->symbol == 1) ? 2 : 1;
                bgf::Player<int> opponent("Opponent", opponentSymbol, bgf::PlayerType::HUMAN);

                // 1. take a winning move if there is one
                // 2. otherwise avoid moves that let the opponent win next turn
                vector<bgf::Move<int>> safeMoves;

                for (const auto& move : moves)
                {
                    auto sim = currentBoard->clone();
                    sim->update_board(move);

                    if (sim->is_win(*this))
                        return move;

                    bool opponentCanWin = false;

                    for (const auto& reply : sim->get_valid_moves(opponentSymbol))
                    {
                        auto sim2 = sim->clone();
                        sim2->update_board(reply);

                        if (sim2->is_win(opponent))
                        {
                            opponentCanWin = true;
                            break;
                        }
                    }

                    if (!opponentCanWin)
                        safeMoves.push_back(move);
                }

                // 3. pick randomly from the safe moves (or from all moves if none is safe)
                const auto& pool = safeMoves.empty() ? moves : safeMoves;

                static random_device rd;
                static mt19937 gen(rd());

                uniform_int_distribution<int> dist(
                    0,
                    static_cast<int>(pool.size()) - 1
                );

                return pool[dist(gen)];
            }
        };

        return make_shared<NumericalAI>(name, symbol);
    }

    return make_shared<bgf::Player<int>>(
        name,
        symbol,
        bgf::PlayerType::HUMAN
    );
}

array<shared_ptr<bgf::Player<int>>, 2> Numerical_UI::setup_players()
{
    array<shared_ptr<bgf::Player<int>>, 2> players;

    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    players[0] = create_player(name1, 1, type1);
    players[1] = create_player(name2, 2, type2);

    return players;
}

optional<bgf::Move<int>> Numerical_UI::get_human_move(
    const bgf::Player<int>& player
)
{
    int row, col;

    auto board = dynamic_cast<const Numerical_Board*>(
        player.get_board_ptr()
    );

    if (!board)
        return nullopt;

    while (true)
    {
        cout << "\n" << player.get_name() << "'s turn.\n";

        display_available_nums(player);

        cout << "Enter row and column (0-2): ";

        if (!(cin >> row >> col))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter two numbers.\n";
            continue;
        }

        if (!board->in_bounds(row, col))
        {
            cout << "Invalid position. Choose a row and column from 0 to 2.\n";
            continue;
        }

        if (board->get_cell(row, col) != 0)
        {
            cout << "This cell is already occupied. Choose another cell.\n";
            continue;
        }

        int num = get_valid_num(player);

        if (num == -1)
            return nullopt;

        return bgf::Move<int>(row, col, num);
    }
}
