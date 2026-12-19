#include "Player.h"
#include "Card.h"
#include "GameObject.h"

Player::Player(Cell * pCell, int playerNum) : stepCount(0), wallet(100), playerNum(playerNum)
{
	this->pCell = pCell;
	this->turnCount = 0;
	this->num_of_turns_canceled = 0;
	this->turns_banned = 0;
	this->num_banned = 0;
	this->counter_for_30_coins_wallet_rule = 0;
	this->get_banned = false;

	// Make all the needed initialization or validations
}

// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetWallet(int wallet)
{
	if (wallet >= 0)
	{
		this->wallet = wallet;
	}
	else this->wallet = 0;
	// Make any needed validations
}

int Player::GetWallet() const
{
	return wallet;
}

int Player::GetTurnCount() const
{
	return turnCount;
}

int Player::GetPlayernum() const
{
	return playerNum;
}

void Player ::IncreamentStep(int steps)
{
	if (steps >= 0)
	this->stepCount += steps;
	else if (steps < 0)
		this->stepCount -= steps;
}

int Player :: GetStep() const
{
	return stepCount;
}


void Player :: set_data_default()
{
	this->SetWallet(100);
	this->stepCount = 0;
	this->turnCount = 0;
	this->num_of_turns_canceled = 0;
	this->turns_banned = 0;
	this->num_banned = 0;
	this->counter_for_30_coins_wallet_rule = 0;
	this->get_banned = false;
}

// ====== Drawing Functions ======

void Player::Draw(Output* pOut) const
{
	color playerColor = UI.PlayerColors[playerNum];


	///TODO: use the appropriate output function to draw the player with "playerColor"
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
}

void Player::ClearDrawing(Output* pOut) const
{
	color cellColor;
	
	if (pCell->HasCard())
	{
		int cardNum = pCell->HasCard()->GetCardNumber();
		if (cardNum >= 11 && cardNum <= 13)
			cellColor = UI.CardBought[cardNum - 11];
		else
			cellColor = UI.CellColor_HasCard;
	}
	else
	{
		cellColor = UI.CellColor_NoCard;
	}
	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);
}

bool Player::BannedTurns(int turns) {
	get_banned = true;
	num_banned = turns;
	return get_banned;
}

// ====== Game Functions ======

void Player::Move(Grid* pGrid, int diceNumber)
{
	if (num_of_turns_canceled >= 4) {
		counter_for_30_coins_wallet_rule ++;
		if ((counter_for_30_coins_wallet_rule-1) % 4 == 0) {
			SetWallet(GetWallet() + 30);
		}
	}
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==


	// 1- Increment the turnCount because calling Move() means that the player has rolled the dice once
	turnCount++;
	// 2- Check the turnCount to know if the wallet recharge turn comes (recharge wallet instead of move)
	//    If yes, recharge wallet and reset the turnCount and return from the function (do NOT move)
	if (turnCount == 4) {
		turnCount = 0;
		SetWallet(GetWallet() + diceNumber * 10);
		pGrid->PrintErrorMessage(to_string(diceNumber * 10) + "coins have been added to your wallet, click to continue...");
		return;
	}

	if (get_banned) {
		num_of_turns_canceled++;
		turns_banned++;
		if (turns_banned == num_banned) {
			get_banned = false;
			turns_banned = 0;
		}
		pGrid->PrintErrorMessage("Your banned from moving this turn, can't move...");
		return;
	}

	if (GetWallet() == 0) {
		pGrid->PrintErrorMessage("Your Wallet has ZERO coins, can't move...");
		num_of_turns_canceled++;
		return;
	}

	// 3- Set the justRolledDiceNum with the passed diceNumber
	justRolledDiceNum = diceNumber;
	/* 4 - Get the player current cell position, say "pos", and add to it the diceNumber(update the position)
	    Using the appropriate function of CellPosition class to update "pos"

	CellPosition pos = pCell->GetCellPosition();
	pos.AddCellNum(justRolledDiceNum);

	// 5- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed position, "pos" (the updated one)
	//    the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position

	pGrid->UpdatePlayerCell(this, pos);

	// 6- Apply() the game object of the reached cell (if any)

	if (pCell->HasCard() || pCell->HasElevator()) {
		pCell->GetGameObject()->Apply(pGrid,this);
	}

	IncreamentStep(justRolledDiceNum);

	// 7- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)

	if (pCell->GetCellPosition().GetCellNum() == 99) {
		pGrid->SetEndGame(true);

	}*/
	MoveSteps(pGrid, justRolledDiceNum);
}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(wallet) + ", ";
	playersInfo += to_string(turnCount) + ", ";
	playersInfo += to_string(stepCount) + ")";
}

void Player::MoveSteps(Grid* pGrid, int steps)
{
	// 4- Get the player current cell position, say "pos", and add to it the diceNumber (update the position)
	//    Using the appropriate function of CellPosition class to update "pos"
	CellPosition pos = pCell->GetCellPosition();
	pos.AddCellNum(steps);
	// 5- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed position, "pos" (the updated one)
	//    the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position
	pGrid->UpdatePlayerCell(this, pos);
	// 6- Apply() the game object of the reached cell (if any)
	if (pCell->HasCard() || pCell->HasElevator()) {
		pCell->GetGameObject()->Apply(pGrid, this);
	}

	IncreamentStep(steps);
	// 7- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)
	//if (pCell->GetCellPosition().GetCellNum() == 99) {
	if (pCell->GetCellPosition().GetCellNum() == 99) {
		pGrid->SetEndGame(true);
	}
	
}

