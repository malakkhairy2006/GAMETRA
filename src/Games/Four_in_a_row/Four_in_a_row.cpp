
#include "Four_in_a_Row.h"

#include <iostream>
#include <limits>

using namespace std;

// 1. Four_Board Class
//**************************************

Four_Board::Four_Board()
    : bgf::Board<char>(6, 7, ' ')
{
}

// check if a symbol has four in a row
bool Four_Board::has_four(char symbol) const
{
    // Check horizontal
    for (int row = 0; row < 6; row++)
    {
        for (int col = 0; col <= 3; col++)
        {
            if (board[row][col] == symbol &&
                board[row][col + 1] == symbol &&
                board[row][col + 2] == symbol &&
                board[row][col + 3] == symbol)
            {
                return true;
            }
        }
    }

    // Check vertical
    for (int row = 0; row <= 2; row++)
    {
        for (int col = 0; col < 7; col++)
        {
            if (board[row][col] == symbol &&
                board[row + 1][col] == symbol &&
                board[row + 2][col] == symbol &&
                board[row + 3][col] == symbol)
            {
                return true;
            }
        }
    }

    // Check diagonal (top-left to bottom-right)
    for (int row = 0; row <= 2; row++)
    {
        for (int col = 0; col <= 3; col++)
        {
            if (board[row][col] == symbol &&
                board[row + 1][col + 1] == symbol &&
                board[row + 2][col + 2] == symbol &&
                board[row + 3][col + 3] == symbol)
            {
                return true;
            }
        }
    }

    // Check diagonal (top-right to bottom-left)
    for (int row = 0; row <= 2; row++)
    {
        for (int col = 3; col < 7; col++)
        {
            if (board[row][col] == symbol &&
                board[row + 1][col - 1] == symbol &&
                board[row + 2][col - 2] == symbol &&
                board[row + 3][col - 3] == symbol)
            {
                return true;
            }
        }
    }

    return false;
}

// update
bool Four_Board::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    // find the lowest available row in this column
    int lowestRow = -1;

    for (int i = 5; i >= 0; i--)
    {
        if (board[i][col] == ' ')
        {
            lowestRow = i;
            break;
        }
    }

    if (lowestRow == -1)
        return false;

    // the mark must be placed in the lowest available square
    if (row != lowestRow)
        return false;

    board[row][col] = symbol;
    n_moves++;

    return true;
}

// check which player won
bool Four_Board::is_win(const bgf::Player<char>& player) const
{
    return has_four(player.get_symbol());
}

// check if the other player won
bool Four_Board::is_lose(const bgf::Player<char>& player) const
{
    char opponentSymbol = (player.get_symbol() == 'X') ? 'O' : 'X';

    return has_four(opponentSymbol);
}

//check التعادل
bool Four_Board::is_draw(const bgf::Player<char>& player) const
{
    // the game is a draw when the board is full and no player has four in a row
    return n_moves == 42 && !has_four('X') && !has_four('O');
}

vector<bgf::Move<char>> Four_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> validMoves;

    // get the lowest available position in each column
    for (int col = 0; col < 7; col++)
    {
        for (int row = 5; row >= 0; row--)
        {
            if (board[row][col] == ' ')
            {
                validMoves.emplace_back(row, col, symbol);
                break;
            }
        }
    }

    return validMoves;
}

// 2. Four_UI Class
//***********************************

Four_UI::Four_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// make user choose player type
bgf::PlayerType Four_UI::prompt_player_type_no_ai(const string& label)
{
    int choice;

    while (true)
    {
        cout << "\nChoose player type for " << label << ":\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "Enter your choice: ";

        if (cin >> choice && (choice == 1 || choice == 2))
            break;

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Invalid choice. Please choose 1 or 2.\n";
    }

    if (choice == 1)
        return bgf::PlayerType::HUMAN;

    return bgf::PlayerType::RANDOM;
}

shared_ptr<bgf::Player<char>> Four_UI::create_player(
    const string& name,
    char symbol,
    bgf::PlayerType type
)
{
    if (type == bgf::PlayerType::RANDOM)
    {
        return make_shared<bgf::RandomPlayer<char>>(name, symbol);
    }

    return make_shared<bgf::Player<char>>(
        name,
        symbol,
        bgf::PlayerType::HUMAN
    );
}

array<shared_ptr<bgf::Player<char>>, 2> Four_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    cout << "\nFour-in-a-row: Get four marks in a row to win.\n";
    cout << "Choose a column from 0 to 6.\n";
    cout << "Your mark will be placed in the lowest available square.\n";

    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type_no_ai("Player 1");

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type_no_ai("Player 2");

    players[0] = create_player(name1, 'X', type1);
    players[1] = create_player(name2, 'O', type2);

    return players;
}

optional<bgf::Move<char>> Four_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int col;

    auto board = dynamic_cast<const Four_Board*>(
        player.get_board_ptr()
    );

    if (!board)
        return nullopt;

    while (true)
    {
        cout << "\n" << player.get_name() << "'s turn ("
             << player.get_symbol() << ").\n";

        cout << "Enter column (0-6): ";

        if (!(cin >> col))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (col < 0 || col > 6)
        {
            cout << "Invalid column. Choose a column from 0 to 6.\n";
            continue;
        }

        int row = -1;

        // find the lowest available row in the selected column
        for (int i = 5; i >= 0; i--)
        {
            if (board->get_cell(i, col) == ' ')
            {
                row = i;
                break;
            }
        }

        if (row == -1)
        {
            cout << "This column is full. Choose another column.\n";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}
