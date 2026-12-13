#pragma once
#include "Action.h"
class NewGame : public Action
{
public:
	NewGame(ApplicationManager* pApp); //A constructor

	void Execute();

	void ReadActionParameters();

	~NewGame(); //Destructor

};

