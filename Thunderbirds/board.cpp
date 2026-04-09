#include "board.h"
#include "gameConfig.h"
#include "boardConfig.h"
#include "general.h"
#include <iostream>
#include "Point.h"
#include "block.h"
#include <Windows.h> 
using namespace std;

//update board data methods for point/block/ship:
void Board::Update_Board_Matrix(Point& p)
{
	board[(p.getY() - GameConfig::MIN_Y)][(p.getX() - GameConfig::MIN_X)] = p;
}
void Board::Update_Board_Matrix(Block& block)
{
	if ((block.getType() == GameConfig::eGameObj::BIGBLOCK_1)|| (block.getType() == GameConfig::eGameObj::BIGBLOCK_2))
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				Update_Board_Matrix(block.getPoint(i, j));
			}
		}
	}
	else //small block
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				Update_Board_Matrix(block.getPoint(i, j));
			}
		}
	}
}
void Board::Update_Board_Matrix(Ship& ship)
{
	if (ship.getType() == GameConfig::eGameObj::BIGSHIP)
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				Update_Board_Matrix(ship.getPoint(i, j));
			}
		}
	}
	else //small ship
	{
		for (int i = 0; i < 2; i++)
		{
			Update_Board_Matrix(ship.getPoint(0, i));
		}
	}
}
//this two update the ship\block space with wanted type, usally empty(using it cause we want to move the block\ship) 
void Board::Update_Board_Matrix(Ship& ship, GameConfig::eGameObj type)
{
	if (ship.getType() == GameConfig::eGameObj::BIGSHIP)
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				board[(ship.getPoint(i, j).getY() - GameConfig::MIN_Y)][(ship.getPoint(i, j).getX() - GameConfig::MIN_X)].init(ship.getPoint(i, j).getX(),ship.getPoint(i, j).getY(),type);
			}
		}
	}
	else //small ship
	{
		for (int i = 0; i < 2; i++)
		{
			board[(ship.getPoint(0, i).getY() - GameConfig::MIN_Y)][(ship.getPoint(0,i).getX() - GameConfig::MIN_X)].init(ship.getPoint(0, i).getX(), ship.getPoint(0,i).getY(), type);
		}
	}
}
void Board::Update_Board_Matrix(Block& block, GameConfig::eGameObj type)
{
	if ((block.getType() == GameConfig::eGameObj::BIGBLOCK_1) || (block.getType() == GameConfig::eGameObj::BIGBLOCK_2))
	{
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				board[(block.getPoint(i, j).getY() - GameConfig::MIN_Y)][(block.getPoint(i, j).getX() - GameConfig::MIN_X)].init(block.getPoint(i, j).getX(), block.getPoint(i, j).getY(), type);
			}
		}
	}
	else  //small ship
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 1; j++)
			{
				board[(block.getPoint(i, j).getY() - GameConfig::MIN_Y)][(block.getPoint(i, j).getX() - GameConfig::MIN_X)].init(block.getPoint(i, j).getX(), block.getPoint(i, j).getY(), type);
			}
		}
	}
}

