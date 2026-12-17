
#include "Five_by_Five_Tic_Tac_Toe.h"

#include <iostream>
#include <limits>

using namespace std;

// 1. Five_Board Class
//**************************************

Five_Board::Five_Board()
    : bgf::Board<char>(5, 5, ' ')
{
}

// update
bool Five_Board::update_board(const bgf::Move<char>& move)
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
    n_moves++;

    // check all possible three in a row sequences created by this move
    int directions[4][2] =
    {
        {0, 1},   // horizontal
        {1, 0},   // vertical
        {1, 1},   // main diagonal
        {1, -1}   // secondary diagonal
    };

    int points = 0;

    for (int i = 0; i < 4; i++)
    {
        int rowDirection = directions[i][0];
        int colDirection = directions[i][1];

        // check if the new mark is at the first, second or third position
        for (int j = -2; j <= 0; j++)
        {
            int startRow = row + j * rowDirection;
            int startCol = col + j * colDirection;

            int endRow = startRow + 2 * rowDirection;
            int endCol = startCol + 2 * colDirection;

            if (!in_bounds(startRow, startCol) ||
                !in_bounds(endRow, endCol))
            {
                continue;
            }

            if (board[startRow][startCol] == symbol &&
                board[startRow + rowDirection][startCol + colDirection] == symbol &&
                board[endRow][endCol] == symbol)
            {
                points++;
            }
        }
    }

    // give points to the player who created the sequence
    if (symbol == 'X')
        scoreX += points;
    else
        scoreO += points;

    return true;
}

// check which player won
bool Five_Board::is_win(const bgf::Player<char>& player) const
{
    // the game ends when only one square remains empty
    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();

    if (symbol == 'X')
        return scoreX > scoreO;

    if (symbol == 'O')
        return scoreO > scoreX;

    return false;
}

// check if the other player won
bool Five_Board::is_lose(const bgf::Player<char>& player) const
{
    // the game ends when only one square remains empty
    if (n_moves != 24)
        return false;

    char symbol = player.get_symbol();

    if (symbol == 'X')
        return scoreO > scoreX;

    if (symbol == 'O')
        return scoreX > scoreO;

    return false;
}

//check التعادل
bool Five_Board::is_draw(const bgf::Player<char>& player) const
{
    // the game is a draw when both players have the same score
    return n_moves == 24 && scoreX == scoreO;
}

vector<bgf::Move<char>> Five_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> validMoves;

    for (int row = 0; row < 5; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (board[row][col] == ' ')
                validMoves.emplace_back(row, col, symbol);
        }
    }

    return validMoves;
}

// 2. Five_UI Class
//***********************************

Five_UI::Five_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// make user choose player type
bgf::PlayerType Five_UI::prompt_player_type_no_ai(const string& label)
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

shared_ptr<bgf::Player<char>> Five_UI::create_player(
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

array<shared_ptr<bgf::Player<char>>, 2> Five_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    cout << "\n5x5 Tic-Tac-Toe: Make as many three in a row sequences as possible.\n";
    cout << "The game ends after 24 moves.\n";

    string name1 = prompt_player_name("Player 1 (X)");
    bgf::PlayerType type1 = prompt_player_type_no_ai("Player 1");

    string name2 = prompt_player_name("Player 2 (O)");
    bgf::PlayerType type2 = prompt_player_type_no_ai("Player 2");

    players[0] = create_player(name1, 'X', type1);
    players[1] = create_player(name2, 'O', type2);

    return players;
}

optional<bgf::Move<char>> Five_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int row, col;

    auto board = dynamic_cast<const Five_Board*>(
        player.get_board_ptr()
    );

    if (!board)
        return nullopt;

    while (true)
    {
        cout << "\n" << player.get_name() << "'s turn ("
             << player.get_symbol() << ").\n";

        cout << "Enter row and column (0-4): ";

        if (!(cin >> row >> col))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter two numbers.\n";
            continue;
        }

        if (!board->in_bounds(row, col))
        {
            cout << "Invalid position. Choose a row and column from 0 to 4.\n";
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
