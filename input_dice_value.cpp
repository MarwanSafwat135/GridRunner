#include "input_dice_value.h"
#include"RollDiceAction.h"
#include "Grid.h"
#include"Input.h"
#include"Output.h"
#include "Player.h"
input_dice_value::input_dice_value(ApplicationManager* pApp) : Action(pApp){}

void input_dice_value::ReadActionParameters()
{
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("insert a value from 1 to 6");
	bool valid = false;
	while (!valid) {
		int p = pIn->GetInteger(pOut);

		if (p <= 6 && p >= 1) {
			input_dice=p;
			pOut->ClearStatusBar();
			valid = true;
		}
		else
			pGrid->PrintErrorMessage("Please enter other valid number");
	}
}
void input_dice_value::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	Player* pPlayer = pGrid->GetCurrentPlayer();
	if (pGrid->GetEndGame() && pPlayer->GetPlayernum() == 0) {
		pGrid->Win();
		return;
	}

	ReadActionParameters();

	if (pPlayer->GetWallet() >= 5 * input_dice) {
		pPlayer->SetWallet(pPlayer->GetWallet() - 5 * input_dice);
		pPlayer->Move(pGrid, input_dice);
		pGrid->AdvanceCurrentPlayer();

		if (pGrid->GetEndGame()) {
			pGrid->Win();
			return;
		}

	}
	else {
		pOut->PrintMessage("you do not have enough coins to perform the action. Click to continue");
		int x, y;
		pIn->GetPointClicked(x, y);
		pOut->ClearStatusBar();

		RollDiceAction rollAction(pManager);
		rollAction.Execute();
		return; 
	}
}
input_dice_value::~input_dice_value()
{
}
