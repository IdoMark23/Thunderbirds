#include <iostream>
#include"gameHandler.h"
#include "gameConfig.h"
#include "point.h"
#include "general.h"
using namespace std;


void GameHandler::init(int lives) {

	setClock(GameConfig::GAME_TIME);
	setLives(lives);
	setActiveShip(GameConfig::eGameObj::BIGSHIP);
	initCounter();
}

void GameHandler::printGameData() {
	int x = GameConfig::MIN_X, y = GameConfig::GAME_HEIGHT + GameConfig::MIN_Y + 2;
	for (int i = 0; i <= GameConfig::GAME_WIDTH; i++) 
	{
		for (int j = 0; j <= GameConfig::GAME_DATA_HEIGHT; j++) {
			if (j == 0 || j == GameConfig::GAME_DATA_HEIGHT) {
				Point p;
				p.init(i + x, j + y, GameConfig::eGameObj::FLOOR);
				/*gotoxy(i + x, j + y);*/
				p.draw();
			}
			else if(i == 0 || i == GameConfig::GAME_WIDTH) {
				Point p;
				p.init(i + x, j + y, GameConfig::eGameObj::WALL);
				/*gotoxy(i + x, j + y);*/
				p.draw();
			}
		}
	}
	gotoxy(1 + x, 1 + y);
	cout << "remaining lives:";
	printLives();

	gotoxy(1 + x, 2 + y);
	cout << "Time left for this screen: ";
	printClock();

	gotoxy(1 + x, 3 + y);
	cout << "active ship:";
	printActiveShip();
}

void GameHandler::printClock() {
	int x = GameConfig::MIN_X + 27, y = GameConfig::GAME_HEIGHT + GameConfig::MIN_Y + 4;
	gotoxy (x, y);
	cout << (clock / 60) << ":" << (clock%60);
	cout << " ";
};

void GameHandler::printLives() {
	int x = GameConfig::MIN_X + 17, y = GameConfig::GAME_HEIGHT + GameConfig::MIN_Y + 3;
	gotoxy( x, y);
	for (int i = 0; i < GameConfig::GAME_LIVES; i++) {
		if (i < lives) {
			cout << "*";
		}
		else {
			cout << " ";
		}
	}
};

void GameHandler::printActiveShip() {
	int x = GameConfig::MIN_X + 13, y = GameConfig::GAME_HEIGHT + GameConfig::MIN_Y + 5;
	gotoxy(x, y);
	if (activeShip == GameConfig::eGameObj::BIGSHIP) {
		cout << " Big Ship  ";
	}
	else {
		cout << " Small Ship";
	}
};
