#pragma once

#include "Action.h"

class EditCardAction : public Action
{
	CellPosition cardPosition; 

public:
	EditCardAction(ApplicationManager* pApp);

	virtual void ReadActionParameters() override;
	virtual void Execute() override;
	virtual void CancelAction() override;
	virtual ~EditCardAction();
};