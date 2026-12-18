#pragma once
#include "Action.h"
#include "CellPosition.h"
class CopyCardAction : public Action
{
	bool canceled;
	Card* pCard;
public:
	CopyCardAction(ApplicationManager* pApp);
	~CopyCardAction();

	void ReadActionParameters();
	void Execute();
	void CancelAction();
};

