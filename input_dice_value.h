#pragma once
#include"Action.h"
class input_dice_value : public Action
{
	int input_dice;
public:
	input_dice_value(ApplicationManager* pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~input_dice_value();
};

