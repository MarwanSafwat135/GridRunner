#pragma once
#include "Action.h"
#include <fstream>

class OpenGrid :public Action
{
	string file_name;
	Grid* pGrid;
	Input* pIn;
	Output* pOut;
	bool canceled;
public:
	OpenGrid(ApplicationManager* pApp);
	~OpenGrid();

	void Execute();
	void ReadActionParameters();
	bool Search_for_file(string name); //check if the file name exist or not
	void Build_Grid(ifstream &infile);					//Clear the previous grid and build the new one
	void CancelAction();

};

