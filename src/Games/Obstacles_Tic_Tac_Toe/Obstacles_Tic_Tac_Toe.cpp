
#include "Obstacles_Tic_Tac_Toe.h"

#include <algorithm>
#include <iostream>
#include <limits>
#include <random>

using namespace std;

// 1. Obstacles_Board Class
//**************************************

Obstacles_Board::Obstacles_Board()
    : bgf::Board<char>(6, 6, ' ')
{
}

// add two random obstacles after each round
void Obstacles_Board::add_obstacles()
{
    vector<pair<int, int>> emptyCells;

    // get all empty cells
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (board[i][j] == ' ')
                emptyCells.push_back({ i, j });
        }
    }

    // shuffle empty cells
    random_device rd;
    mt19937 gen(rd());
    shuffle(emptyCells.begin(), emptyCells.end(), gen);

    // add two obstacles
    int obstaclesCount = min(2, (int)emptyCells.size());

    for (int i = 0; i < obstaclesCount; i++)
    {
        int x = emptyCells[i].first;
        int y = emptyCells[i].second;

        board[x][y] = '#';
    }
}

// check if player has four in a row
bool Obstacles_Board::has_four(char symbol) const
{
    // check rows
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j <= 2; j++)
        {
            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol &&
                board[i][j + 3] == symbol)
                return true;
        }
    }

    // check columns
    for (int j = 0; j < 6; j++)
    {
        for (int i = 0; i <= 2; i++)
        {
            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol &&
                board[i + 3][j] == symbol)
                return true;
        }
    }

    // check diagonals
    for (int i = 0; i <= 2; i++)
    {
        for (int j = 0; j <= 2; j++)
        {
            // diagonal top-left to bottom-right
            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol &&
                board[i + 3][j + 3] == symbol)
                return true;

            // diagonal top-right to bottom-left
            if (board[i][j + 3] == symbol &&
                board[i + 1][j + 2] == symbol &&
                board[i + 2][j + 1] == symbol &&
                board[i + 3][j] == symbol)
                return true;
        }
    }

    return false;
}

// update board
bool Obstacles_Board::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    // check position
    if (!in_bounds(x, y))
        return false;

    // check if cell is empty
    if (board[x][y] != ' ')
        return false;

    // check symbol
    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;
    roundMoves++;

    // after both players finish their turns
    if (roundMoves == 2)
    {
        add_obstacles();
        roundMoves = 0;
    }

    return true;
}

// check which player won
bool Obstacles_Board::is_win(const bgf::Player<char>& player) const
{
    return has_four(player.get_symbol());
}

// check التعادل
bool Obstacles_Board::is_draw(const bgf::Player<char>& player) const
{
    // check if there are no empty cells
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (board[i][j] == ' ')
                return false;
        }
    }

    return true;
}

// get all valid moves
vector<bgf::Move<char>> Obstacles_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            if (board[i][j] == ' ')
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}


// 2. Obstacles_UI Class
//***********************************

Obstacles_UI::Obstacles_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// choose player type without AI
bgf::PlayerType Obstacles_UI::prompt_player_type_no_ai(const string& label)
{
    cout << "Choose " << label << " type:\n"
        << "1. Human\n"
        << "2. Random Computer\n> ";

    int choice = 1;

    while (!(cin >> choice) || choice < 1 || choice > 2)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 2)
        return bgf::PlayerType::RANDOM;

    return bgf::PlayerType::HUMAN;
}

// create player
shared_ptr<bgf::Player<char>> Obstacles_UI::create_player(
    const string& name,
    char symbol,
    bgf::PlayerType type
)
{
    if (type == bgf::PlayerType::RANDOM)
        return make_shared<bgf::RandomPlayer<char>>(name, symbol);

    return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

// setup players
array<shared_ptr<bgf::Player<char>>, 2> Obstacles_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type_no_ai("Player 1");

    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type_no_ai("Player 2");

    players[0] = create_player(name1, 'X', type1);
    players[1] = create_player(name2, 'O', type2);

    return players;
}

// get human move
optional<bgf::Move<char>> Obstacles_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int x, y;

    while (true)
    {
        cout << player.get_name() << " (" << player.get_symbol()
            << "), enter row and column (0-5): ";

        cin >> x >> y;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (x < 0 || x >= 6 || y < 0 || y >= 6)
        {
            cout << "Invalid position. Enter values from 0 to 5.\n";
            continue;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
}
