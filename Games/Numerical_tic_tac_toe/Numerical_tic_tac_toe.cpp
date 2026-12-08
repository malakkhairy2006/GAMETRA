
#include <bits/stdc++.h>
#include "Numerical_Tic_Tac_Toe.h"
using namespace std;

// 1. Numerical_Board Class
//**************************************

// board constructor row 3 , cloumn 3 , all cells are blank and = 0
Numerical_Board::Numerical_Board() : bgf::Board<int>(3 , 3 , 0) {}

// Check if number was used before
bool Numerical_Board::isNumberUsed(int num) const
{
    return find(usedNumbers.begin(), usedNumbers.end(), num)
           != usedNumbers.end();
}

bool Numerical_Board::is_number_used(int num) const
{
    return isNumberUsed(num);
}

//update board function

bool Numerical_Board::update_board(const bgf::Move<int>& move) 
{
  //get row , column and chosen no
int x= move.get_x(); //row
int y= move.get_y(); //column
int num = move.get_symbol(); //the chosen no by player
  
  // check if it is inside board
if (!in_bounds(x, y)) {
    return false;
}
  // check if the cell is empty (not used ) or not 
  if (board[x][y] != 0) {
    return false;
}
   // Check if the number is between 1 and 9
    if (num < 1 || num > 9) {
        return false;
    }
  //check if it used before or not 
  if (isNumberUsed(num)) {
        return false;
}
  // if all good put num on board 
      board[x][y] = num;
  // record num as used 
    usedNumbers.push_back(num);
  // inc moves by 1 
    n_moves++;
    return true;
}

// Return all possible moves for the Random Player
vector<bgf::Move<int>> Numerical_Board::get_valid_moves(int symbol) const
{
    vector<bgf::Move<int>> moves;

    for (int x = 0; x < 3; x++)
    {
        for (int y = 0; y < 3; y++)
        {
            if (board[x][y] == 0)
            {
                for (int num = 1; num <= 9; num++)
                {
                    if (!isNumberUsed(num))
                    {
                        if ((symbol == 1 && num % 2 != 0) ||
                            (symbol == 2 && num % 2 == 0))
                        {
                            moves.push_back(bgf::Move<int>(x, y, num));
                        }
                    }
                }
            }
        }
    }

    return moves;
}

// check which player won function 
bool Numerical_Board::is_win(const bgf::Player<int>& player) const 
{
int sum ;
// check if rows = 15 
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0) {
            sum = board[i][0] + board[i][1] + board[i][2];
            if (sum == 15) return true;
        }
    }
// check if coulmns = 15 
    for (int i = 0; i < 3; ++i) {
        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0) {
            sum = board[0][i] + board[1][i] + board[2][i];
            if (sum == 15) return true;
        }
    }
// Check if diagonals = 15
    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0) {
        sum = board[0][0] + board[1][1] + board[2][2];
        if (sum == 15) return true;
    }

    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0) {
        sum = board[0][2] + board[1][1] + board[2][0];
        if (sum == 15) return true;
    }

    return false;
}

//check التعادل function 
bool Numerical_Board::is_draw(const bgf::Player<int>& player) const
{
    return n_moves == 9 && !is_win(player);
}


//2. Numerical_UI Class
//***********************************

 // Constructor: Initialize the lists of available numbers
Numerical_UI::Numerical_UI()
{
    odd_nums = {1, 3, 5, 7, 9};
    even_nums = {2, 4, 6, 8};
}
// display avb. nums 

void Numerical_UI::display_available_nums(
    const bgf::Player<int>& player) const
{
    cout << "\nAvailable numbers: ";

    const auto* gameBoard =
        dynamic_cast<const Numerical_Board*>(player.get_board_ptr());

 // Display available odd nums
    if (player.get_symbol() == 1)
    {
        for (int num : odd_nums)
        {
            if (gameBoard == nullptr || !gameBoard->is_number_used(num))
                cout << num << " ";
        }
    }
    else
    {
// Display available even numbers
        for (int num : even_nums)
        {
            if (gameBoard == nullptr || !gameBoard->is_number_used(num))
                cout << num << " ";
        }
    }

    cout << endl;
}

// make user choose then check if correct
int Numerical_UI::get_valid_num(const bgf::Player<int>& player)
{
    int num;

    const auto* gameBoard =
        dynamic_cast<const Numerical_Board*>(player.get_board_ptr());

    while (true)
    {
        cout << "Choose a number: ";

        if (!(cin >> num))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        if (num < 1 || num > 9)
        {
            cout << "Number must be between 1 and 9.\n";
            continue;
        }

        if (player.get_symbol() == 1 && num % 2 == 0)
        {
            cout << "You must choose an odd number.\n";
            continue;
        }

        if (player.get_symbol() == 2 && num % 2 != 0)
        {
            cout << "You must choose an even number.\n";
            continue;
        }

        if (gameBoard != nullptr && gameBoard->is_number_used(num))
        {
            cout << "This number has already been used. Choose another number.\n";
            continue;
        }

        return num;
    }
}

// Create player
shared_ptr<bgf::Player<int>> Numerical_UI::create_player(
    const string& name,
    int symbol,
    bgf::PlayerType type)
{
    if (type == bgf::PlayerType::RANDOM)
    {
        return make_shared<bgf::RandomPlayer<int>>(name, symbol);
    }

    if (type == bgf::PlayerType::AI)
    {
        class NumericalAIPlayer : public bgf::Player<int>
        {
        private:
            mt19937 rng{ random_device{}() };

        public:
            NumericalAIPlayer(const string& name, int symbol)
                : bgf::Player<int>(name, symbol, bgf::PlayerType::AI)
            {
            }

            optional<bgf::Move<int>> choose_move() override
            {
                const bgf::Board<int>* currentBoard = this->get_board_ptr();

                if (currentBoard == nullptr)
                    return nullopt;

                vector<bgf::Move<int>> moves =
                    currentBoard->get_valid_moves(this->symbol);

                if (moves.empty())
                    return nullopt;

                uniform_int_distribution<int> dist(
                    0, static_cast<int>(moves.size()) - 1);

                return moves[dist(rng)];
            }
        };

        return make_shared<NumericalAIPlayer>(name, symbol);
    }

    return make_shared<bgf::Player<int>>(name, symbol, type);
}

// Setup players
array<shared_ptr<bgf::Player<int>>, 2> Numerical_UI::setup_players()
{
    array<shared_ptr<bgf::Player<int>>, 2> players;

    cout << "\n--- Player 1 Setup (Odd Numbers) ---\n";
    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    cout << "\n--- Player 2 Setup (Even Numbers) ---\n";
    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    players[0] = create_player(name1, 1, type1);
    players[1] = create_player(name2, 2, type2);

    return players;
}

// Get human move
optional<bgf::Move<int>> Numerical_UI::get_human_move(
    const bgf::Player<int>& player)
{
    int row, col;

    const bgf::Board<int>* gameBoard = player.get_board_ptr();

    if (gameBoard == nullptr)
        return nullopt;

    while (true)
    {
        display_available_nums(player);

        cout << "Enter row (0-2): ";

        if (!(cin >> row))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        cout << "Enter column (0-2): ";

        if (!(cin >> col))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Enter a number.\n";
            continue;
        }

        if (!gameBoard->in_bounds(row, col))
        {
            cout << "Invalid position. Choose row and column between 0 and 2.\n";
            continue;
        }

        if (gameBoard->get_cell(row, col) != 0)
        {
            cout << "This cell is already occupied. Choose another cell.\n";
            continue;
        }

        int num = get_valid_num(player);

        return bgf::Move<int>(row, col, num);
    }
}
