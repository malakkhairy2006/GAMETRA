#include <bits/stdc++.h>
#include "Numerical_Tic_Tac_Toe.h"
using namespace std;
// board 
Numerical_Board::Numerical_Board() : bgf::Board<int>(3 , 3 , 0) {}
//update board function
bool Numerical_Board::update_board(const bgf::Move<int>& move) 
{
int x= move.get_x(); //row
int y= move.get_y(); //column
int number = move.get_symbol(); //the chosen no by player
}
bool Numerical_Board::is_win(const bgf::Player<int>& player) const override; // check which player won 
bool Numerical_Board::is_draw(const bgf::Player<int>& player) const override; //check التعادل
};