//drawing board:
void Board::init()
{
	for (int i = 0; i <=GameConfig::GAME_HEIGHT; i++) {
		for (int j = 0; j <= GameConfig::GAME_WIDTH; j++) {
			board[i][j].init(GameConfig::MIN_X+j ,GameConfig::MIN_Y+i);
			board[i][j].draw();
		}
	}
}
void Board::Draw_Frame()
{
	Draw_Vertical_Type(GameConfig::MIN_X, GameConfig::MIN_Y, GameConfig::MIN_Y + GameConfig::GAME_HEIGHT, GameConfig::eGameObj::WALL);
	Draw_Vertical_Type(GameConfig::MIN_X + GameConfig::GAME_WIDTH, GameConfig::MIN_Y, GameConfig::MIN_Y + GameConfig::GAME_HEIGHT, GameConfig::eGameObj::WALL);
	Draw_Line_Type(GameConfig::MIN_X, GameConfig::MIN_X + GameConfig::GAME_WIDTH, GameConfig::MIN_Y, GameConfig::eGameObj::FLOOR);
	Draw_Line_Type(GameConfig::MIN_X, GameConfig::MIN_X + GameConfig::GAME_WIDTH, GameConfig::MIN_Y + GameConfig::GAME_HEIGHT, GameConfig::eGameObj::FLOOR);
}
//dwaring a vetical or lying down line
void Board::Draw_Vertical_Type(int wall_x, int wall_y_start, int wall_y_end,GameConfig::eGameObj type)
{
	for (int row = wall_y_start; row <= wall_y_end; row++)
	{
		board[row - GameConfig::MIN_Y][wall_x - GameConfig::MIN_X].init(wall_x, row, type);
		board[row - GameConfig::MIN_Y][wall_x - GameConfig::MIN_X].draw();
	}
}
void Board::Draw_Line_Type(int floor_x_start, int floor_x_end, int floor_y, GameConfig::eGameObj type)
{
	for (int col = floor_x_start; col <= floor_x_end; col++)
	{
		board[floor_y - GameConfig::MIN_Y][col - GameConfig::MIN_X].init(col, floor_y, type);
		board[floor_y - GameConfig::MIN_Y][col - GameConfig::MIN_X].draw();
	}
}
void Board::Draw_Pit(int left_wall_X, int right_wall_x, int pit_y_start)
{
	//pit
	for (int i=left_wall_X;i<=right_wall_x ;i++)
	{
		board[pit_y_start - GameConfig::MIN_Y][i - GameConfig::MIN_X].init(i, pit_y_start, GameConfig::eGameObj::EMPTY);
		board[pit_y_start - GameConfig::MIN_Y][i - GameConfig::MIN_X].draw();

		board[pit_y_start + 2 - GameConfig::MIN_Y][i - GameConfig::MIN_X].init(i, pit_y_start+2, GameConfig::eGameObj::FLOOR);
		board[pit_y_start + 2 - GameConfig::MIN_Y][i - GameConfig::MIN_X].draw();
	}
	//left wall
	Draw_Vertical_Type(left_wall_X, pit_y_start, pit_y_start + 1,GameConfig::eGameObj::WALL);
	//right wall
	Draw_Vertical_Type(right_wall_x, pit_y_start, pit_y_start + 1, GameConfig::eGameObj::WALL);
}
void Board::Draw_Portal(int portal_start, int portal_end, int portal_y)
{
	Draw_Line_Type(portal_start, portal_end, portal_y, GameConfig::eGameObj::PORTAL);
}
void Board::Draw_Exit(int exit_start, int exit_end, int exit_y)
{
	Draw_Line_Type(exit_start, exit_end, exit_y, GameConfig::eGameObj::EXIT);
}
void Board::Draw_Board()
{
	Draw_Frame();
	Draw_Vertical_Type(BoardConfig::WALL1_X, BoardConfig::WALL1_Y_START, BoardConfig::WALL1_Y_END, GameConfig::eGameObj::WALL);
	Draw_Vertical_Type(BoardConfig::WALL2_X, BoardConfig::WALL2_Y_START, BoardConfig::WALL2_Y_END, GameConfig::eGameObj::WALL);
	Draw_Vertical_Type(BoardConfig::WALL3_X, BoardConfig::WALL3_Y_START, BoardConfig::WALL3_Y_END, GameConfig::eGameObj::WALL);
	Draw_Vertical_Type(BoardConfig::WALL4_X, BoardConfig::WALL4_Y_START, BoardConfig::WALL4_Y_END, GameConfig::eGameObj::WALL);
	Draw_Vertical_Type(BoardConfig::WALL5_X, BoardConfig::WALL5_Y_START, BoardConfig::WALL5_Y_END, GameConfig::eGameObj::WALL);
	Draw_Vertical_Type(BoardConfig::WALL6_X, BoardConfig::WALL6_Y_START, BoardConfig::WALL6_Y_END, GameConfig::eGameObj::WALL);
	Draw_Vertical_Type(BoardConfig::WALL7_X, BoardConfig::WALL7_Y_START, BoardConfig::WALL7_Y_END, GameConfig::eGameObj::WALL);

	Draw_Line_Type(BoardConfig::FLOOR1_X_START, BoardConfig::FLOOR1_X_END, BoardConfig::FLOOR1_Y, GameConfig::eGameObj::FLOOR);
	Draw_Line_Type(BoardConfig::FLOOR2_X_START, BoardConfig::FLOOR2_X_END, BoardConfig::FLOOR2_Y, GameConfig::eGameObj::FLOOR);
	Draw_Line_Type(BoardConfig::FLOOR3_X_START, BoardConfig::FLOOR3_X_END, BoardConfig::FLOOR3_Y, GameConfig::eGameObj::FLOOR);
	Draw_Line_Type(BoardConfig::FLOOR4_X_START, BoardConfig::FLOOR4_X_END, BoardConfig::FLOOR4_Y, GameConfig::eGameObj::FLOOR);

	Draw_Pit(BoardConfig::PIT1_X_START, BoardConfig::PIT1_X_END, BoardConfig::PIT1_Y);
	Draw_Pit(BoardConfig::PIT2_X_START, BoardConfig::PIT2_X_END, BoardConfig::PIT2_Y);
	Draw_Pit(BoardConfig::PIT3_X_START, BoardConfig::PIT3_X_END, BoardConfig::PIT3_Y);
	Draw_Pit(BoardConfig::PIT4_X_START, BoardConfig::PIT4_X_END, BoardConfig::PIT4_Y);

	Draw_Portal(BoardConfig::PORTAL1_X_START, BoardConfig::PORTAL1_X_END, BoardConfig::PORTAL1_Y);
	Draw_Portal(BoardConfig::PORTAL2_X_START, BoardConfig::PORTAL2_X_END, BoardConfig::PORTAL2_Y);
	 
	Draw_Exit(BoardConfig::EXIT_X_START, BoardConfig::EXIT_X_END, BoardConfig::EXIT_Y);
}
void Board::drawCurrentBoard() {
	for (int i = 0; i <= GameConfig::GAME_HEIGHT; i++) {
		for (int j = 0; j <= GameConfig::GAME_WIDTH; j++) {
			board[i][j].draw();
		}
	}
}

