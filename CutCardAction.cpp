#include "CutCardAction.h"
#include "Grid.h"
#include "Card.h"
#include "CardOne.h"
CutCardAction::CutCardAction(ApplicationManager* pApp) : Action(pApp)
{
	canceled = false;
	pCard = nullptr;
}

CutCardAction :: ~CutCardAction()
{
}

void CutCardAction::CancelAction()
{
	canceled = true;
	Action::CancelAction();
}

void CutCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Cut Card selected. Click on the source cell. If you clicked on wrong cell, action will be canceled!");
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



void CutCardAction::delete_card_from_source_cell(Grid* pGrid)
{
	source_position = pCard->GetPosition();
	pGrid->RemoveObjectFromCell(source_position, false);
	pGrid->UpdateInterface();
}

void CutCardAction :: Execute()
{
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters();
	if (canceled)
	{
		canceled = false;
		return;
	}
	delete_card_from_source_cell(pGrid);
	pGrid->SetClipboard(pCard);
	pGrid->GetOutput()->PrintMessage("The card is cut in the clipboard, please Click on paste icon otherwise the clipboard will empty");
}