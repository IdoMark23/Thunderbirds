#include "game.h"
#include <conio.h> 
#include <iostream>
#include <process.h> // for system
#include <Windows.h> 
#include "boardConfig.h"
#include "general.h"

using namespace std;


void Game::gameInit(int lives) {
	board.init();
	blockInit();
	shipInit();
	board.Draw_Board();
	gameHandler.init(lives);
	gameHandler.printGameData();
	setKeyPressed('b');
}

void Game::runGame()
{
	bool firstKeyPressed = false;
	char c;
	while (true)
	{
		if (_kbhit())
		{
			c = tolower(_getch());
			if (isKeyPressedValid(c)) {
				setKeyPressed(c);
				if (getKeyPressed() == (char)GameConfig::eKeys::ESC) {
					if (!pauseHandler()) return;
					board.setDirection(GameConfig::eKeys::STOP);
					continue;
				}
				changeShipCheck(getKeyPressed());
				board.setDirection((GameConfig::eKeys)getKeyPressed());
				firstKeyPressed = true;
				
			}
		}

		runMoves();
		if (checkForWin())
		{
			printWinMassege();
			gotoxy(0, 30);
			return;
		}

		Sleep(500);
		// clock start wait for the player to make a move and press a key
		if (firstKeyPressed) {
			if (clockAndLivesHandler()) {
				firstKeyPressed = false;
			}
		}
	}
}

void Game::changeShipCheck(char keyPressed) {

	if (keyPressed == (char)GameConfig::eKeys::BIGSHIP) {
		if ((shipArr[currShip].getSize() == GameConfig::eKeys::SMALLSHIP)&&(!shipArr[0].getWinCon()))
		{
			currShip = 0;
			gameHandler.setActiveShip(GameConfig::eGameObj::BIGSHIP);
			gameHandler.printActiveShip();
		}
	}

	if(keyPressed == (char)GameConfig::eKeys::SMALLSHIP) {
		if ((shipArr[currShip].getSize() == GameConfig::eKeys::BIGSHIP)&&(!shipArr[1].getWinCon())) {
			currShip = 1;
			gameHandler.setActiveShip(GameConfig::eGameObj::SMALLSHIP);
			gameHandler.printActiveShip();
		}
	}
}

void Game::blockInit() {

	block[0].init(BoardConfig::SMALL_BLOCK1_X, BoardConfig::SMALL_BLOCK1_Y, GameConfig::eGameObj::SMALLBLOCK_1);
	board.Update_Board_Matrix(block[0]);
	block[1].init(BoardConfig::SMALL_BLOCK2_X, BoardConfig::SMALL_BLOCK2_Y, GameConfig::eGameObj::SMALLBLOCK_2);
	board.Update_Board_Matrix(block[1]);
	block[2].init(BoardConfig::BIG_BLOCK1_X, BoardConfig::BIG_BLOCK1_Y, GameConfig::eGameObj::BIGBLOCK_1);
	board.Update_Board_Matrix(block[2]);
	block[3].init(BoardConfig::BIG_BLOCK2_X, BoardConfig::BIG_BLOCK2_Y, GameConfig::eGameObj::BIGBLOCK_2);
	board.Update_Board_Matrix(block[3]);
	this->currBlock = 0;
};
void Game::shipInit() {
	shipArr[0].init(BoardConfig::BIG_SHIP_X, BoardConfig::BIG_SHIP_Y, GameConfig::eGameObj::BIGSHIP);
	board.Update_Board_Matrix(shipArr[0]);
	shipArr[1].init(BoardConfig::SMALL_SHIP_X, BoardConfig::SMALL_SHIP_Y, GameConfig::eGameObj::SMALLSHIP);
	board.Update_Board_Matrix(shipArr[1]);

	this->currShip = 0;
};

