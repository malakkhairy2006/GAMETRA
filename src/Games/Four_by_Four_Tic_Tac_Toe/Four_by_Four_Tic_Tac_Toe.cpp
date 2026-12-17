
#include "Four_by_Four_Tic_Tac_Toe.h"

#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

// 1. Four_by_Four_Board Class
//**************************************

Four_by_Four_Board::Four_by_Four_Board()
    : bgf::Board<char>(4, 4, ' ')
{
    // Player 1 starting positions
    board[0][0] = 'X';
    board[0][1] = 'X';
    board[1][0] = 'X';
    board[1][1] = 'X';

    // Player 2 starting positions
    board[2][2] = 'O';
    board[2][3] = 'O';
    board[3][2] = 'O';
    board[3][3] = 'O';
}

// check if player has three in a row
bool Four_by_Four_Board::has_three(char symbol) const
{
    // check rows
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j <= 1; j++)
        {
            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol)
                return true;
        }
    }

    // check columns
    for (int j = 0; j < 4; j++)
    {
        for (int i = 0; i <= 1; i++)
        {
            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol)
                return true;
        }
    }

    // check diagonals
    for (int i = 0; i <= 1; i++)
    {
        for (int j = 0; j <= 1; j++)
        {
            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol)
                return true;

            if (board[i][j + 2] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j] == symbol)
                return true;
        }
    }

    return false;
}

// update board and move token
bool Four_by_Four_Board::update_board(const bgf::Move<char>& move)
{
    int to_x = move.get_x();
    int to_y = move.get_y();
    char symbol = move.get_symbol();

    // check destination
    if (!in_bounds(to_x, to_y) || board[to_x][to_y] != ' ')
        return false;

    // check origin
    if (!move.has_origin())
        return false;

    int from_x = move.get_origin()->first;
    int from_y = move.get_origin()->second;

    if (!in_bounds(from_x, from_y))
        return false;

    // check if source belongs to the player
    if (board[from_x][from_y] != symbol)
        return false;

    // check if move is horizontal or vertical only
    int distance = abs(to_x - from_x) + abs(to_y - from_y);

    if (distance != 1)
        return false;

    // move token
    board[to_x][to_y] = symbol;
    board[from_x][from_y] = ' ';

    n_moves++;

    return true;
}

// check which player won
bool Four_by_Four_Board::is_win(const bgf::Player<char>& player) const
{
    return has_three(player.get_symbol());
}

// check التعادل
bool Four_by_Four_Board::is_draw(const bgf::Player<char>& player) const
{
    char opponent = (player.get_symbol() == 'X') ? 'O' : 'X';

    return get_valid_moves(opponent).empty();
}

// get all valid moves
vector<bgf::Move<char>> Four_by_Four_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    int dx[] = { -1, 1, 0, 0 };
    int dy[] = { 0, 0, -1, 1 };

    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            if (board[i][j] == symbol)
            {
                // check adjacent squares
                for (int k = 0; k < 4; k++)
                {
                    int new_x = i + dx[k];
                    int new_y = j + dy[k];

                    if (in_bounds(new_x, new_y) && board[new_x][new_y] == ' ')
                    {
                        moves.push_back(
                            bgf::Move<char>(new_x, new_y, symbol, i, j)
                        );
                    }
                }
            }
        }
    }

    return moves;
}

// 2. Four_by_Four_UI Class
//***********************************

Four_by_Four_UI::Four_by_Four_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// choose player type without AI
bgf::PlayerType Four_by_Four_UI::prompt_player_type_no_ai(const string& label)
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
shared_ptr<bgf::Player<char>> Four_by_Four_UI::create_player(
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
array<shared_ptr<bgf::Player<char>>, 2> Four_by_Four_UI::setup_players()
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
optional<bgf::Move<char>> Four_by_Four_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int from_x, from_y;
    int to_x, to_y;

    while (true)
    {
        cout << player.get_name() << " (" << player.get_symbol()
            << "), enter the position of the token you want to move (row col): ";
        cin >> from_x >> from_y;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        cout << "Enter the destination position (row col): ";
        cin >> to_x >> to_y;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (from_x < 0 || from_x >= 4 || from_y < 0 || from_y >= 4 ||
            to_x < 0 || to_x >= 4 || to_y < 0 || to_y >= 4)
        {
            cout << "Invalid position. Enter values from 0 to 3.\n";
            continue;
        }

        return bgf::Move<char>(
            to_x, to_y, player.get_symbol(), from_x, from_y
        );
    }
}
