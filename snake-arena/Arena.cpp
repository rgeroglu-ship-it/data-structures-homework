#include "Arena.h"
#include <iostream>
#include <sstream>
#include <cctype>

Arena::Arena() : firstSnake(nullptr), lastSnake(nullptr), tickCount(0) {}

Arena::~Arena()
{
    clearSnakes();
}

// ---------------------------------------------------------------- helpers (given)

// A valid snake id is a single uppercase letter A-Z.
static bool isSnakeId(const std::string &s)
{
    return s.size() == 1 && s[0] >= 'A' && s[0] <= 'Z';
}

// ---------------------------------------------------------------- player list

Snake *Arena::findSnake(char id) const
{
    Snake* current = firstSnake;
    while (current != nullptr) {

        if (current->getId() == id  && current->isAlive() == true) {
            return current;
        }

        current = current->getNext();
    }
    return nullptr;
}

void Arena::addSnake(Snake *s)
{
    if (firstSnake == nullptr) {
        firstSnake = s;
        lastSnake = s;
        return;
        }

    lastSnake->setNext(s);
    lastSnake = s;
    s->setNext(nullptr);
}

void Arena::clearSnakes()
{
    Snake* current = firstSnake;
    while (current != nullptr) {
        Snake* temp = current->getNext();
        delete current;
        current = temp;
    }
    firstSnake = nullptr;
    lastSnake = nullptr;
    leaderboard.clear();
}

void Arena::removeDeadSnakes()
{
    while (firstSnake != nullptr && !firstSnake->isAlive()) {
        Snake* temp = firstSnake;
        firstSnake = firstSnake->getNext();
        if (lastSnake == temp) {
            lastSnake = nullptr;
        }
        delete temp;
    }
    Snake* temp = firstSnake;
    while (temp != nullptr && temp->getNext() != nullptr) {
        if (!temp->getNext()->isAlive()) {
            Snake* dead = temp->getNext();
            temp->setNext(dead->getNext());

            if (dead == lastSnake) {
                lastSnake = temp;
            }
            delete dead;
        }
        else {
            temp = temp->getNext();
        }
    }
}

void Arena::killSnake(Snake *s)
{
    char id = s->getId();
    int length = s->getLength();
    int score = s->getScore();
    std::cout << "Snake " << id << " died with length " << length << " and score " << score << "." << std::endl;

    Segment* current = s->getBody().getHead();
    while (current != nullptr) {
        int row = current->getRow();
        int col = current->getCol();
        board.set(row, col, FOOD_CELL);  
        current = current->getNext();
    }

    leaderboard.remove(s);
    s->setAlive(false);
}

// ---------------------------------------------------------------- movement

void Arena::moveSnake(Snake* s)
{
    int nr, nc;
    s->getNextHeadPosition(nr, nc);

    if (nc < 0 || nc >= board.getCols() || nr < 0 || nr >= board.getRows()) {
        std::cout << "Snake " << s->getId() << " hit a wall at (" << nr << "," << nc << ")." << std::endl;
        killSnake(s);
        return;
    }

    char cell = board.get(nr, nc);

    if (cell == WALL_CELL) {
        std::cout << "Snake " << s->getId() << " hit a wall at (" << nr << "," << nc << ")." << std::endl;
        killSnake(s);
        return;
    }

    Segment* tail = s->getBody().getTail();

    char headchar = std::toupper(s->getId());
    char bodychar = std::tolower(s->getId());

    if ((tail != nullptr && nr == tail->getRow() && nc == tail->getCol()) || cell == EMPTY_CELL) {
        
        int oldrow = s->getBody().getHead()->getRow();
        int oldcol = s->getBody().getHead()->getCol();
        board.set(oldrow, oldcol, bodychar);

        int tr, tc;
        s->getBody().popBack(tr, tc);
        board.set(tr, tc, EMPTY_CELL);
      
        s->getBody().pushFront(nr, nc);
        board.set(nr, nc, headchar);
    }
    else if (cell == FOOD_CELL) {
        Segment* oldhead = s->getBody().getHead();
        int row = oldhead->getRow();
        int col = oldhead->getCol();

        board.set(row,col, bodychar);
        s->getBody().pushFront(nr, nc);
        board.set(nr, nc, headchar);

        s->addScore(1);
        leaderboard.reposition(s);
        std::cout << "Snake " << s->getId() << " ate food at (" << nr << "," << nc << ")." << std::endl;

    }

    else if(cell == bodychar) {
        std::cout << "Snake " << s->getId() << " bit itself at (" << nr << "," << nc << ")." << std::endl;
        killSnake(s);
        return;
    }

    else if(std::islower(cell)) {
        char bittenSnake = std::toupper(cell);
        Snake* bitten = findSnake(bittenSnake);

        SnakeBody cut =bitten->getBody().splitAt(nr, nc);
        Segment* current = cut.getHead();
        int lostCount = 0;

        while (current != nullptr) {
            board.set(current->getRow(), current->getCol(),FOOD_CELL);
            current = current->getNext();
            lostCount++;
        }

        Segment* oldSnake = s->getBody().getHead();
        board.set(oldSnake->getRow(),oldSnake->getCol(),bodychar);
        s->getBody().pushFront(nr,nc);
        board.set(nr, nc, headchar);
        s->addScore(1);
        leaderboard.reposition(s);

        std::cout << "Snake " << s->getId() << " bit Snake " << bitten->getId()
            << " at (" << nr << "," << nc << "). Snake "
            << bitten->getId() << " lost " << lostCount << " segment(s)." << std::endl;

        std::cout << "Snake " << s->getId() << " ate food at (" << nr << "," << nc << ")." << std::endl;
    }

    else if (std::isupper(cell)) {
        Snake* bitten = findSnake(cell);

        std::cout << "Snake " << s->getId() << " and Snake " << bitten->getId() << " collided head-on at (" << nr << "," << nc << ")." << std::endl;

        if (bitten->getLength() > s->getLength()) {
            killSnake(s);
            return;
        }
        else if (s->getLength() > bitten->getLength()) {
            killSnake(bitten);
            Segment* oldSnake = s->getBody().getHead();
            board.set(oldSnake->getRow(), oldSnake->getCol(), bodychar);
            s->getBody().pushFront(nr, nc);
            board.set(nr, nc, headchar);
            s->addScore(1);
            leaderboard.reposition(s);
            std::cout << "Snake " << s->getId() << " ate food at (" << nr << "," << nc << ")." << std::endl;
        }
        else if (s->getLength() == bitten->getLength()) {
            killSnake(s);
            killSnake(bitten);
        }
    }
}

