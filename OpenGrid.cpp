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
#include "CardSeven.h"
#include "CardEight.h"
#include "CardNine.h"
#include "CardTen.h"
#include "CardEleven.h"
#include "CardTwelve.h"
#include "CardThirteen.h"
#include "Elevator.h"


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
	CardEleven::ResetLoadFlag();
	CardTwelve::ResetLoadFlag();
	CardThirteen::ResetLoadFlag();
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
		if (number_of_elevators > 0)
		{
			// Temporary dynamic arrays to store created elevators and their connection data
			Elevator** elevators = new Elevator * [number_of_elevators];
			Cell** elevCells = new Cell * [number_of_elevators];
			int* elevCellNums = new int[number_of_elevators];
			int* numConnected = new int[number_of_elevators];
			int** targets = new int* [number_of_elevators];

			// Read all elevators from file, create them, and add them to the grid first
			for (int i = 0; i < number_of_elevators; i++)
			{
				infile >> Cell_num >> numConnected[i];
				elevCellNums[i] = Cell_num;

				// Read the cell numbers of all target elevators connected to this elevator
				targets[i] = new int[numConnected[i]];
				for (int j = 0; j < numConnected[i]; j++)
				{
					infile >> targets[i][j];
				}

				// Create the elevator object and place it in its cell on the grid
				CellPosition elevPosition(Cell_num);
				elevators[i] = new Elevator(elevPosition);
				elevCells[i] = pGrid->AddObjectToCell(elevators[i]);
			}

			// Link each elevator to its connected target elevator cells
			for (int i = 0; i < number_of_elevators; i++)
			{
				for (int j = 0; j < numConnected[i]; j++)
				{
					// Find the cell pointer matching each target cell number
					for (int k = 0; k < number_of_elevators; k++)
					{
						if (elevCellNums[k] == targets[i][j])
						{
							elevators[i]->AddTargetElevatorCell(elevCells[k]);
							break;
						}
					}
				}
			}

			// Deallocate all temporary dynamic arrays to prevent memory leaks
			for (int i = 0; i < number_of_elevators; i++)
			{
				delete[] targets[i];
			}
			delete[] targets;
			delete[] numConnected;
			delete[] elevCellNums;
			delete[] elevCells;
			delete[] elevators;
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
			case 7:
				pGameObj = new CardSeven(cardPosition);
				pGameObj->Load(infile);
				break;
			case 8:
				pGameObj = new CardEight(cardPosition);
				pGameObj->Load(infile);
				break;
			case 9:
				pGameObj = new CardNine(cardPosition);
				pGameObj->Load(infile);
				break;
			case 10:
				pGameObj = new CardTen(cardPosition);
				pGameObj->Load(infile);
				break;
			case 11:
				pGameObj = new CardEleven(cardPosition);
				pGameObj->Load(infile);
				break;
			case 12:
				pGameObj = new CardTwelve(cardPosition);
				pGameObj->Load(infile);
				break;
			case 13:
				pGameObj = new CardThirteen(cardPosition);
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