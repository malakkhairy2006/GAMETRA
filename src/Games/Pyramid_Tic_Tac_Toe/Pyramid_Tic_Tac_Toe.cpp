
#include "Pyramid_Tic_Tac_Toe.h"

#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

// 1. Pyramid_Board Class
//**************************************

Pyramid_Board::Pyramid_Board()
    : bgf::Board<char>(3, 5, '#')
{
    // top row
    board[0][2] = ' ';

    // middle row
    for (int j = 1; j <= 3; j++)
        board[1][j] = ' ';

    // bottom row
    for (int j = 0; j < 5; j++)
        board[2][j] = ' ';
}

// check if cell belongs to the pyramid shape
bool Pyramid_Board::is_valid_cell(int x, int y) const
{
    if (!in_bounds(x, y))
        return false;

    if (x == 0)
        return y == 2;

    if (x == 1)
        return y >= 1 && y <= 3;

    if (x == 2)
        return true;

    return false;
}

// check if player has three in a row
bool Pyramid_Board::has_three(char symbol) const
{
    // horizontal, vertical and diagonal directions
    int dx[] = { 0, 1, 1, 1 };
    int dy[] = { 1, 0, 1, -1 };

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] != symbol)
                continue;

            // check all directions
            for (int k = 0; k < 4; k++)
            {
                int x1 = i + dx[k];
                int y1 = j + dy[k];

                int x2 = i + 2 * dx[k];
                int y2 = j + 2 * dy[k];

                if (is_valid_cell(x1, y1) &&
                    is_valid_cell(x2, y2) &&
                    board[x1][y1] == symbol &&
                    board[x2][y2] == symbol)
                    return true;
            }
        }
    }

    return false;
}

// update board
bool Pyramid_Board::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    // check if cell is valid
    if (!is_valid_cell(x, y))
        return false;

    // check if cell is empty
    if (board[x][y] != ' ')
        return false;

    // check symbol
    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

// check which player won
bool Pyramid_Board::is_win(const bgf::Player<char>& player) const
{
    return has_three(player.get_symbol());
}

// check التعادل
bool Pyramid_Board::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9;
}

// get all valid moves
vector<bgf::Move<char>> Pyramid_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (is_valid_cell(i, j) && board[i][j] == ' ')
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}


// 2. Pyramid_UI Class
//***********************************

Pyramid_UI::Pyramid_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// choose player type without AI
bgf::PlayerType Pyramid_UI::prompt_player_type_no_ai(const string& label)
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
shared_ptr<bgf::Player<char>> Pyramid_UI::create_player(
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
array<shared_ptr<bgf::Player<char>>, 2> Pyramid_UI::setup_players()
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
optional<bgf::Move<char>> Pyramid_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int x, y;

    while (true)
    {
        cout << player.get_name() << " (" << player.get_symbol()
            << "), enter row and column (0-2, 0-4): ";

        cin >> x >> y;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (x < 0 || x >= 3 || y < 0 || y >= 5)
        {
            cout << "Invalid position. Try again.\n";
            continue;
        }

        if ((x == 0 && y != 2) ||
            (x == 1 && (y < 1 || y > 3)))
        {
            cout << "This cell is outside the pyramid. Try again.\n";
            continue;
        }

        return bgf::Move<char>(x, y, player.get_symbol());
    }
}