void Arena::tick()
{
    tickCount++;
    std::cout << "--- Tick " << tickCount << " ---" << std::endl;

    for (Snake* current = firstSnake; current != nullptr; current = current->getNext()) {

        if (current->isAlive()) {
            moveSnake(current);
        }
    }
    removeDeadSnakes();
}

// ---------------------------------------------------------------- commands

void Arena::cmdInitBoard(const std::string &args)
{
    std::istringstream ss(args);
    int r, c;
    ss >> r >> c;

    clearSnakes();
    tickCount = 0;
    leaderboard.clear();

    board = Board(r, c);

    std::cout << "Board initialized with " << r << " rows and " << c << " columns." << std::endl;
}

// Given ready, as an example for parsing.
// (Checking the format is not required: the input is always well-formed.)
void Arena::cmdWall(const std::string &args)
{
    std::istringstream ss(args);
    int r, c;
    ss >> r >> c;
    if (!board.inBounds(r, c) || board.get(r, c) != EMPTY_CELL)
    {
        std::cout << "Error: Cell (" << r << "," << c << ") is not available." << std::endl;
        return;
    }
    board.set(r, c, WALL_CELL);
    std::cout << "Wall placed at (" << r << "," << c << ")." << std::endl;
}

void Arena::cmdFood(const std::string &args)
{
    std::istringstream ss(args);
    int r, c;
    ss >> r >> c;

    if (!board.inBounds(r, c) || board.get(r, c) != EMPTY_CELL)
    {
        std::cout << "Error: Cell (" << r << "," << c << ") is not available." << std::endl;
        return;
    }

    board.set(r, c, FOOD_CELL);
    std::cout << "Food placed at (" << r << "," << c << ")." << std::endl;
}

void Arena::cmdSpawn(const std::string &args)
{
    std::istringstream ss(args);
    char id;
    int r, c, len;
    std::string dirStr;
    ss >> id >> r >> c >> dirStr >> len;

    int dr = 0, dc = 0;
    Direction dir;

    if (dirStr == "UP") {
        dir = Direction::UP;
        dr = 1;
    }
    else if (dirStr == "DOWN") {
        dir = Direction::DOWN;
        dr = -1;
    }
    else if (dirStr == "LEFT") {
        dir = Direction::LEFT;
        dc = 1;
    }
    else if (dirStr == "RIGHT") {
        dir = Direction::RIGHT;
        dc = -1;
    }

    Snake* existing = findSnake(id);
    if (existing != nullptr && existing->isAlive()) {
        std::cout << "Error: Snake " << id << " already exists." << std::endl;
        return;
    }

    for (int i = 0; i < len; i++) {
        int curr_r = r + i * dr;
        int curr_c = c + i * dc;

        if (!board.inBounds(curr_r, curr_c) || board.get(curr_r, curr_c) != EMPTY_CELL) {
            std::cout << "Error: Cannot spawn Snake " << id << " at (" << r << "," << c << ")." << std::endl;
            return;
        }
    }

    Snake* newSnake = new Snake(id,dir);
    for (int i = 0; i < len; i++) {
        int currentRow = r + i * dr;
        int currentCol = c + i * dc;
        newSnake->getBody().pushBack(currentRow, currentCol);

        if (i == 0) {
            board.set(currentRow, currentCol, std::toupper(id));
        }
        else {
            board.set(currentRow, currentCol, std::tolower(id));
        }
    }
    addSnake(newSnake);
    leaderboard.insertSorted(newSnake);
    std::cout << "Snake " << id << " spawned at (" << r << "," << c << ") facing " << dirStr << " with length " << len << "." << std::endl;
}

