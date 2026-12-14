#include "CardEight.h"
CardEight::CardEight(const CellPosition& pos) : Card(pos)
{
	cardNumber = 8;
}
CardEight::~CardEight()
{
}

void CardEight::ReadCardParameters(Grid* pGrid)
{
}

void CardEight ::Read_Player(Grid* pGrid)
{
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pGrid->PrintErrorMessage("You have reached Card 8. Click to continue ...");
	pOut->PrintMessage("Please input the number of the player you want to freeze for 2 turns...");
	player_number = pIn->GetInteger(pOut);
	while (player_number < 0 || player_number >3 || player_number == pGrid->GetCurrentPlayer()->GetPlayernum())
	{
		if(player_number == pGrid->GetCurrentPlayer()->GetPlayernum())
		{
			pOut->PrintMessage("Invalid choice! Can't choose yourself!, Enter another player number..");
			player_number = pIn->GetInteger(pOut);
		}
		else
		{
			pOut->PrintMessage("Invalid number! Enter a valid number...");
			player_number = pIn->GetInteger(pOut);
		}
	}
	pOut->ClearStatusBar();
}

void CardEight::Apply(Grid* pGrid, Player* pPlayer)
{
	int count=0; // counts how many times the loop stands
	Read_Player(pGrid);
	while(pPlayer->GetPlayernum() != player_number)
	{
		pGrid->AdvanceCurrentPlayer();
		pPlayer = pGrid->GetCurrentPlayer();
		count++;
	}
	pPlayer->BannedTurns(2);
	for (int i=0; i<(4-count); i++)
	{
		pGrid->AdvanceCurrentPlayer();
		pPlayer = pGrid->GetCurrentPlayer();
	}
}

Card* CardEight::Clone() const
{
	return new CardEight(*this);
}

void CardEight::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardEight::Load(ifstream& InFile)
{
}