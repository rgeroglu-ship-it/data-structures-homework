#include "Snake.h"

Snake::Snake(char _id, Direction _direction)
    : id(_id), direction(_direction), score(0), alive(true), next(nullptr) {}

bool Snake::turn(Direction newDir)
{
    if (body.getLength() == 1) {
        direction = newDir;
        return true;
    }

    Segment* segment = body.getHead();
    Segment* neck = body.getHead()->getNext();

    int row = segment->getRow();
    int col = segment->getCol();

    switch (newDir) {
        case Direction::UP:
            row--;
            break;
        case Direction::DOWN:
            row++;
            break;
        case Direction:: RIGHT:
            col++;
            break;
        case Direction::LEFT:
            col--;
            break;
    }

    if (row == neck->getRow() && col == neck->getCol()) {
        return false;
    }
    direction = newDir;

    return true;
}

void Snake::reverse()
{
    body.reverse();

    if (body.getLength() == 1) {

        direction = oppositeDirection(direction);
        return;

    }

    Segment* new_head = body.getHead();
    Segment* new_neck = new_head->getNext();

    int new_head_row = new_head->getRow();
    int new_head_col = new_head->getCol();

    int new_neck_row = new_neck->getRow();
    int new_neck_col = new_neck->getCol();

    if (new_head_row < new_neck_row) {
        direction = Direction::UP;
    }
    else if (new_head_col < new_neck_col) {
        direction = Direction::LEFT;
    }
    else if (new_neck_row < new_head_row) {
        direction = Direction::DOWN;
    }
    else if (new_neck_col < new_head_col) {
        direction = Direction::RIGHT;
    }

    
}

void Snake::getNextHeadPosition(int &row, int &col) const
{
    Segment* head = body.getHead();

    row = head->getRow();
    col = head->getCol();

    switch (direction) {
    case Direction::UP:
        row--;
        break;
    case Direction::DOWN:
        row++;
        break;
    case Direction::RIGHT:
        col++;
        break;
    case Direction::LEFT:
        col--;
        break;
    }

}
