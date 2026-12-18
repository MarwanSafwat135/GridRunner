#include "CardTen.h"
CardTen::CardTen(const CellPosition& pos) : Card(pos)
{
	cardNumber = 10;
}
CardTen::~CardTen()
{
}

void CardTen::ReadCardParameters(Grid* pGrid)
{
}


void CardTen::Calculate_average(Grid* pGrid, Player* pPlayer)
{
	int temp = 0;
	int amount = 0;
	int average;
	for (int i = 0; i < 3; i++)
	{

		pGrid->AdvanceCurrentPlayer();
		pPlayer = pGrid->GetCurrentPlayer();
		temp = pPlayer->GetWallet();
		amount += temp;
	}
	pGrid->AdvanceCurrentPlayer();
	pPlayer = pGrid->GetCurrentPlayer();

	average = amount / 3;

	if (average > pPlayer->GetWallet())
	{
		temp = pPlayer->GetWallet();
		pPlayer->SetWallet(average);
		average = temp;
	}
	
	for (int i = 0; i < 3; i++)
	{
		pGrid->AdvanceCurrentPlayer();
		pPlayer = pGrid->GetCurrentPlayer();
		pPlayer->SetWallet(average);
	}
	pGrid->AdvanceCurrentPlayer();
	pPlayer = pGrid->GetCurrentPlayer();
}

void CardTen :: Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 10. Click to continue ...");
	Calculate_average(pGrid, pPlayer);
	pGrid->PrintErrorMessage("Card 10 executed: all other players have the same amount of coins equals to the average!");
}

Card* CardTen::Clone() const
{
	return new CardTen(*this);
}

void CardTen::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardTen::Load(ifstream& InFile)
{
}