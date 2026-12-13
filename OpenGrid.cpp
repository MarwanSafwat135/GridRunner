#include "OpenGrid.h"
#include "Grid.h"
#include "GameObject.h"
#include "Card.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"


#include <fstream>

OpenGrid :: OpenGrid (ApplicationManager *pApp) : Action (pApp)
{
	canceled = false;
	file_name = "";

	 pGrid = pManager->GetGrid();
	 pIn = pGrid->GetInput();
	 pOut = pGrid->GetOutput();
}

OpenGrid :: ~OpenGrid()
{
}


void OpenGrid::ReadActionParameters()
{
	int x, y;

	pOut->PrintMessage("Please Type the file name you want to open...");
	file_name = pIn->GetSrting(pOut);
	while (file_name.length() == 0)
	{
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

bool OpenGrid :: Search_for_file(string name)
{
	ifstream InFile(name + ".txt");

	if (!InFile.is_open())
	{
		return false;
	}

	InFile.close();
	return true;
}


void OpenGrid :: Build_Grid(ifstream& infile)
{
	int number_of_cards;
	int number_of_elevators;
	int card_type;
	int Cell_num;
	GameObject* pGameObj;
	CellPosition pos(1);
	for (int i = 1; i < 100; i++)
	{
		if (pGrid->HasCard(pos) || pGrid->HasElevator(pos))
		{
			pGrid->RemoveObjectFromCell(pos);
		}
		pos.AddCellNum(1);
	}
	pOut->ClearGridArea();

	if (infile.is_open())
	{
		infile >> number_of_elevators;
		for (int i = 0; i < number_of_elevators; i++)
		{

		}

		infile >> number_of_cards;
		for (int i = 0; i < number_of_cards; i++)
		{
			pGameObj = nullptr;
			infile >> card_type;
			infile >> Cell_num;
			CellPosition cardPosition(Cell_num);
			switch (card_type)
			{
			case 1:
				pGameObj = new CardOne(cardPosition);
				pGameObj->Load(infile);
				break;
			case 2:
				pGameObj = new	CardTwo(cardPosition);
				pGameObj->Load(infile);
				break;
			case 3:
				pGameObj = new CardThree(cardPosition);
				pGameObj->Load(infile);
				break;
			case 4:
				pGameObj = new CardFour(cardPosition);
				pGameObj->Load(infile);
				break;
			case 5:
				pGameObj = new CardFive(cardPosition);
				pGameObj->Load(infile);
				break;
			case 6:
				pGameObj = new CardSix(cardPosition);
				pGameObj->Load(infile);
				break;

			}
			if (pGameObj != NULL)
			{
				pGrid->AddObjectToCell(pGameObj);
			}
		}

	}

	pGrid->UpdateInterface();


}


void OpenGrid::Execute()
{
	int x, y;
	ReadActionParameters();
	if (canceled)
	{
		canceled = false;
		return;
	}
	while(!Search_for_file(file_name))
	{
		pOut->PrintMessage("Try to Type again, or cancel the action...");
		pIn->GetPointClicked(x, y);
		if (pIn->IsCancel(x, y)) {
			CancelAction();
			canceled = false;
			return;
		}
		ReadActionParameters();
		if (canceled)
		{
			canceled = false;
			return;
		}
	}

	ifstream infile(file_name + ".txt");
	Build_Grid(infile);
	infile.close();
}

void OpenGrid::CancelAction()
{
	Action::CancelAction();
	canceled = true;
}