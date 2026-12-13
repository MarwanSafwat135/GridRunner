#include "Action.h"
#include "Grid.h"

Action::Action(ApplicationManager* pApp) : pManager(pApp)
{
	// The constructor initializes the ApplicationManager pointer data member
}

void Action::CancelAction()
{
	pManager->GetGrid()->GetOutput()->ClearStatusBar();
}

Action::~Action()
{
}