#ifndef __BLOCK__
#define __BLOCK__
#include "point.h"
#include "gameConfig.h"


class Block
{
	Point body[3][1];
	GameConfig::eGameObj type;

public:
	void init(int x, int y, GameConfig::eGameObj wanted_type);
	void move(GameConfig::eKeys direction);
	GameConfig::eGameObj getType() { return type; };
	Point& getPoint(int i, int j) { return body[i][j]; };
	void setType(GameConfig::eGameObj wanted_type) { type = wanted_type; };

};

#endif
