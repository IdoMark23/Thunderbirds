#ifndef __GAME__
#define __GAME__

#include "board.h"
#include "ship.h"
#include "block.h"
#include "gameHandler.h"

class Game
{
	int currShip = 0;
	int currBlock = 0;
	Board board;
	Ship shipArr[2];
	Block block[4];
	GameHandler gameHandler;

	char keyPressed = (char)GameConfig::eKeys::BIGSHIP;

	void showInstructionKeys();
	void changeShipCheck(char keyPressed);
	void blockInit();
	void shipInit();
	bool clockAndLivesHandler();
	bool isKeyPressedValid(char c);
	void pauseScreen(bool isOn);
	void drawFrame(int minX, int minY, int width, int height);
	void clearArea(int minX, int minY, int width, int height);
	void gamePrompt(int x, int y, int width, int height,const char* c1,const char* c2,const char* c3);
	void gameInit(int lives = GameConfig::GAME_LIVES);
	void runGame();
	void runMoves();
	bool checkForWin();
	void printWinMassege();
	void printLossMassege();
	void setKeyPressed(char keyPressed) { this->keyPressed = keyPressed; };
	char getKeyPressed() { return this->keyPressed; };
	bool pauseHandler();

public:
	bool gameMenu();
	void startNewGame();
};

#endif
