
#include "Infinity_Tic_Tac_Toe.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>

using namespace std;

// 1. Infinity_Board Class
//**************************************

Infinity_Board::Infinity_Board()
    : bgf::Board<char>(SIZE, SIZE, BLANK)
{
}

// check if a symbol has 3 in a row
bool Infinity_Board::has_won(char symbol) const
{
    // Check rows and columns
    for (int i = 0; i < SIZE; i++)
    {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
            return true;

        if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol)
            return true;
    }

    // Check main diagonal
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
        return true;

    // Check secondary diagonal
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
        return true;

    return false;
}

// update
bool Infinity_Board::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    history.emplace_back(row, col);
    n_moves++;

    // the win is checked before any mark vanishes, so a winning move ends the game directly
    if (has_won(symbol))
        return true;

    // after 6 total moves the oldest mark on the board disappears after each turn
    if (static_cast<int>(history.size()) > MAX_MARKS)
    {
        pair<int, int> oldest = history.front();
        history.pop_front();

        board[oldest.first][oldest.second] = BLANK;
    }

    return true;
}

// check which player won
bool Infinity_Board::is_win(const bgf::Player<char>& player) const
{
    return has_won(player.get_symbol());
}

//check التعادل
bool Infinity_Board::is_draw(const bgf::Player<char>& player) const
{
    // each player keeps at most 3 marks (6 of 9 cells) so the game never ends in a draw
    return false;
}

vector<bgf::Move<char>> Infinity_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> validMoves;

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            if (board[row][col] == BLANK)
                validMoves.emplace_back(row, col, symbol);
        }
    }

    return validMoves;
}

// copy of the board (used by Smart AI)
unique_ptr<bgf::Board<char>> Infinity_Board::clone() const
{
    return make_unique<Infinity_Board>(*this);
}

// the mark that will disappear after the next move (if the board already has 6 marks)
optional<pair<int, int>> Infinity_Board::get_next_to_disappear() const
{
    if (static_cast<int>(history.size()) < MAX_MARKS)
        return nullopt;

    return history.front();
}

// 2. Infinity_UI Class
//***********************************

Infinity_UI::Infinity_UI()
    : bgf::ConsoleUI<char>(3)
{
}

shared_ptr<bgf::Player<char>> Infinity_UI::create_player(
    const string& name,
    char symbol,
    bgf::PlayerType type
)
{
    if (type == bgf::PlayerType::RANDOM)
    {
        return make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }

    if (type == bgf::PlayerType::AI)
    {
        class InfinityAI : public bgf::Player<char>
        {
        public:
            InfinityAI(const string& name, char symbol)
                : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
            {
            }

            optional<bgf::Move<char>> choose_move() override
            {
                const bgf::Board<char>* currentBoard = this->get_board_ptr();

                if (!currentBoard)
                    return nullopt;

                auto moves = currentBoard->get_valid_moves(this->symbol);

                if (moves.empty())
                    return nullopt;

                char opponentSymbol = (this->symbol == 'X') ? 'O' : 'X';
                bgf::Player<char> opponent("Opponent", opponentSymbol, bgf::PlayerType::HUMAN);

                // 1. take a winning move if there is one
                for (const auto& move : moves)
                {
                    auto sim = currentBoard->clone();
                    sim->update_board(move);

                    if (sim->is_win(*this))
                        return move;
                }

                // 2. block the opponent if he can win in the next move
                for (const auto& move : moves)
                {
                    auto sim = currentBoard->clone();
                    sim->update_board(
                        bgf::Move<char>(move.get_x(), move.get_y(), opponentSymbol)
                    );

                    if (sim->is_win(opponent))
                        return move;
                }

                // 3. otherwise choose randomly
                static random_device rd;
                static mt19937 gen(rd());

                uniform_int_distribution<int> dist(
                    0,
                    static_cast<int>(moves.size()) - 1
                );

                return moves[dist(gen)];
            }
        };

        return make_shared<InfinityAI>(name, symbol);
    }

    return make_shared<bgf::Player<char>>(
        name,
        symbol,
        bgf::PlayerType::HUMAN
    );
}

array<shared_ptr<bgf::Player<char>>, 2> Infinity_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    cout << "\nInfinity Tic-Tac-Toe: make 3 in a row. "
         << "Only the last 6 marks stay on the board (3 for each player).\n\n";

    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    players[0] = create_player(name1, 'X', type1);
    players[1] = create_player(name2, 'O', type2);

    return players;
}

optional<bgf::Move<char>> Infinity_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int row, col;

    auto board = dynamic_cast<const Infinity_Board*>(
        player.get_board_ptr()
    );

    if (!board)
        return nullopt;

    while (true)
    {
        cout << "\n" << player.get_name() << "'s turn (" << player.get_symbol() << ").\n";

        // warn the player about the mark that will disappear
        auto oldest = board->get_next_to_disappear();

        if (oldest)
        {
            cout << "The oldest mark at (" << oldest->first << ", "
                 << oldest->second << ") will disappear after this move.\n";
        }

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

        if (board->get_cell(row, col) != Infinity_Board::BLANK)
        {
            cout << "This cell is already occupied. Choose another cell.\n";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}