void Game::runMoves()
{
	bool block_need_to_move = false;
	bool ship_in_exit = false;
	if (board.isShipCanMove(shipArr[currShip], block_need_to_move,currBlock, ship_in_exit))
	{
		if (block_need_to_move)
		{
			if (board.isBlockCanMove(block[this->currBlock]))
			{
				board.Update_Board_Matrix(block[currBlock], GameConfig::eGameObj::EMPTY);
				block[currBlock].move(board.getDirection());
				board.Update_Board_Matrix(block[currBlock]);

				board.fallingBlock(block[currBlock]);

				board.Update_Board_Matrix(shipArr[currShip], GameConfig::eGameObj::EMPTY);
				shipArr[currShip].move(board.getDirection());
				board.Update_Board_Matrix(shipArr[currShip]);
			}
		}
		else if (ship_in_exit)
		{
			shipArr[currShip].setWin(ship_in_exit);
			board.Update_Board_Matrix(shipArr[currShip], GameConfig::eGameObj::EMPTY);
			shipArr[currShip].clear();
			currShip = (currShip + 1) % 2;
			gameHandler.setActiveShip(shipArr[currShip].getType());
			gameHandler.printActiveShip();
			board.setDirection(GameConfig::eKeys::STOP);
		}
		else
		{
			board.Update_Board_Matrix(shipArr[currShip], GameConfig::eGameObj::EMPTY);
			shipArr[currShip].move(board.getDirection());
			board.Update_Board_Matrix(shipArr[currShip]);
		}
	}
}
bool Game::checkForWin() 
{
	if ((shipArr[0].getWinCon())&&(shipArr[1].getWinCon()))
	{
		return true;
	}
	return false;
}
void Game::printWinMassege()
{
	int x = GameConfig::PROMPT_X, y = GameConfig::PROMPT_Y, width = GameConfig::PROMPT_WIDTH, height = GameConfig::PROMPT_HEIGHT;
	clearArea(0, 0, 130, 30);
	drawFrame(x, y, width, height);
	gotoxy(x + 11, y + 3);
	cout << "You win!";
	gotoxy(x + 2, y + 4);
	cout << "Both ships reached the exit!";
}
void Game::printLossMassege()
{
	int x = GameConfig::PROMPT_X, y = GameConfig::PROMPT_Y, width = GameConfig::PROMPT_WIDTH, height = GameConfig::PROMPT_HEIGHT;
	clearArea(0, 0, 130, 30);
	drawFrame(x, y, width, height);
	gotoxy(x + 11, y + 3);
	cout << "You lost!";
}
bool Game::clockAndLivesHandler() {

	gameHandler.setCounter(gameHandler.getCounter() + 1);
	if (gameHandler.getClock() == 0) {
		gameHandler.setLives(gameHandler.getLives() - 1);
		board.setDirection(GameConfig::eKeys::BIGSHIP);
		if (gameHandler.getLives() <= 0) {
			printLossMassege();
			Sleep(1500);
			gameMenu();
		}
		else {
			gameInit(gameHandler.getLives());
		}
		return true;
	}
	else if (gameHandler.getCounter() % 2 == 0) {
		gameHandler.setClock(gameHandler.getClock() - 1);
		gameHandler.printClock();
	}
	return false;
};

bool Game::isKeyPressedValid(char c) {
	for (auto key : GameConfig::eKeysValueArr) {
		if ((char)key == c) {
			return true;
		}
	}
	return false;

}
bool Game::pauseHandler() {
	pauseScreen(true);
	char c;
	while (true)
	{
		if (_kbhit())
		{
			c = _getch();
			switch (c) {
			case (char)GameConfig::eKeys::EXIT:
				clearArea(GameConfig::MIN_X, GameConfig::MIN_Y, GameConfig::GAME_WIDTH, GameConfig::GAME_HEIGHT + GameConfig::PROMPT_HEIGHT);
				return false;
			case (char)GameConfig::eKeys::ESC:
				pauseScreen(false);
				return true;
			}
		}
		Sleep(500);
	}
}

void Game::pauseScreen(bool isOn) {
	int x = GameConfig::MIN_X + (GameConfig::GAME_WIDTH/4), y = GameConfig::MIN_Y + (GameConfig::GAME_HEIGHT/4) + 1;
	int width = GameConfig::GAME_WIDTH / 2, height = GameConfig::GAME_HEIGHT / 2;
	const char* c1 = "Game paused,";
	const char* c2 = "press ESC again to continue";
	const char* c3 = "or press (9) to Exit";

	clearArea(x, y, width, height);
	if (isOn) {
		gamePrompt(x, y, width, height, c1, c2, c3);
	}else {
		board.drawCurrentBoard();
	}
}

