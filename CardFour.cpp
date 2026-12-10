#include "CardFour.h"

CardFour::CardFour(const CellPosition& pos) : Card(pos)
{
	cardNumber = 4;
}
CardFour::~CardFour()
{
}

void CardFour::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 4. Click to continue ...");
	pPlayer->SetExtraTurns(1);
	pGrid->PrintErrorMessage("Card 4 executed: You get an immediate additional turn.");
}

void CardFour::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardFour::Load(ifstream& InFile)
{
	// No parameters to load for CardFour
}
