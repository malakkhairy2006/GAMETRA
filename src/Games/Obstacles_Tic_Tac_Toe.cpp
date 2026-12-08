
#include "Obstacles_Tic_Tac_Toe.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>

using namespace std;

// 1. Obstacles_Board Class
//**************************************

Obstacles_Board::Obstacles_Board()
    : bgf::Board<char>(SIZE, SIZE, BLANK),
      rng(random_device{}())
{
}

// add obstacles on random empty cells
void Obstacles_Board::add_obstacles(int count)
{
    vector<pair<int, int>> emptyCells;

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            if (board[row][col] == BLANK)
                emptyCells.emplace_back(row, col);
        }
    }

    shuffle(emptyCells.begin(), emptyCells.end(), rng);

    // if there are fewer empty cells than count we just fill what is left
    int toAdd = min(count, static_cast<int>(emptyCells.size()));

    for (int i = 0; i < toAdd; i++)
        board[emptyCells[i].first][emptyCells[i].second] = OBSTACLE;
}

// check if there is any empty cell left
bool Obstacles_Board::has_empty_cell() const
{
    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            if (board[row][col] == BLANK)
                return true;
        }
    }

    return false;
}

// check if a symbol has 4 in a row
bool Obstacles_Board::has_won(char symbol) const
{
    // right, down, diagonal down-right, diagonal down-left
    const int directions[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int row = 0; row < SIZE; row++)
    {
        for (int col = 0; col < SIZE; col++)
        {
            for (const auto& dir : directions)
            {
                int count = 0;

                // walk 4 cells in this direction
                while (count < WIN_LENGTH)
                {
                    int r = row + dir[0] * count;
                    int c = col + dir[1] * count;

                    if (!in_bounds(r, c) || board[r][c] != symbol)
                        break;

                    count++;
                }

                if (count == WIN_LENGTH)
                    return true;
            }
        }
    }

    return false;
}

// update
bool Obstacles_Board::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    // blocks both occupied cells and obstacles
    if (board[row][col] != BLANK)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    n_moves++;

    // after each round (Player 1 then Player 2) add 2 obstacles, unless the game is already won
    if (n_moves % 2 == 0 && !has_won(symbol))
        add_obstacles(OBSTACLES_PER_ROUND);

    return true;
}

// check which player won
bool Obstacles_Board::is_win(const bgf::Player<char>& player) const
{
    return has_won(player.get_symbol());
}

//check التعادل
bool Obstacles_Board::is_draw(const bgf::Player<char>& player) const
{
    return !has_empty_cell() && !is_win(player);
}

vector<bgf::Move<char>> Obstacles_Board::get_valid_moves(char symbol) const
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
unique_ptr<bgf::Board<char>> Obstacles_Board::clone() const
{
    return make_unique<Obstacles_Board>(*this);
}

// 2. Obstacles_UI Class
//***********************************

Obstacles_UI::Obstacles_UI()
    : bgf::ConsoleUI<char>(3)
{
}

shared_ptr<bgf::Player<char>> Obstacles_UI::create_player(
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
        class ObstaclesAI : public bgf::Player<char>
        {
        public:
            ObstaclesAI(const string& name, char symbol)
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

        return make_shared<ObstaclesAI>(name, symbol);
    }

    return make_shared<bgf::Player<char>>(
        name,
        symbol,
        bgf::PlayerType::HUMAN
    );
}

array<shared_ptr<bgf::Player<char>>, 2> Obstacles_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    cout << "\nObstacles Tic-Tac-Toe: make 4 in a row. "
         << "Every round 2 obstacles (#) appear on the board.\n\n";

    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    players[0] = create_player(name1, 'X', type1);
    players[1] = create_player(name2, 'O', type2);

    return players;
}

optional<bgf::Move<char>> Obstacles_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int row, col;

    const bgf::Board<char>* board = player.get_board_ptr();

    if (!board)
        return nullopt;

    while (true)
    {
        cout << "\n" << player.get_name() << "'s turn (" << player.get_symbol() << ").\n";

        cout << "Enter row and column (0-" << Obstacles_Board::SIZE - 1 << "): ";

        if (!(cin >> row >> col))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter two numbers.\n";
            continue;
        }

        if (!board->in_bounds(row, col))
        {
            cout << "Invalid position. Choose a row and column from 0 to "
                 << Obstacles_Board::SIZE - 1 << ".\n";
            continue;
        }

        if (board->get_cell(row, col) == Obstacles_Board::OBSTACLE)
        {
            cout << "This cell is an obstacle. Choose another cell.\n";
            continue;
        }

        if (board->get_cell(row, col) != Obstacles_Board::BLANK)
        {
            cout << "This cell is already occupied. Choose another cell.\n";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}
