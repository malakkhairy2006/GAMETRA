
#include "Word_Tic_Tac_Toe.h"

#include <iostream>
#include <fstream>
#include <algorithm>
#include <cctype>
#include <limits>

using namespace std;

// 1. Word_Board Class
//**************************************

Word_Board::Word_Board()
    : bgf::Board<char>(3, 3, ' ')
{
    // load dictionary from dic.txt
    ifstream file("dic.txt");

    string word;

    if (file.is_open())
    {
        while (file >> word)
        {
            transform(word.begin(), word.end(), word.begin(), ::toupper);

            if (word.length() == 3)
                dictionary.insert(word);
        }

        file.close();
    }
    else
    {
        cout << "Error: dic.txt file not found!" << endl;
    }
}

// check if the word is valid
bool Word_Board::is_valid_word(const string& word) const
{
    return dictionary.find(word) != dictionary.end();
}

// update board
bool Word_Board::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char letter = toupper(move.get_symbol());

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (letter < 'A' || letter > 'Z')
        return false;

    board[x][y] = letter;
    n_moves++;

    return true;
}

// check which player won
bool Word_Board::is_win(const bgf::Player<char>& player) const
{
    string word;

    // check rows
    for (int i = 0; i < 3; i++)
    {
        word = "";

        for (int j = 0; j < 3; j++)
            word += board[i][j];

        if (is_valid_word(word))
            return true;
    }

    // check columns
    for (int j = 0; j < 3; j++)
    {
        word = "";

        for (int i = 0; i < 3; i++)
            word += board[i][j];

        if (is_valid_word(word))
            return true;
    }

    // check main diagonal
    word = "";

    for (int i = 0; i < 3; i++)
        word += board[i][i];

    if (is_valid_word(word))
        return true;

    // check secondary diagonal
    word = "";

    for (int i = 0; i < 3; i++)
        word += board[i][2 - i];

    if (is_valid_word(word))
        return true;

    return false;
}

// check التعادل
bool Word_Board::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9;
}

// get all empty cells
vector<bgf::Move<char>> Word_Board::get_valid_moves(char symbol) const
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

// check possible words for the smart AI
int Word_Board::count_possible_words(const vector<vector<char>>& currentBoard) const
{
    int count = 0;

    // check rows
    for (int i = 0; i < 3; i++)
    {
        string pattern = "";

        for (int j = 0; j < 3; j++)
            pattern += currentBoard[i][j];

        for (const string& word : dictionary)
        {
            bool match = true;

            for (int j = 0; j < 3; j++)
            {
                if (pattern[j] != ' ' && pattern[j] != word[j])
                {
                    match = false;
                    break;
                }
            }

            if (match)
                count++;
        }
    }

    // check columns
    for (int j = 0; j < 3; j++)
    {
        string pattern = "";

        for (int i = 0; i < 3; i++)
            pattern += currentBoard[i][j];

        for (const string& word : dictionary)
        {
            bool match = true;

            for (int i = 0; i < 3; i++)
            {
                if (pattern[i] != ' ' && pattern[i] != word[i])
                {
                    match = false;
                    break;
                }
            }

            if (match)
                count++;
        }
    }

    // check main diagonal
    string pattern = "";

    for (int i = 0; i < 3; i++)
        pattern += currentBoard[i][i];

    for (const string& word : dictionary)
    {
        bool match = true;

        for (int i = 0; i < 3; i++)
        {
            if (pattern[i] != ' ' && pattern[i] != word[i])
            {
                match = false;
                break;
            }
        }

        if (match)
            count++;
    }

    // check secondary diagonal
    pattern = "";

    for (int i = 0; i < 3; i++)
        pattern += currentBoard[i][2 - i];

    for (const string& word : dictionary)
    {
        bool match = true;

        for (int i = 0; i < 3; i++)
        {
            if (pattern[i] != ' ' && pattern[i] != word[i])
            {
                match = false;
                break;
            }
        }

        if (match)
            count++;
    }

    return count;
}

