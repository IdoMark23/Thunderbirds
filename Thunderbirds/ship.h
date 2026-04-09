#ifndef __SHIP__
#define __SHIP__
#include "point.h"
#include "gameConfig.h"

class Ship
{
private:
	Point body[2][2];
	GameConfig::eGameObj type = GameConfig::eGameObj::BIGSHIP;
	GameConfig::eKeys size = GameConfig::eKeys::BIGSHIP;
	bool in_exit = false;

public:
	void init(int x, int y, GameConfig::eGameObj wanted_type);
	void move(GameConfig::eKeys direction);
	void clear();
	void setWin(bool is_win) { in_exit = true; };
	bool getWinCon() { return in_exit; };
	GameConfig::eGameObj getType() { return type; };
	GameConfig::eKeys getSize() { return size; };
	Point& getPoint(int i, int j) { return body[i][j]; };
};
#endif
