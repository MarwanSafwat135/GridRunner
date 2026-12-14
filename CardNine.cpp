#include "CardNine.h"

CardNine::CardNine(const CellPosition& pos) : Card(pos)
{
	cardNumber = 9;
	amount_to_steal = 0;
}
CardNine::~CardNine()
{
}

void CardNine::ReadCardParameters(Grid* pGrid)
{
}


void CardNine :: Calculate_amount(Grid* pGrid, Player* pPlayer)
{
	int temp =0;
	for (int i=0; i<3; i++)
	{

		pGrid->AdvanceCurrentPlayer();
		pPlayer = pGrid->GetCurrentPlayer();
		temp = pPlayer->GetWallet() * 0.1;
		pPlayer->SetWallet(pPlayer->GetWallet() - temp);
		amount_to_steal += temp;
	}
	pGrid->AdvanceCurrentPlayer();
}

void CardNine::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 9. Click to continue ...");
	Calculate_amount(pGrid, pPlayer);
	pPlayer->SetWallet(pPlayer->GetWallet() + amount_to_steal);
	amount_to_steal = 0;
	pGrid->PrintErrorMessage("Card 9 executed: Player number " + to_string(pPlayer->GetPlayernum()) + " has stolen the rest!");
}


Card* CardNine::Clone() const
{
	return new CardNine(*this);
}

void CardNine::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardNine::Load(ifstream& InFile)
{
}