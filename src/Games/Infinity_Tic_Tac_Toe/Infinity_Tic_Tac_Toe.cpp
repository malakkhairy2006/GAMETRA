
#include "Infinity_Tic_Tac_Toe.h"

#include <iostream>
#include <limits>

using namespace std;

// 1. Infinity_Board Class
//**************************************

Infinity_Board::Infinity_Board()
    : bgf::Board<char>(3, 3, ' ')
{
}

// update
bool Infinity_Board::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[row][col] = symbol;
    movesOrder.push_back({ row, col });
    n_moves++;

    // after 6 marks, remove the oldest mark
    if (movesOrder.size() > 6)
    {
        pair<int, int> oldest = movesOrder.front();

        board[oldest.first][oldest.second] = ' ';
        movesOrder.pop_front();
    }

    return true;
}

// check which player won
bool Infinity_Board::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    // Check rows
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
        {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == symbol &&
            board[1][j] == symbol &&
            board[2][j] == symbol)
        {
            return true;
        }
    }

    // Check main diagonal
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
    {
        return true;
    }

    // Check secondary diagonal
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
    {
        return true;
    }

    return false;
}

//check التعادل
bool Infinity_Board::is_draw(const bgf::Player<char>& player) const
{
    // there is no draw in Infinity Tic-Tac-Toe
    return false;
}

vector<bgf::Move<char>> Infinity_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> validMoves;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            if (board[row][col] == ' ')
                validMoves.emplace_back(row, col, symbol);
        }
    }

    return validMoves;
}

// 2. Infinity_UI Class
//***********************************

Infinity_UI::Infinity_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// make user choose player type
bgf::PlayerType Infinity_UI::prompt_player_type_no_ai(const string& label)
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

    return make_shared<bgf::Player<char>>(
        name,
        symbol,
        bgf::PlayerType::HUMAN
    );
}

array<shared_ptr<bgf::Player<char>>, 2> Infinity_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    cout << "\nInfinity Tic-Tac-Toe: make 3 in a row.\n";
    cout << "Only the last 6 marks stay on the board.\n";

    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type_no_ai("Player 1");

    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type_no_ai("Player 2");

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
        cout << "\n" << player.get_name() << "'s turn ("
             << player.get_symbol() << ").\n";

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

        if (board->get_cell(row, col) != ' ')
        {
            cout << "This cell is already occupied. Choose another cell.\n";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}
