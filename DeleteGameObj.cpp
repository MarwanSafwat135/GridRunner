#include "DeleteGameObj.h"
#include "Grid.h"
#include "Elevator.h"

DeleteGameObj :: DeleteGameObj(ApplicationManager *pApp) : Action(pApp)
{
	canceled = false;
	pGrid = pManager->GetGrid();
	pOut = pGrid->GetOutput();
	pIn = pGrid->GetInput();
}

DeleteGameObj :: ~DeleteGameObj()
{
}




void DeleteGameObj :: ReadActionParameters()
{
	pOut->PrintMessage("Click on the cell where you want to delete the object from...");
	bool valid = false;
	while (!valid)
	{
		int x = -1; int y = -1;
		pIn->GetPointClicked(x, y);
		if (pIn->IsCancel(x, y))
		{
			Action :: CancelAction();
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


void DeleteGameObj::delete_card(CellPosition pos)
{
	if (pGrid->HasCard(pos))
	{
		pGrid->RemoveObjectFromCell(pos);
	}
	else return;
}

void DeleteGameObj::delete_elevator(CellPosition pos)
{
	Elevator* e1 = pGrid->HasElevator(pos);
	if (e1 == nullptr)
		return;

	int count = e1->getActualNumofConnectedElevators();
	const Cell* const* targets = e1->getTargetElevatorsCells();

	for (int i = 0; i < count; i++)
	{
		if (targets[i] != nullptr)
		{
			pGrid->RemoveObjectFromCell(targets[i]->GetCellPosition());
		}
	}

	pGrid->RemoveObjectFromCell(pos);
}


void DeleteGameObj :: Execute()
{
	ReadActionParameters();
	if (canceled) {
		canceled = false;
		pOut->ClearStatusBar();
		return;
	}
	delete_card(position);
	delete_elevator(position);
	pGrid->UpdateInterface();
	pOut->ClearStatusBar();

}