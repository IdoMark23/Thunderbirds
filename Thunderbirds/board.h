#ifndef __BOARD__
#define __BOARD__

#include "Point.h"
#include "ship.h"
#include "block.h"


class Board {

	Point board[GameConfig::GAME_HEIGHT+1][GameConfig::GAME_WIDTH+1];
	GameConfig::eKeys direction = GameConfig::eKeys::BIGSHIP;

	void Draw_Frame();
	void Draw_Vertical_Type(int wall_x, int wall_y_start, int wall_y_end, GameConfig::eGameObj type);
	void Draw_Line_Type(int floor_x_start, int floor_x_end, int floor_y, GameConfig::eGameObj type);
	void Draw_Pit(int left_wall_X, int right_wall_x, int pit_y_start);
	void Draw_Portal(int portal_start, int portal_end, int portal_y);
	void Draw_Exit(int exit_start, int exit_end, int exit_y);

	bool checkIfLegalMove(Ship& ship, int x1, int y1, int x2, int y2, GameConfig::eKeys direction, bool& block_need_to_move, int& block_index, bool& portal_move);
	bool checkIfLegalMove(Ship& ship, int x1, int y1, GameConfig::eKeys direction, bool& block_need_to_move, int& block_index, bool& portal_move);
	bool checkIfShipMoveBlock(Ship& ship, GameConfig::eKeys direction, GameConfig::eGameObj object1, GameConfig::eGameObj object2, int& block_index);

	bool checkIfLegalMove(Block& block, int y1, int y2, int y3, GameConfig::eKeys direction);
	bool checkIfLegalMove(Block& block, int y1, int y2, GameConfig::eKeys direction);

public:
	void init();

	void Update_Board_Matrix(Point& p);
	void Update_Board_Matrix(Block& block);
	void Update_Board_Matrix(Ship& ship);
	void Update_Board_Matrix(Ship& ship, GameConfig::eGameObj type);
	void Update_Board_Matrix(Block& block, GameConfig::eGameObj type);

	void Draw_Board();
	void drawCurrentBoard();

	GameConfig::eKeys getDirection() { return direction; };
	void setDirection(GameConfig::eKeys dir) { this->direction = dir;};
	//for ships
	bool isShipCanMove(Ship& ship, bool& block_need_to_move, int& block_index, bool& ship_in_exit);
	
	//for blocks
	bool isBlockCanMove(Block& block);
	void fallingBlock(Block& block);

};
#endif