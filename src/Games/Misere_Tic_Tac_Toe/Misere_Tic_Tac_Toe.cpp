
#include "Misere_Tic_Tac_Toe.h"

#include <iostream>
#include <algorithm>

using namespace std;

// 1. Misere_Board Class
//**************************************

Misere_Board::Misere_Board()
    : bgf::Board<char>(3, 3, ' ')
{
}

// check if a player has three in a row
bool Misere_Board::has_three(char symbol) const
{
    // check rows
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
            return true;
    }

    // check columns
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == symbol &&
            board[1][j] == symbol &&
            board[2][j] == symbol)
            return true;
    }

    // check main diagonal
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
        return true;

    // check secondary diagonal
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    return false;
}

// update board
bool Misere_Board::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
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
bool Misere_Board::is_win(const bgf::Player<char>& player) const
{
    char opponentSymbol = (player.get_symbol() == 'X') ? 'O' : 'X';

    return has_three(opponentSymbol);
}

// check if player completed a line
bool Misere_Board::is_lose(const bgf::Player<char>& player) const
{
    return has_three(player.get_symbol());
}

// check التعادل
bool Misere_Board::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 &&
           !has_three('X') &&
           !has_three('O');
}

// get all empty cells
vector<bgf::Move<char>> Misere_Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ')
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

// 2. Misere_AI_Player Class
//**************************************

Misere_AI_Player::Misere_AI_Player(const string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

// check if a player has three in a row
bool Misere_AI_Player::has_three(
    const vector<vector<char>>& currentBoard,
    char symbol
) const
{
    // check rows
    for (int i = 0; i < 3; i++)
    {
        if (currentBoard[i][0] == symbol &&
            currentBoard[i][1] == symbol &&
            currentBoard[i][2] == symbol)
            return true;
    }

    // check columns
    for (int j = 0; j < 3; j++)
    {
        if (currentBoard[0][j] == symbol &&
            currentBoard[1][j] == symbol &&
            currentBoard[2][j] == symbol)
            return true;
    }

    // check main diagonal
    if (currentBoard[0][0] == symbol &&
        currentBoard[1][1] == symbol &&
        currentBoard[2][2] == symbol)
        return true;

    // check secondary diagonal
    if (currentBoard[0][2] == symbol &&
        currentBoard[1][1] == symbol &&
        currentBoard[2][0] == symbol)
        return true;

    return false;
}

// calculate the best move using minimax
int Misere_AI_Player::minimax(
    vector<vector<char>>& currentBoard,
    char currentSymbol,
    char aiSymbol,
    int depth
) const
{
    char previousSymbol = (currentSymbol == 'X') ? 'O' : 'X';

    // check if the previous player completed a line
    if (has_three(currentBoard, previousSymbol))
    {
        if (previousSymbol == aiSymbol)
            return -10 + depth;

        return 10 - depth;
    }

    // check draw
    bool boardFull = true;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (currentBoard[i][j] == ' ')
                boardFull = false;
        }
    }

    if (boardFull)
        return 0;

    // AI tries to get the highest score
    if (currentSymbol == aiSymbol)
    {
        int bestScore = -1000;

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (currentBoard[i][j] == ' ')
                {
                    currentBoard[i][j] = currentSymbol;

                    int score = minimax(
                        currentBoard,
                        (currentSymbol == 'X') ? 'O' : 'X',
                        aiSymbol,
                        depth + 1
                    );

                    currentBoard[i][j] = ' ';

                    bestScore = max(bestScore, score);
                }
            }
        }

        return bestScore;
    }

    // opponent tries to get the lowest score
    else
    {
        int bestScore = 1000;

        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (currentBoard[i][j] == ' ')
                {
                    currentBoard[i][j] = currentSymbol;

                    int score = minimax(
                        currentBoard,
                        (currentSymbol == 'X') ? 'O' : 'X',
                        aiSymbol,
                        depth + 1
                    );

                    currentBoard[i][j] = ' ';

                    bestScore = min(bestScore, score);
                }
            }
        }

        return bestScore;
    }
}

// get smart AI move
optional<bgf::Move<char>> Misere_AI_Player::choose_move()
{
    const bgf::Board<char>* currentBoard = this->get_board_ptr();

    if (!currentBoard)
        return nullopt;

    vector<vector<char>> tempBoard = currentBoard->get_board_matrix();

    int bestScore = -1000;
    optional<bgf::Move<char>> bestMove = nullopt;

    // try all empty cells
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (tempBoard[i][j] == ' ')
            {
                tempBoard[i][j] = this->get_symbol();

                int score = minimax(
                    tempBoard,
                    (this->get_symbol() == 'X') ? 'O' : 'X',
                    this->get_symbol(),
                    1
                );

                tempBoard[i][j] = ' ';

                if (score > bestScore)
                {
                    bestScore = score;
                    bestMove = bgf::Move<char>(i, j, this->get_symbol());
                }
            }
        }
    }

    return bestMove;
}

// 3. Misere_UI Class
//***********************************

Misere_UI::Misere_UI()
    : bgf::ConsoleUI<char>(3)
{
}

// ask for player type
bgf::PlayerType Misere_UI::prompt_player_type_with_ai(const string& label)
{
    int choice;

    cout << "Choose " << label << " type:" << endl;
    cout << "1. Human" << endl;
    cout << "2. Random Computer" << endl;
    cout << "3. Smart AI" << endl;

    while (true)
    {
        cout << "Enter choice (1-3): ";

        if (cin >> choice && choice >= 1 && choice <= 3)
        {
            if (choice == 1) return bgf::PlayerType::HUMAN;
            if (choice == 2) return bgf::PlayerType::RANDOM;
            return bgf::PlayerType::AI;
        }

        cout << "Invalid choice. Try again." << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// create player
shared_ptr<bgf::Player<char>> Misere_UI::create_player(
    const string& name,
    char symbol,
    bgf::PlayerType type
)
{
    if (type == bgf::PlayerType::RANDOM)
        return make_shared<bgf::RandomPlayer<char>>(name, symbol);

    if (type == bgf::PlayerType::AI)
        return make_shared<Misere_AI_Player>(name, symbol);

    return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

// setup players
array<shared_ptr<bgf::Player<char>>, 2> Misere_UI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    string name;
    bgf::PlayerType type;

    cout << "\n--- Player 1 ---\n";
    type = prompt_player_type_with_ai("Player 1");
    name = prompt_player_name("Player 1");
    players[0] = create_player(name, 'X', type);

    cout << "\n--- Player 2 ---\n";
    type = prompt_player_type_with_ai("Player 2");
    name = prompt_player_name("Player 2");
    players[1] = create_player(name, 'O', type);

    return players;
}

// get human move
optional<bgf::Move<char>> Misere_UI::get_human_move(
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
            if (x >= 0 && x < 3 && y >= 0 && y < 3)
            {
                return bgf::Move<char>(x, y, player.get_symbol());
            }

            cout << "Invalid input. Row and column must be from 0 to 2." << endl;
        }
        else
        {
            cout << "Invalid input. Try again." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}
