#include "SaveGrid.h"
#include "Grid.h"
#include "CellPosition.h"
#include "GameObject.h"
#include <fstream>
#include "CardEleven.h"
#include "CardTwelve.h"
#include "CardThirteen.h"


SaveGrid::SaveGrid(ApplicationManager * pApp) : Action(pApp)
{
	this->canceled = false;
	this->file_name = "";
}

SaveGrid :: ~SaveGrid()
{
}

void SaveGrid :: ReadActionParameters()
{
	int x, y;
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();


	pOut->PrintMessage("Please Enter the name of the file...");
	file_name = pIn->GetSrting(pOut);
	while (file_name.length() == 0) {
		pOut->PrintMessage("Please enter a valid name for the file, or click Cancel...");
		pIn->GetPointClicked(x, y);
		if (pIn->IsCancel(x, y)) {
			CancelAction();
			return;
		}
		pOut->PrintMessage("Please Enter the file name");
		file_name = pIn->GetSrting(pOut);


	}

	pOut->ClearStatusBar();
}




void SaveGrid::Execute()
{
	int countElevators = 0;
	int countCards = 0;
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters();

	if (canceled)
	{
		canceled = false;
		return;
	}
	countCards = pGrid->number_of_game_obj(CARD);
	countElevators = pGrid->number_of_game_obj(ELEVATOR);
	ofstream OutFile(file_name+".txt");
	if (!OutFile.is_open())
	{
		pGrid->PrintErrorMessage("Could not open file for saving...");
		return;
	}
	CardEleven::ResetSaveFlag();
	CardTwelve::ResetSaveFlag();
	CardThirteen::ResetSaveFlag();

	OutFile << countElevators << endl;
	
	pGrid->SaveAll(OutFile, ELEVATOR);

	OutFile << countCards << endl;
	pGrid->SaveAll(OutFile, CARD);

	

	OutFile.close();
	
}

void SaveGrid::CancelAction()
{
	Action::CancelAction();
	canceled = true;
}