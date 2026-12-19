#include "EditCardAction.h"

#include "Input.h"
#include "Output.h"
#include "Grid.h"
#include "Card.h"
#include "CardEleven.h"
#include "CardTwelve.h"
#include "CardThirteen.h"

EditCardAction::EditCardAction(ApplicationManager* pApp) : Action(pApp)
{
}

EditCardAction::~EditCardAction()
{
}

void EditCardAction::CancelAction()
{
	cardPosition.SetVCell(-1);
	cardPosition.SetHCell(-1);
	Action::CancelAction();
}

void EditCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Click on the source to edit...");
	int x = -1, y = -1;
	pIn->GetPointClicked(x, y);

	if (pIn->IsCancel(x, y))
	{
		CancelAction();
		return;
	}

	CellPosition pos(x, y);
	if (!pos.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: Invalid cell! Click to continue ...");
		CancelAction();
		return;
	}

	Card* pCard = pGrid->HasCard(pos);
	if (!pCard)
	{
		pGrid->PrintErrorMessage("Error: Selected cell does not contain a card! Click to continue ...");
		CancelAction();
		return;
	}

	int cardNum = pCard->GetCardNumber();
	if (cardNum == 3 || cardNum == 4 || cardNum == 7 || cardNum == 8 || cardNum == 9 || cardNum == 10)
	{
		pGrid->PrintErrorMessage("Error: Card " + to_string(cardNum) + " has no parameters to edit! Click to continue ...");
		CancelAction();
		return;
	}

	cardPosition = pos;
	pOut->ClearStatusBar();
}

void EditCardAction::Execute()
{
	ReadActionParameters();

	if (!cardPosition.IsValidCell())
		return;

	Grid* pGrid = pManager->GetGrid();
	Card* pCard = pGrid->HasCard(cardPosition);

	if (pCard)
	{
		if (pCard->GetCardNumber() == 11)
			CardEleven::ResetParameters();
		else if (pCard->GetCardNumber() == 12)
			CardTwelve::ResetParameters();
		else if (pCard->GetCardNumber() == 13)
			CardThirteen::ResetParameters();
		pCard->ReadCardParameters(pGrid);
	}
}