void Arena::cmdTurn(const std::string &args)
{
    std::istringstream ss(args);
    char id;
    std::string dirStr;
    ss >> id >> dirStr;

    Direction newDir;
    if (dirStr == "UP") newDir = Direction::UP;
    else if (dirStr == "DOWN") newDir = Direction::DOWN;
    else if (dirStr == "LEFT") newDir = Direction::LEFT;
    else if (dirStr == "RIGHT") newDir = Direction::RIGHT;

    Snake* s = findSnake(id);
    if (!s || !s->isAlive()) {
        std::cout << "Error: Snake " << id << " not found." << std::endl;
        return;
    }

    if (!s->turn(newDir)) {
        std::cout << "Error: Snake " << id << " cannot turn back." << std::endl;
        return;
    }

    std::cout << "Snake " << id << " is now facing " << dirStr << "." << std::endl;
}

void Arena::cmdReverse(const std::string &args)
{
    std::istringstream ss(args);
    char id;
    ss >> id;
    Snake* s = findSnake(id);
    if (!s || !s->isAlive()) {
        std::cout << "Error: Snake " << id << " not found." << std::endl;
        return;
    }

    int oldHeadRow = s->getBody().getHead()->getRow();
    int oldHeadCol = s->getBody().getHead()->getCol();
    board.set(oldHeadRow, oldHeadCol, std::tolower(id));
    
    s->reverse();
    int newHeadRow = s->getBody().getHead()->getRow();
    int newHeadCol = s->getBody().getHead()->getCol();
    board.set(newHeadRow, newHeadCol, std::toupper(id));

    std::string dirStr;
    switch (s->getDirection()) {
    case Direction::UP:    dirStr = "UP"; break;
    case Direction::DOWN:  dirStr = "DOWN"; break;
    case Direction::LEFT:  dirStr = "LEFT"; break;
    case Direction::RIGHT: dirStr = "RIGHT"; break;
    }

    std::cout << "Snake " << id << " reversed and is now facing " << dirStr << "." << std::endl;

}

void Arena::cmdTick(const std::string &args)
{
    std::istringstream ss(args);
    int n;

    if (ss >> n) {

    }
    else {
        n = 1;
    }
    for (int i = 0; i < n;i++) {
        tick();
    }
}

// Given ready
void Arena::printSnakes() const
{
    std::cout << "--- Snakes ---" << std::endl;
    if (!firstSnake)
    {
        std::cout << "No snakes in the arena." << std::endl;
        return;
    }
    for (Snake *cur = firstSnake; cur; cur = cur->getNext())
    {
        std::cout << cur->getId() << " " << directionToString(cur->getDirection())
                  << " length=" << cur->getLength() << " score=" << cur->getScore()
                  << ": " << cur->getBody() << std::endl;
    }
}

// Given ready
void Arena::processCommand(const std::string &line)
{
    std::istringstream ss(line);
    std::string cmd;
    if (!(ss >> cmd))
        return;
    std::string args;
    std::getline(ss, args);

    if (cmd == "INIT_BOARD")
    {
        cmdInitBoard(args);
        return;
    }

    bool knownBoardCmd = cmd == "WALL" || cmd == "FOOD" || cmd == "SPAWN" || cmd == "TURN" ||
                         cmd == "REVERSE" || cmd == "TICK" || cmd == "PRINT_BOARD" ||
                         cmd == "PRINT_SNAKES" || cmd == "PRINT_LEADERBOARD";
    if (!knownBoardCmd)
    {
        std::cout << "Error: Unknown command '" << cmd << "'." << std::endl;
        return;
    }
    if (!board.isInitialized())
    {
        std::cout << "Error: Board not initialized." << std::endl;
        return;
    }

    if (cmd == "WALL")
        cmdWall(args);
    else if (cmd == "FOOD")
        cmdFood(args);
    else if (cmd == "SPAWN")
        cmdSpawn(args);
    else if (cmd == "TURN")
        cmdTurn(args);
    else if (cmd == "REVERSE")
        cmdReverse(args);
    else if (cmd == "TICK")
        cmdTick(args);
    else if (cmd == "PRINT_BOARD")
        board.print();
    else if (cmd == "PRINT_SNAKES")
        printSnakes();
    else if (cmd == "PRINT_LEADERBOARD")
        leaderboard.print();
}
