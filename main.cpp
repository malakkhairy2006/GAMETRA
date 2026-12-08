
#include <iostream>
#include <memory>
#include <limits>

#include "BoardGame_Framework.h"
#include "Games/Numerical_tic_tac_toe/Numerical_tic_tac_toe.h"
// #include "Games/Obstacles_Tic_Tac_Toe/Obstacles_Tic_Tac_Toe.h"
// #include "Games/Infinity_Tic_Tac_Toe/Infinity_Tic_Tac_Toe.h"

using namespace std;

void play_numerical_tic_tac_toe()
{
    auto board = make_shared<Numerical_Board>();
    auto ui = make_shared<Numerical_UI>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);

    game.run();
}

// Add the other games here when their classes are ready.

/*
void play_obstacles_tic_tac_toe()
{
    auto board = make_shared<Obstacles_Board>();
    auto ui = make_shared<Obstacles_UI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();
}
*/

int main()
{
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "          TIC-TAC-TOE GAMES\n";
        cout << "====================================\n";

        cout << "1. Numerical Tic-Tac-Toe\n";
        // cout << "2. Obstacles Tic-Tac-Toe\n";
        // cout << "3. Infinity Tic-Tac-Toe\n";
        cout << "0. Exit\n";

        cout << "====================================\n";
        cout << "Choose a game: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice)
        {
        case 1:
            play_numerical_tic_tac_toe();
            break;

        // case 2:
        //     cout << "Obstacles Tic-Tac-Toe is not implemented yet.\n";
        //     break;

        // case 3:
        //     cout << "Infinity Tic-Tac-Toe is not implemented yet.\n";
        //     break;

        case 0:
            cout << "Thanks for playing!\n";
            break;

        default:
            cout << "Invalid choice. Please choose from the menu.\n";
        }

    } while (choice != 0);

    return 0;
}
