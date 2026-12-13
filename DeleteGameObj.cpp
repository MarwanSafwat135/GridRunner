#include "DeleteGameObj.h"
#include "Grid.h"

DeleteGameObj :: DeleteGameObj(ApplicationManager *pApp) : Action(pApp)
{
	canceled = false;
}

DeleteGameObj :: ~DeleteGameObj()
{
}


//void DeleteGameObj :: CancelAction()
//{
//	Grid* pGrid = pManager->GetGrid();
//	Output* pOut = pGrid->GetOutput();
//	pOut->ClearStatusBar();
//}


void DeleteGameObj :: ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Click on the cell where you want to delete the object from...");
	bool valid = false;
	while (!valid)
	{
		int x = -1; int y = -1;
		pIn->GetPointClicked(x, y);
		if (pIn->IsCancel(x, y))
		{
			CancelAction();
			canceled = true;
			return;
		}
		CellPosition p(x,y);
		if (p.IsValidCell() && ((pGrid->HasCard(p)) || (pGrid->HasElevator(p))))
		{
			position = p;
			valid = true;
		}
		else
		{
			pOut->PrintMessage("No Card or Elevator is here, Click on a cell that has Game Object, or click Cancel...");

		}


	}
}

void DeleteGameObj :: Execute()
{
	Grid* pGrid = pManager->GetGrid();

	ReadActionParameters();
	if (canceled) {
		canceled = false;
		return;
	}
	pGrid->RemoveObjectFromCell(position);
	pGrid->UpdateInterface();

}