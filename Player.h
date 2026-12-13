#pragma once

#include "Grid.h"
#include "Cell.h"

class Player
{
	Cell * pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)
	                       // player number does NOT change after construction (const.)

	int stepCount;		   // step count which is the same as his cellNum: from 1 to NumVerticalCells*NumHorizontalCells
	int wallet;		       // player's wallet (how many coins he has -- integer)
	int justRolledDiceNum; // the current dice number which is just rolled by the player
	int turnCount;         // a counter that starts with 0, is incremented with each dice roll
	                       // and reset again when reached 3
	                       // it is used to indicate when to move and when to add to your wallet
	int counter_for_30_coins_wallet_rule; //A counter that counts the turns of the 30 coins wallet rule
	int num_banned;			//to know how many turns the player is banned 
	int num_of_turns_canceled; //a counter that starts with 0, is incremented with every turn the player is canceled from execution
	int turns_banned; //a counter that counts the turns is banned now then reset

	bool get_banned; //a status that indicates if the player is banned from play or not
public:

	Player(Cell * pCell, int playerNum); // Constructor making any needed initializations

	// ====== Setters and Getters ======

	void SetCell(Cell * cell);		// A setter for the pCell
	Cell* GetCell() const;			// A getter for the pCell

	void SetWallet(int wallet);		// A setter for the wallet
	int GetWallet() const;			// a getter for the wallet

	void IncreamentStep(int steps);		//A func to increase the steps
	int GetStep() const;			// A Getter for the steps

	void set_data_default(); //A setter for all data members of the player

	int GetTurnCount() const;		// A getter for the turnCount
	int GetPlayernum() const;		// A getter for player number

	///TODO: You can add setters and getters for data members here (if needed)

	// ====== Drawing Functions ======

	void Draw(Output* pOut) const;			// Draws the Player's Circle on its current cell

	void ClearDrawing(Output* pOut) const;	// Clears the Player's Circle from its current cell

	// ====== Game Functions ======

	void Move(Grid * pGrid, int diceNumber);	// Moves the Player with the passed diceNumber 
	                                            // and Applies the Game Object's effect (if any) of the end reached cell 
	                                            // for example, if the end cell contains an elevator, take it
	
	void AppendPlayerInfo(string & playersInfo) const; // Appends player's info to the input string, 
	                                                   // for example: P0(wallet, turnCount)

	bool BannedTurns(int turns); // Sets the number of turns the player is banned from rolling the dice(From Card 3)
	bool ExtraTurns(); // Sets the number of extra turns the player has to roll the dice(From Card 4)

};