//cheking moves:
//moves of ship:
bool Board::isShipCanMove(Ship& ship,bool &block_need_to_move,int &block_index, bool& ship_in_exit)
{
	switch (this->direction)
	{
	case GameConfig::eKeys::LEFT:
	{
		if (ship.getType() == GameConfig::eGameObj::BIGSHIP) {
			return checkIfLegalMove(ship, 0, 0, 1, 0, direction, block_need_to_move, block_index, ship_in_exit);
		}
		else {
			return checkIfLegalMove(ship, 0, 0, direction, block_need_to_move, block_index, ship_in_exit);
		}
		
	case GameConfig::eKeys::RIGHT:

		if (ship.getType() == GameConfig::eGameObj::BIGSHIP) {
			return checkIfLegalMove(ship, 0, 1, 1, 1, direction, block_need_to_move, block_index, ship_in_exit);
		}
		else {
			return checkIfLegalMove(ship, 0, 1, direction, block_need_to_move, block_index, ship_in_exit);
		}
		
	case GameConfig::eKeys::UP:
		return checkIfLegalMove(ship, 0, 0, 0, 1, direction, block_need_to_move, block_index, ship_in_exit);
		
	case GameConfig::eKeys::DOWN:
		if (ship.getType() == GameConfig::eGameObj::BIGSHIP) {
			return checkIfLegalMove(ship, 1, 0, 1, 1, direction, block_need_to_move, block_index, ship_in_exit);
		}
		else {
			return checkIfLegalMove(ship, 0, 0, 0, 1, direction, block_need_to_move, block_index, ship_in_exit);
		}

	}
	}
	return false;
}
bool Board::checkIfLegalMove(Ship& ship, int x1, int y1, int x2, int y2, GameConfig::eKeys direction, bool& block_need_to_move, int& block_index, bool& ship_in_exit)
{
	Point point_to_check[2];
	point_to_check[0] = ship.getPoint(x1, y1);
	point_to_check[1] = ship.getPoint(x2, y2);
	point_to_check[0].move(direction);
	point_to_check[1].move(direction);

	GameConfig::eGameObj p1_object = this->board[point_to_check[0].getY() - GameConfig::MIN_Y][point_to_check[0].getX() - GameConfig::MIN_X].getType();
	GameConfig::eGameObj p2_object = this->board[point_to_check[1].getY() - GameConfig::MIN_Y][point_to_check[1].getX() - GameConfig::MIN_X].getType();

	ship_in_exit = false;
	block_need_to_move = false;

	if ((p1_object == GameConfig::eGameObj::EMPTY) && (p2_object == GameConfig::eGameObj::EMPTY)) 
	{
		return true;
	}
	else if ((direction != GameConfig::eKeys::DOWN) && (direction != GameConfig::eKeys::UP))
	{
		if (checkIfShipMoveBlock(ship, direction, p1_object, p2_object, block_index))
		{
			block_need_to_move = true;
			return true;
		}
		return false;
	}
	else
	{
		if ((p1_object == GameConfig::eGameObj::PORTAL) && (p2_object == GameConfig::eGameObj::PORTAL))
		{
			return true;
		}
		else if((p1_object == GameConfig::eGameObj::EXIT) && (p2_object == GameConfig::eGameObj::EXIT))
		{
			ship_in_exit = true;
			return true;
		}
		return false;
	}
}
bool Board::checkIfLegalMove(Ship& ship, int x1, int y1, GameConfig::eKeys direction, bool& block_need_to_move, int& block_index, bool& ship_in_exit)
{
	Point point_to_check = ship.getPoint(x1, y1);
	point_to_check.move(direction);

	GameConfig::eGameObj p_object = this->board[point_to_check.getY() - GameConfig::MIN_Y][point_to_check.getX() - GameConfig::MIN_X].getType();

	ship_in_exit = false;
	block_need_to_move = false;

	if (p_object == GameConfig::eGameObj::EMPTY) 
	{
		return true;
	}
	else if ((direction != GameConfig::eKeys::DOWN)&&(direction != GameConfig::eKeys::UP))
	{
		if (checkIfShipMoveBlock(ship, direction, p_object, p_object, block_index))
		{
			block_need_to_move = true;
			return true;
		}
		return false;
	}
	else
	{
		if (p_object == GameConfig::eGameObj::PORTAL)
		{
			return true;
		}
		return false;
	}
}
bool Board::checkIfShipMoveBlock(Ship& ship, GameConfig::eKeys direction, GameConfig::eGameObj object1, GameConfig::eGameObj object2, int& block_index)
{
	if (ship.getType() == GameConfig::eGameObj::BIGSHIP)
	{
		if ((object1 == GameConfig::eGameObj::BIGBLOCK_1) && (object2 == GameConfig::eGameObj::BIGBLOCK_1))
		{
			block_index = 2;
			return true;
		}
		else if ((object1 == GameConfig::eGameObj::BIGBLOCK_1) && (object2 == GameConfig::eGameObj::EMPTY))
		{
			block_index = 2;
			return true;
		}
		else if ((object1 == GameConfig::eGameObj::EMPTY) && (object2 == GameConfig::eGameObj::BIGBLOCK_1))
		{
			block_index = 2;
			return true;
		}
		else if ((object1 == GameConfig::eGameObj::BIGBLOCK_2) && (object2 == GameConfig::eGameObj::BIGBLOCK_2))
		{
			block_index = 3;
			return true;
		}
		else if ((object1 == GameConfig::eGameObj::BIGBLOCK_2) && (object2 == GameConfig::eGameObj::EMPTY))
		{
			block_index = 3;
			return true;
		}
		else if ((object1 == GameConfig::eGameObj::EMPTY) && (object2 == GameConfig::eGameObj::BIGBLOCK_2))
		{
			block_index = 3;
			return true;
		}
		else
		{
			return false;
		}
	}
	else//small ship
	{
		if (object1 == GameConfig::eGameObj::SMALLBLOCK_1)
		{
			block_index = 0;
			return true;
		}
		else if (object1 == GameConfig::eGameObj::SMALLBLOCK_2)
		{
			block_index = 1;
			return true;
		}
		else
		{
			return false;
		}
	}
}

