/**
 * @file Numerical_Tic_Tac_Toe.h
 * @brief Defines the Numerical Tic-Tac-Toe specific classes.
 *
 * This file provides:
 * - `Numerical_Board`: A specialized board class for the Numerical Tic-Tac-Toe game.
 * - `Numerical_UI`: A user interface class tailored to this game's setup and player interaction.
 */
#ifndef NUMERICAL_TIC_TAC_TOE_H
#define NUMERICAL_TIC_TAC_TOE_H


#include "BoardGame_Framework.h"
#include <vector>
#include <string>

using namespace std ;

// 1. Numerical_Board Class
//**************************************

class Numerical_Board : public bgf::Board<int> {

public : 

Numerical_Board() : bgf::Board<int>(3,3,0) {}

bool update_board(const bgf::Move<int>& move) override; //update
bool is_win(const bgf::Player<int>& player) const override; // check which player won 
bool is_draw(const bgf::Player<int>& player) const override; //check التعادل
};

//2. Numerical_UI Class
//***********************************

