#pragma once
#include "Action.h"
#include "CellPosition.h"
class CutCardAction : public Action
{
	bool canceled;
	Card* pCard;
	CellPosition source_position;
public:
	CutCardAction(ApplicationManager* pApp);
	~CutCardAction();

	void ReadActionParameters();
	void Execute();
	void CancelAction();
	void delete_card_from_source_cell(Grid *pGrid); //delete the card which is cut
};