// get smart AI move
optional<bgf::Move<char>> Word_Board::get_smart_move() const
{
    int bestScore = -1;
    optional<bgf::Move<char>> bestMove = nullopt;

    // try every empty cell and every letter
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] != ' ')
                continue;

            for (char letter = 'A'; letter <= 'Z'; letter++)
            {
                vector<vector<char>> tempBoard = board;
                tempBoard[i][j] = letter;

                // check if this move wins immediately
                string word;

                // check rows
                bool winningMove = false;

                for (int r = 0; r < 3; r++)
                {
                    word = "";

                    for (int c = 0; c < 3; c++)
                        word += tempBoard[r][c];

                    if (is_valid_word(word))
                    {
                        winningMove = true;
                        break;
                    }
                }

                // check columns
                if (!winningMove)
                {
                    for (int c = 0; c < 3; c++)
                    {
                        word = "";

                        for (int r = 0; r < 3; r++)
                            word += tempBoard[r][c];

                        if (is_valid_word(word))
                        {
                            winningMove = true;
                            break;
                        }
                    }
                }

                // check diagonals
                if (!winningMove)
                {
                    word = "";

                    for (int k = 0; k < 3; k++)
                        word += tempBoard[k][k];

                    if (is_valid_word(word))
                        winningMove = true;
                }

                if (!winningMove)
                {
                    word = "";

                    for (int k = 0; k < 3; k++)
                        word += tempBoard[k][2 - k];

                    if (is_valid_word(word))
                        winningMove = true;
                }

                // choose winning move immediately
                if (winningMove)
                    return bgf::Move<char>(i, j, letter);

                // calculate how many words can still be formed
                int score = count_possible_words(tempBoard);

                if (score > bestScore)
                {
                    bestScore = score;
                    bestMove = bgf::Move<char>(i, j, letter);
                }
            }
        }
    }

    return bestMove;
}

// 2. Word_AI_Player Class
//**************************************

Word_AI_Player::Word_AI_Player(const string& name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

optional<bgf::Move<char>> Word_AI_Player::choose_move()
{
    const Word_Board* wordBoard =
        dynamic_cast<const Word_Board*>(this->get_board_ptr());

    if (!wordBoard)
        return nullopt;

    return wordBoard->get_smart_move();
}

// 3. Word_UI Class
//***********************************

Word_UI::Word_UI()
    : bgf::ConsoleUI<char>("Word Tic-Tac-Toe", "Create a valid three-letter word to win!")
{
}

// ask for player type
bgf::PlayerType Word_UI::prompt_player_type_with_ai(const string& label)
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
shared_ptr<bgf::Player<char>> Word_UI::create_player(
    const string& name,
    char symbol,
    bgf::PlayerType type
)
{
    if (type == bgf::PlayerType::RANDOM)
        return make_shared<bgf::RandomPlayer<char>>(name, symbol);

    if (type == bgf::PlayerType::AI)
        return make_shared<Word_AI_Player>(name, symbol);

    return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
}

// setup players
array<shared_ptr<bgf::Player<char>>, 2> Word_UI::setup_players()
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
optional<bgf::Move<char>> Word_UI::get_human_move(
    const bgf::Player<char>& player
)
{
    int x, y;
    char letter;

    while (true)
    {
        cout << player.get_name() << " (" << player.get_symbol()
             << "), enter row, column and letter: ";

        if (cin >> x >> y >> letter)
        {
            letter = toupper(letter);

            if (x >= 0 && x < 3 && y >= 0 && y < 3 &&
                letter >= 'A' && letter <= 'Z')
            {
                return bgf::Move<char>(x, y, letter);
            }

            cout << "Invalid input. Row and column must be from 0 to 2, "
                 << "and the letter must be A-Z." << endl;
        }
        else
        {
            cout << "Invalid input. Try again." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}
