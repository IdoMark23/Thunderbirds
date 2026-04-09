#include "gameConfig.h"

class GameHandler {

	int clock;
	int lives;
	int counter;
	GameConfig::eGameObj activeShip;

public:
	void setClock(int time) { this->clock = time; };
	void setCounter(int counter) { this->counter = counter; };
	void setLives(int lives) { this->lives = lives; };
	void setActiveShip(GameConfig::eGameObj activeShip) { this->activeShip = activeShip; };

	int getClock() { return this->clock; };
	int getCounter() { return this->counter; };
	int getLives() { return this->lives; };

	void printClock();
	void printLives();
	void printActiveShip();

	void init(int lives);
	void initClock() { this->clock = GameConfig::GAME_TIME; };
	void initCounter() { this->counter = 0; };
	void printGameData();
};