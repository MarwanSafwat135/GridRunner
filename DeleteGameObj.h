#pragma once
#include "Action.h"
class DeleteGameObj : public Action
{
	CellPosition position;
	Input* pIn;
	Output* pOut;
	Grid* pGrid;
	bool canceled;
public:
	DeleteGameObj(ApplicationManager* pApp); //A constructor

	void ReadActionParameters();

	void delete_card(CellPosition pos);
	void delete_elevator(CellPosition pos);

	void Execute();

	~DeleteGameObj();



};

