#include "CardThree.h"

CardThree::CardThree(const CellPosition& pos) : Card(pos)
{
	cardNumber = 3;
}

CardThree::~CardThree()
{
}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 3. Click to continue ...");
	pPlayer->BannedTurns(2);
	pGrid->PrintErrorMessage("Card 3 executed: You are banned for 2 turns.");
}

Card* CardThree::Clone() const
{
	return new CardThree(*this);
}

void CardThree::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardThree::Load(ifstream& InFile)
{
	// No parameters to load for CardThree
}
