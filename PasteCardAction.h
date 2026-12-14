#pragma once
#include "Action.h"
#include "CellPosition.h"
class PasteCardAction : public Action
{
	bool canceled;
	CellPosition pos;
	Card* pCard;
public:
	PasteCardAction(ApplicationManager* pApp);
	~PasteCardAction();

	void ReadActionParameters();
	void Execute();
	void CancelAction();
	bool clipboard_empty(Grid* pGrid); //check if the clipboard empty or not
	void paste_card(Grid* pGrid); //do the paste action
};

