
#include "../../include/BoardGame_Framework.h"

#include "Games/SUS_Tic_Tac_Toe/SUS_Tic_Tac_Toe.h"
#include "Games/Four_in_a_row/Four_in_a_row.h"
#include "Games/Five_by_Five_Tic_Tac_Toe/Five_by_Five_Tic_Tac_Toe.h"
#include "Games/word_Tic_Tac_Toe/word_Tic_Tac_Toe.h"
#include "Games/Misere_Tic_Tac_Toe/Misere_Tic_Tac_Toe.h"
#include "Games/Diamond_Tic_Tac_Toe/Diamond_Tic_Tac_Toe.h"
#include "Games/Four_by_Four_Tic_Tac_Toe/Four_by_Four_Tic_Tac_Toe.h"
#include "Games/Pyramid_Tic_Tac_Toe/Pyramid_Tic_Tac_Toe.h"
#include "Games/Numerical_tic_tac_toe/Numerical_tic_tac_toe.h"
#include "Games/Obstacles_Tic_Tac_Toe/Obstacles_Tic_Tac_Toe.h"
#include "Games/Infinity_Tic_Tac_Toe/Infinity_Tic_Tac_Toe.h"

#include <iostream>
#include <memory>
#include <limits>

using namespace std;

// play game
template <typename T, typename BoardType, typename UIType>
void play_game()
{
    auto board = make_shared<BoardType>();
    auto ui = make_shared<UIType>();

    auto players = ui->setup_players();

    bgf::GameEngine<T> game(board, players, ui);
    game.run();
}

int main()
{
    int choice;

    while (true)
    {
        cout << "\n========== GAMETRA ==========\n";
        cout << "1. SUS\n";
        cout << "2. Four-in-a-Row\n";
        cout << "3. Five by Five Tic-Tac-Toe\n";
        cout << "4. Word Tic-Tac-Toe\n";
        cout << "5. Misere Tic-Tac-Toe\n";
        cout << "6. Diamond Tic-Tac-Toe\n";
        cout << "7. Four by Four Tic-Tac-Toe\n";
        cout << "8. Pyramid Tic-Tac-Toe\n";
        cout << "9. Numerical Tic-Tac-Toe\n";
        cout << "10. Obstacles Tic-Tac-Toe\n";
        cout << "11. Infinity Tic-Tac-Toe\n";
        cout << "0. Exit\n";
        cout << "=============================\n";

        cout << "Choose a game: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        if (choice == 0)
        {
            cout << "Thank you for playing GAMETRA!\n";
            break;
        }

        switch (choice)
        {
        case 1:
            play_game<char, SUS_Board, SUS_UI>();
            break;

        case 2:
            play_game<char, Four_Board, Four_UI>();
            break;

        case 3:
            play_game<char, Five_Board, Five_UI>();
            break;

        case 4:
            play_game<char, Word_Board, Word_UI>();
            break;

        case 5:
            play_game<char, Misere_Board, Misere_UI>();
            break;

        case 6:
            play_game<char, Diamond_Board, Diamond_UI>();
            break;

        case 7:
            play_game<char, Four_by_Four_Board, Four_by_Four_UI>();
            break;

        case 8:
            play_game<char, Pyramid_Board, Pyramid_UI>();
            break;

        case 9:
            play_game<int, Numerical_Board, Numerical_UI>();
            break;

        case 10:
            play_game<char, Obstacles_Board, Obstacles_UI>();
            break;

        case 11:
            play_game<char, Infinity_Board, Infinity_UI>();
            break;

        default:
            cout << "Invalid choice! Please choose from 0 to 11.\n";
        }
    }

    return 0;
}
