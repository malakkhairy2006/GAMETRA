
#include "Diamond_Tic_Tac_Toe.h"

#include <iostream>
#include <algorithm>

using namespace std;

// 1. Diamond_Board Class
//**************************************

Diamond_Board::Diamond_Board()
    : bgf::Board<char>(5, 5, ' ')
{
}

// check if cell belongs to the diamond shape
bool Diamond_Board::is_valid_cell(int x, int y) const
{
    if (!in_bounds(x, y))
        return false;

    if (x == 0 || x == 4)
        return y == 2;

    if (x == 1 || x == 3)
        return y >= 1 && y <= 3;

    return true;
}

// store all lines of three and four
vector<vector<pair<int, int>>> Diamond_Board::get_lines(int length) const
{
    vector<vector<pair<int, int>>> lines;

    // horizontal, vertical and diagonal directions
    int dx[] = { 0, 1, 1, 1 };
    int dy[] = { 1, 0, 1, -1 };

    for (int d = 0; d < 4; d++)
    {
        for (int i = 0; i < 5; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                vector<pair<int, int>> line;
                bool valid = true;

                for (int k = 0; k < length; k++)
                {
                    int x = i + k * dx[d];
                    int y = j + k * dy[d];

                    if (!is_valid_cell(x, y))
                    {
                        valid = false;
                        break;
                    }

                    line.push_back({ x, y });
                }

                if (valid)
                    lines.push_back(line);
            }
        }
    }

    return lines;
}

// check if player completed two lines
bool Diamond_Board::has_winning_combination(char symbol) const
{
    vector<vector<pair<int, int>>> linesThree = get_lines(3);
    vector<vector<pair<int, int>>> linesFour = get_lines(4);

    // check all lines of three
    for (const auto& lineThree : linesThree)
    {
        bool completeThree = true;

        for (const auto& cell : lineThree)
        {
            if (board[cell.first][cell.second] != symbol)
            {
                completeThree = false;
                break;
            }
        }

        if (!completeThree)
            continue;

        // check all lines of four
        for (const auto& lineFour : linesFour)
        {
            bool completeFour = true;

            for (const auto& cell : lineFour)
            {
                if (board[cell.first][cell.second] != symbol)
                {
                    completeFour = false;
                    break;
                }
            }

            if (!completeFour)
                continue;

            // check that the two lines have different directions
            int dxThree = lineThree[1].first - lineThree[0].first;
            int dyThree = lineThree[1].second - lineThree[0].second;

            int dxFour = lineFour[1].first - lineFour[0].first;
            int dyFour = lineFour[1].second - lineFour[0].second;

            if (dxThree == dxFour && dyThree == dyFour)
                continue;

            // check common cells
            int commonCells = 0;

            for (const auto& cellThree : lineThree)
            {
                for (const auto& cellFour : lineFour)
                {
                    if (cellThree == cellFour)
                        commonCells++;
                }
            }

            // the two lines can share one common mark
            if (commonCells <= 1)
                return true;
        }
    }

    return false;
}

// update board
bool Diamond_Board::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!is_valid_cell(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

// check which player won
bool Diamond_Board::is_win(const bgf::Player<char>& player) const
{
    return has_winning_combination(player.get_symbol());
}

// check if the other player won
bool Diamond_Board::is_lose(const bgf::Player<char>& player) const
{
    char opponentSymbol = (player.get_symbol() == 'X') ? 'O' : 'X';

    return has_winning_combination(opponentSymbol);
}

// check التعادل
bool Diamond_Board::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 13 &&
           !has_winning_combination('X') &&
           !has_winning_combination('O');
}

// get all empty cells
vector<bgf::Move<char>> Diamond_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 5; i++)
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

// 2. Diamond_UI Class
//***********************************

Diamond_UI::Diamond_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// ask for player type
bgf::PlayerType Diamond_UI::prompt_player_type_no_ai(const string& label)
{
    int choice;

    cout << "Choose " << label << " type:" << endl;
    cout << "1. Human" << endl;
    cout << "2. Random Computer" << endl;

    while (true)
    {
        cout << "Enter choice (1-2): ";

        if (cin >> choice && choice >= 1 && choice <= 2)
        {
            if (choice == 1) return bgf::PlayerType::HUMAN;
            return bgf::PlayerType::RANDOM;
        }

        cout << "Invalid choice. Try again." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// create player
shared_ptr<bgf::Player<char>> Diamond_UI::create_player(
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
array<shared_ptr<bgf::Player<char>>, 2> Diamond_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name;
    bgf::PlayerType type;

    cout << "\n--- Player 1 ---\n";
    type = prompt_player_type_no_ai("Player 1");
    name = prompt_player_name("Player 1");
    players[0] = create_player(name, 'X', type);

    cout << "\n--- Player 2 ---\n";
    type = prompt_player_type_no_ai("Player 2");
    name = prompt_player_name("Player 2");
    players[1] = create_player(name, 'O', type);

    return players;
}

// get human move
optional<bgf::Move<char>> Diamond_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int x, y;

    while (true)
    {
        cout << player.get_name() << " (" << player.get_symbol()
             << "), enter row and column: ";

        if (cin >> x >> y)
        {
            if (x >= 0 && x < 5 && y >= 0 && y < 5)
            {
                // check if cell belongs to the diamond
                bool validCell = false;

                if ((x == 0 || x == 4) && y == 2)
                    validCell = true;
                else if ((x == 1 || x == 3) && y >= 1 && y <= 3)
                    validCell = true;
                else if (x == 2)
                    validCell = true;

                if (validCell)
                {
                    return bgf::Move<char>(x, y, player.get_symbol());
                }

                cout << "This cell is outside the diamond shape." << endl;
            }
            else
            {
                cout << "Invalid input. Row and column must be from 0 to 4." << endl;
            }
        }
        else
        {
            cout << "Invalid input. Try again." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}
