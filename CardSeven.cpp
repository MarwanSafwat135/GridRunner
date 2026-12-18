#include "CardSeven.h"
#include "CellPosition.h"
#include "Cell.h"

CardSeven::CardSeven(const CellPosition& pos) : Card(pos)
{
	cardNumber = 7;
}
CardSeven::~CardSeven()
{
}

void CardSeven ::ReadCardParameters(Grid* pGrid)
{
}

void CardSeven:: Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 7. Click to continue ...");
	CellPosition position_p1 = pPlayer->GetCell()->GetCellPosition();//position of the player landing on the card
	pGrid->AdvanceCurrentPlayer();
	Player* pPlayer_2 = pGrid->GetCurrentPlayer();
	CellPosition position_p2 = pPlayer_2->GetCell()->GetCellPosition(); //position of the next player in turn
	pGrid->UpdatePlayerCell(pPlayer, position_p2);
	pGrid->UpdatePlayerCell(pPlayer_2, position_p1); //Swapping is done
	pGrid->AdvanceCurrentPlayer();
	pGrid->AdvanceCurrentPlayer();
	pGrid->AdvanceCurrentPlayer();
	pGrid->UpdateInterface(); //Draw the new position
	pGrid->PrintErrorMessage("Card 7 executed: The current player and next player have swapped their position.");
}


Card* CardSeven::Clone() const
{
	return new CardSeven(*this);
}

void CardSeven::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardSeven::Load(ifstream& InFile)
{
}