void Game::drawFrame(int minX, int minY, int width, int height ) {

	for (int i = 0; i <= width; i++)
	{
		for (int j = 0; j <= height; j++) {
			if (j == 0 || j == height) {
				Point p;
				p.init(i + minX, j + minY, GameConfig::eGameObj::FLOOR);
				p.draw();
			}
			else if (i == 0 || i == width) {
				Point p;
				p.init(i + minX, j + minY, GameConfig::eGameObj::WALL);
				p.draw();
			}
		}
	}
}

void Game::clearArea(int minX, int minY, int width, int height) {
	
	for (int i = 0; i <= width; i++)
	{
		for (int j = 0; j <= height; j++) {
				gotoxy(i + minX, j + minY);
				cout << " ";
		}
	}
	
}

bool Game::gameMenu() {

	int x = GameConfig::PROMPT_X, y = GameConfig::PROMPT_Y, width = GameConfig::PROMPT_WIDTH, height = GameConfig::PROMPT_HEIGHT;
	 const char* c1 = "(1) Start a new game";
	 const char* c2 = "(8) instructions and keys";
	 const char* c3 = "(9) EXIT";

	clearArea(x, y, width, height);
	gamePrompt(x, y, width, height,c1,c2,c3  );

	char c;
	while (true)
	{
		if (_kbhit())
		{
			c = _getch();
			switch (c) {
			case (char)GameConfig::eKeys::START_GAME:
				return true;
			case (char)GameConfig::eKeys::INSTRUCTIONS_KEYS:
				clearArea(x, y, width, height);		
				showInstructionKeys();
				while (true) 
				{
					c = _getch();
					if (c == (char)GameConfig::eKeys::ESC) break;
				}
				clearArea(0, 0, 130, 30);
				gamePrompt(x, y, width, height, c1, c2, c3);
				break;
			case (char)GameConfig::eKeys::EXIT:
				return false;
			}
		}
		Sleep(500);
	}
}
void Game::showInstructionKeys() {

	int x = 2, y = 1;
	gotoxy(x, y);
	cout << "Keys: ";
	y += 2;
	gotoxy(x, y++);
	cout << "| LEFT:  | a | OR | A |";
	gotoxy(x, y++);
	cout << "| RIGHT: | d | OR | D |";
	gotoxy(x, y++);
	cout << "| UP:    | w | OR | W |";
	gotoxy(x, y++);
	cout << "| DOWN:  | x | OR | X |";
	gotoxy(x, y++);
	cout << "| PAUSE: |     ESC    |";
	gotoxy(x, y++);
	cout << "| Switched to the Big Ship:  | b | OR | B | (if you already with Big ship, just STOP the movement of this ship)";
	gotoxy(x, y++);
	cout << "| Switched to the Small Ship: | s | OR | S | (if you already with Big ship, just STOP the movement of this ship)";
	y += 2;
	gotoxy(x, y++);
	cout << "instruction: ";
	y += 1;
	gotoxy(x, y++);
	cout << "The game is simple the goal is the move the ship inside the map and get to the exit before the time ends.";
	gotoxy(x, y++);
	cout << "you can only move one ship at a time, the ships can move blocks only suited for their size.";
	gotoxy(x, y++);
	cout << "you have 3 lives, if the time runs out or a block that you cant carry falls on you, you will lose a life";
	gotoxy(x, y++);
	cout << "lose 3 life and its game over.";
	gotoxy(x, y++);
	cout << "you can use the portal in the map symbolise with  P .";
	gotoxy(x, y+=4);
	cout << "press esc to back";
}
void Game::startNewGame() {
	gameInit();
	runGame();
}
void Game::gamePrompt(int x, int y, int width, int height,const char* c1,const char* c2,const char* c3) {
	drawFrame(x, y, width, height);
	x += 2;
	y += 2;
	gotoxy(x, y);
	cout << c1;
	y += 2;
	gotoxy(x, y);
	cout << c2;
	y += 2;
	gotoxy(x, y);
	cout << c3;
}


