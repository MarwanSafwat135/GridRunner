#include "CopyCardAction.h"
#include "Grid.h"
#include "Card.h"

CopyCardAction ::CopyCardAction(ApplicationManager *pApp) : Action(pApp)
{
	canceled = false;
	pCard = nullptr;
}

CopyCardAction :: ~CopyCardAction()
{
}

void CopyCardAction::CancelAction()
{
	canceled = true;
	Action::CancelAction();
}

void CopyCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Copy Card Selected. Click on the source cell. If you clicked on wrong cell, action will be canceled!");
	int x = -1; int y = -1;
	pIn->GetPointClicked(x, y);
	if (pIn->IsCancel(x, y))
	{
		CancelAction();
		return;
	}

	CellPosition pos(x, y);
	if (!pos.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error: Invalid cell! Action is canceled, click to continue ...");
		CancelAction();
		return;
	}

	pCard = pGrid->HasCard(pos);
	if (!pCard)
	{
		pGrid->PrintErrorMessage("Error: Selected cell does not contain a card! Action is canceled, click to continue ...");
		CancelAction();
		return;
	}

	pOut->ClearStatusBar();
}

void CopyCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters();
	if (canceled)
	{
		canceled = false;
		return;
	}
	pGrid->SetClipboard(pCard->Clone());
	pGrid->GetOutput()->PrintMessage("The card is copied in the clipboard, please Click on paste icon otherwise the clipboard will empty");
}