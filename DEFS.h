#ifndef DEFS_H
#define DEFS_H

#include "CMUgraphicsLib\CMUgraphics.h"

// Global constants and action definitions for GridRunners Phase 1
//TODO
enum ActionType // Supported user actions
{
	// [1] Actions of Design Mode
	ADD_ELEVATOR,	// Add Elevator Action (replaces Ladder)
	ADD_CARD,		// Add Program Card Action (Cards 1 - 13)
	EXIT,			// Exit Application
	TO_PLAY_MODE,	// Switch to Mainframe Play Mode
	COPY_CARD,
	CUT_CARD,
	PASTE_CARD,
	EDIT_CARD,
	DELETE_GAME_OBJECT,
	SAVE_GRID,
	OPEN_GRID,
	INPUT_DICE_VALUE,
	NEW_GAME,
	CANCEL,
	// [2] Actions of Play Mode
	ROLL_DICE,		// Roll Execution Dice
	TO_DESIGN_MODE,	// Switch back to Design Mode


	// [3] Navigation / Click Areas
	EMPTY,			// Toolbar empty space
	GRID_AREA,		// Mainframe Grid Click Area
	STATUS 			// Status Bar Click Area
};

enum ObjectType //supported object type
{
	ELEVATOR,
	CARD
};

#endif
