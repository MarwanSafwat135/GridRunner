#include "PasteCardAction.h"
#include "Grid.h"
#include "Card.h"

PasteCardAction::PasteCardAction(ApplicationManager* pApp) : Action(pApp)
{
	canceled = false;
	pCard = nullptr;
}

PasteCardAction :: ~PasteCardAction()
{
}

void PasteCardAction::CancelAction()
{
	canceled = true;
	Action::CancelAction();
}

bool PasteCardAction::clipboard_empty(Grid* pGrid)
{
	if (pGrid->GetClipboard())
	{
		return false;
	}
	else
	{
		CancelAction();
		pGrid->PrintErrorMessage("Clipboard is empty! Click to continue...");
		return true;
	}
}

void PasteCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Click on the destination cell");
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
		if (p.IsValidCell() && cellnumber != 1 && cellnumber != 99 && !(pGrid->HasCard(p)) && !(pGrid->HasElevator(p)))
		{
			pos = p;
			valid = true;
		}
		else
		{
			pOut->PrintMessage("Invalid cell! Click on a valid cell (not 1 or 99), or click Cancel...");

		}


	}
	pOut->ClearStatusBar();
}

void PasteCardAction::paste_card(Grid* pGrid)
{
	pCard = pGrid->GetClipboard();
	pCard->SetPosition(pos);
	pGrid->AddObjectToCell(pCard);
	pGrid->SetClipboard(nullptr);
}

void PasteCardAction :: Execute()
{
	Grid* pGrid = pManager->GetGrid();
	if (!clipboard_empty(pGrid))
	{
		ReadActionParameters();
		if (canceled)
		{
			canceled = false;
			pGrid->AddObjectToCell(pGrid->GetClipboard());
			pGrid->SetClipboard(nullptr);
			pGrid->UpdateInterface();
			pGrid->PrintErrorMessage("You canceled the PASTE action, Clipboard is empty, click to continue....");
			return;
		}
		paste_card(pGrid);
		pGrid->UpdateInterface();
	}

}