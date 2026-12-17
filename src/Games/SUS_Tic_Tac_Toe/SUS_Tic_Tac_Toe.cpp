
#include "SUS_Tic_Tac_Toe.h"

#include <iostream>
#include <limits>

using namespace std;

// 1. SUS_Board Class
//**************************************

SUS_Board::SUS_Board()
    : bgf::Board<char>(3, 3, ' ')
{
}

// update
bool SUS_Board::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(row, col))
        return false;

    if (board[row][col] != ' ')
        return false;

    if (symbol != 'S' && symbol != 'U')
        return false;

    board[row][col] = symbol;
    n_moves++;

    // check all possible SUS sequences created by this move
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

            if (board[startRow][startCol] == 'S' &&
                board[startRow + rowDirection][startCol + colDirection] == 'U' &&
                board[endRow][endCol] == 'S')
            {
                points++;
            }
        }
    }

    // give points to the player who created the sequence
    if (symbol == 'S')
        scoreS += points;
    else
        scoreU += points;

    return true;
}

// check which player won
bool SUS_Board::is_win(const bgf::Player<char>& player) const
{
    // the game ends only when the board is full
    if (n_moves != 9)
        return false;

    char symbol = player.get_symbol();

    if (symbol == 'S')
        return scoreS > scoreU;

    if (symbol == 'U')
        return scoreU > scoreS;

    return false;
}

//check التعادل
bool SUS_Board::is_draw(const bgf::Player<char>& player) const
{
    // the game is a draw when the board is full and both players have the same score
    return n_moves == 9 && scoreS == scoreU;
}

vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const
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

// 2. SUS_UI Class
//***********************************

SUS_UI::SUS_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// make user choose player type
bgf::PlayerType SUS_UI::prompt_player_type_no_ai(const string& label)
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

shared_ptr<bgf::Player<char>> SUS_UI::create_player(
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

array<shared_ptr<bgf::Player<char>>, 2> SUS_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    cout << "\nSUS: Make as many S-U-S sequences as possible.\n";
    cout << "Player 1 uses S and Player 2 uses U.\n";
    cout << "The player with the most SUS sequences wins.\n";

    string name1 = prompt_player_name("Player 1 (S)");
    bgf::PlayerType type1 = prompt_player_type_no_ai("Player 1");

    string name2 = prompt_player_name("Player 2 (U)");
    bgf::PlayerType type2 = prompt_player_type_no_ai("Player 2");

    players[0] = create_player(name1, 'S', type1);
    players[1] = create_player(name2, 'U', type2);

    return players;
}

optional<bgf::Move<char>> SUS_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int row, col;

    auto board = dynamic_cast<const SUS_Board*>(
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