//moves of block:
bool Board::isBlockCanMove(Block& block)
{
	switch (this->direction)
	{
	case GameConfig::eKeys::LEFT:
	{
		if (block.getType() == GameConfig::eGameObj::BIGBLOCK_1|| block.getType() == GameConfig::eGameObj::BIGBLOCK_2)
		{
			return checkIfLegalMove(block, 0, 1, 2, direction);
		}
		else
		{
			return checkIfLegalMove(block, 0, 1, direction);
		}
	}
	case GameConfig::eKeys::RIGHT:
	{
		if (block.getType() == GameConfig::eGameObj::BIGBLOCK_1||block.getType() == GameConfig::eGameObj::BIGBLOCK_2)
		{
			return checkIfLegalMove(block, 0, 1, 2, direction);
		}
		else
		{
			return checkIfLegalMove(block, 0, 1, direction);
		}
	}
	return false;
	}
}
bool Board::checkIfLegalMove(Block& block,int y1, int y2, int y3, GameConfig::eKeys direction)
{
	Point point_to_check[3];
	point_to_check[0] = block.getPoint(0, y1);
	point_to_check[1] = block.getPoint(0, y2);
	point_to_check[2] = block.getPoint(0, y3);
	point_to_check[0].move(direction);
	point_to_check[1].move(direction);
	point_to_check[2].move(direction);

	GameConfig::eGameObj p1_object = this->board[point_to_check[0].getY() - GameConfig::MIN_Y][point_to_check[0].getX() - GameConfig::MIN_X].getType();
	GameConfig::eGameObj p2_object = this->board[point_to_check[1].getY() - GameConfig::MIN_Y][point_to_check[1].getX() - GameConfig::MIN_X].getType();
	GameConfig::eGameObj p3_object = this->board[point_to_check[2].getY() - GameConfig::MIN_Y][point_to_check[0].getX() - GameConfig::MIN_X].getType();
	
	if ((p1_object == GameConfig::eGameObj::EMPTY) && (p2_object == GameConfig::eGameObj::EMPTY) && (p3_object == GameConfig::eGameObj::EMPTY))
	{
		return true;
	}
	else
	{
		return false;
	}
}
bool Board::checkIfLegalMove(Block& block, int y1, int y2, GameConfig::eKeys direction)
{
	Point point_to_check[2];
	point_to_check[0] = block.getPoint(0, y1);
	point_to_check[1] = block.getPoint(0, y2);
	point_to_check[0].move(direction);
	point_to_check[1].move(direction);

	GameConfig::eGameObj p1_object = this->board[point_to_check[0].getY() - GameConfig::MIN_Y][point_to_check[0].getX() - GameConfig::MIN_X].getType();
	GameConfig::eGameObj p2_object = this->board[point_to_check[1].getY() - GameConfig::MIN_Y][point_to_check[1].getX() - GameConfig::MIN_X].getType();
	if ((p1_object == GameConfig::eGameObj::EMPTY) && (p2_object == GameConfig::eGameObj::EMPTY))
	{
		return true;
	}
	else
	{
		return false;
	}
}

