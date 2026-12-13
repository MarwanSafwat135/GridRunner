#pragma once
#include "Action.h"
class DeleteGameObj : public Action
{
	CellPosition position;
	bool canceled;
public:
	DeleteGameObj(ApplicationManager* pApp); //A constructor

	void ReadActionParameters();

	void Execute();

	//void CancelAction();

	~DeleteGameObj();



};

