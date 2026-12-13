#include "NewGame.h"
#include "CellPosition.h"
#include "Grid.h"
#include "Player.h"

NewGame::NewGame(ApplicationManager* pApp) : Action(pApp) {

}

NewGame :: ~NewGame()
{
}

void NewGame::ReadActionParameters()
{
}

void NewGame::Execute() {
	Grid* pGrid = pManager->GetGrid();
	Player* pPlayer;
	
	for (int i = 0; i < MaxPlayerCount; i++) {

		pPlayer = pGrid->GetCurrentPlayer();
		pPlayer->set_data_default();
		CellPosition Start(1);
		pGrid->UpdatePlayerCell(pPlayer, Start);
		pGrid->AdvanceCurrentPlayer();
	}

	while (true){
		if (pGrid->GetCurrentPlayer()->GetPlayernum() == 0) break;
		pGrid->AdvanceCurrentPlayer();
	}
	pGrid->SetEndGame(false);
	 pGrid->UpdateInterface();
}