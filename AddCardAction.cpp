#include "AddCardAction.h"

#include "Input.h"
#include "Output.h"

#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardSeven.h"
#include "CardEight.h"
#include "CardNine.h"
#include "CardTen.h"
#include "CardEleven.h"
#include "CardTwelve.h"
#include "CardThirteen.h"

AddCardAction::AddCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

AddCardAction::~AddCardAction()
{
}
//Complete the function with all Card validation
void AddCardAction::getValidCell(CellPosition& pos)
{
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();


	bool valid = false;
	while (!valid)
	{
		int x = -1; int y = -1;
		pIn->GetPointClicked(x, y);
		if (pIn->IsCancel(x, y))
		{
			CancelAction();
			return;
		}
		CellPosition p(x, y);
		int cellnumber = p.GetCellNum();
		if (p.IsValidCell() && cellnumber != 1 && cellnumber != 99 && !(pGrid->HasCard(p)) &&!(pGrid->HasElevator(p)))
		{
			pos = p;
			valid = true;
		}
		else
		{
			pOut->PrintMessage("Invalid cell! Click on a valid cell (not 1 or 99), or click Cancel...");

		}


	}
}
void AddCardAction::ReadActionParameters()
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use AddCardAction::getValidCell()
	pOut->PrintMessage("Click on the cell where you want to add the card...");
	getValidCell(cardPosition);
	if (!(cardPosition.IsValidCell()))
		return;

	// 3- Read a correct "cardNumber" parameter and set its data member
	pOut->PrintMessage("Enter card number from 1 to 13...");
	int cardnum = pIn->GetInteger(pOut);
	while (!(cardnum >= 1 && cardnum <= 13)) {
		pOut->PrintMessage("Invalid Number! Enter a valid number from 1 to 13...");
		cardnum = pIn->GetInteger(pOut);
	}
	cardNumber = cardnum;
	// 4- Clear status bar
	pOut->ClearStatusBar();
}

void AddCardAction::Execute()
{


	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first
	ReadActionParameters();
	if (!(cardPosition.IsValidCell()))
		return;

	// 2- Switch case on cardNumber data member and create the appropriate card object type
	Card* pCard = NULL; // will point to the card object type
	switch (cardNumber)
	{
	case 1:
		pCard = new CardOne(cardPosition);
		break;
		// A- Add the remaining cases
	case 2:
		pCard = new	CardTwo(cardPosition);
		break;
	case 3:
		pCard = new CardThree(cardPosition);
		break;
	case 4:
		pCard = new CardFour(cardPosition);
		break;
	case 5:
		pCard = new CardFive(cardPosition);
		break;
	case 6:
		pCard = new CardSix(cardPosition);
		break;
	case 7:
		pCard = new CardSeven(cardPosition);
		break;
	case 8:
		pCard = new CardEight(cardPosition);
		break;
	case 9:
		pCard = new CardNine(cardPosition);
		break;
	case 10:
		pCard = new CardTen(cardPosition);
		break;
	case 11:
		pCard = new CardEleven(cardPosition);
		break;
	case 12:
		pCard = new CardTwelve(cardPosition);
		break;
	case 13:
		pCard = new CardThirteen(cardPosition);
		break;
	}

	// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)
	if (pCard)
	{
		// A- We get a pointer to the Grid from the ApplicationManager
		Grid* pointerToGrid =pManager->GetGrid();
		// B- Make the "pCard" reads its card parameters: ReadCardParameters(), It is virtual and depends on the card type
		pCard->ReadCardParameters(pointerToGrid);
		// C- Add the card object to the GameObject of its Cell:
		pointerToGrid->AddObjectToCell(pCard);

	}

	// Here, the card is created and added to the GameObject of its Cell, so we finished executing the AddCardAction

}
void AddCardAction::CancelAction()
{
	cardNumber = -1;
	cardPosition.SetVCell(-1);
	cardPosition.SetHCell(-1);
	Action::CancelAction();
}