//falling blocks in board
void Board::fallingBlock(Block& block)
{
	GameConfig::eGameObj type = block.getType();
	if ((type == GameConfig::eGameObj::BIGBLOCK_1) || (type == GameConfig::eGameObj::BIGBLOCK_2))
	{
		Point point_to_check = block.getPoint(2,0);
		point_to_check.move(GameConfig::eKeys::DOWN);
		GameConfig::eGameObj p_object = this->board[point_to_check.getY() - GameConfig::MIN_Y][point_to_check.getX() - GameConfig::MIN_X].getType();
		//if should fall
		if (p_object == GameConfig::eGameObj::EMPTY)
		{
			Sleep(500);//for good effect of falling
			for (int i=0;i<2;i++)
			{
				Update_Board_Matrix(block, GameConfig::eGameObj::EMPTY);
				block.move(GameConfig::eKeys::DOWN);
				Update_Board_Matrix(block);
				Sleep(500);
			}
		}

	}
	else
	{
		Point point_to_check = block.getPoint(1,0);
		point_to_check.move(GameConfig::eKeys::DOWN);
		GameConfig::eGameObj p_object = this->board[point_to_check.getY() - GameConfig::MIN_Y][point_to_check.getX() - GameConfig::MIN_X].getType();
		if (p_object == GameConfig::eGameObj::EMPTY)
		{
			//if should fall
			if (p_object == GameConfig::eGameObj::EMPTY)
			{
				for (int i = 0; i < 2; i++)
				{
					Update_Board_Matrix(block, GameConfig::eGameObj::EMPTY);
					block.move(GameConfig::eKeys::DOWN);
					Update_Board_Matrix(block);
					Sleep(500);
				}
			}
		}
	}

}