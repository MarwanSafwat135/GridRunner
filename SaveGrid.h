#pragma once
#include "Action.h"
class SaveGrid : public Action
{

	string file_name;
	bool canceled;
public:
	SaveGrid(ApplicationManager *pApp);
	~SaveGrid();

	void ReadActionParameters();

	void Execute();

	void CancelAction();

	


};

