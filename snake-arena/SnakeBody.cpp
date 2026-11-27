#include "SnakeBody.h"

SnakeBody::~SnakeBody() { clear(); }

SnakeBody::SnakeBody(SnakeBody &&other) noexcept
    : head(nullptr), tail(nullptr), length(0)
{
    head = other.getHead();
    tail = other.getTail();
    length = other.getLength();
    other.head = nullptr;
    other.tail = nullptr;
    other.length = 0;

}

SnakeBody &SnakeBody::operator=(SnakeBody &&other) noexcept
{   
    if (this == &other) {
        return *this;
    }

    this->clear();

    head = other.getHead();
    tail = other.getTail();
    length = other.getLength();

    other.head = nullptr;
    other.tail = nullptr;
    other.length = 0;


    return *this;
}

bool SnakeBody::isEmpty() const
{
    if (length == 0) {
        return true;
    }

    return false;
}

void SnakeBody::pushFront(int row, int col)
{
    Segment* new_segment = new Segment(row, col);

    if (head == nullptr) {
        head = new_segment;
        tail = new_segment;
        length++;
        return;
    }

    new_segment->next = head;
    head->prev = new_segment;
    head = new_segment;
    new_segment->prev = nullptr;
    length++;
}

void SnakeBody::pushBack(int row, int col)
{
    Segment* new_segment = new Segment(row, col);

    if (head == nullptr) {
        head = new_segment;
        tail = new_segment;
        length++;
        return;
    }

    new_segment->prev = tail;
    tail->next = new_segment;
    tail = new_segment;
    new_segment->next = nullptr;
    length++;

}

bool SnakeBody::popBack(int &row, int &col)
{   
    if (length == 0) {
        return false;
    }
    col = tail->col;
    row = tail->row;
    Segment* temp = tail;

    if (length == 1) {
        delete tail;
        head = nullptr;
        tail = nullptr;
        length--;
        return true;
    }

    else{
        tail = temp->prev;
        tail->next = nullptr;
        delete temp;
        length--;
        return true;
    }
}

void SnakeBody::reverse()
{
    Segment* current = head;

    while (current != nullptr) {

        Segment* temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }
    Segment* temp = head;
    head = tail;
    tail = temp;
}

Segment *SnakeBody::findAt(int row, int col) const
{
    Segment* current = head;
    while (current != nullptr) {
        if(current->row == row && current->col==col){
            return current;
         }
        current = current->next;
    }
    return nullptr;
}

SnakeBody SnakeBody::splitAt(int row, int col)
{
    SnakeBody cut;

    Segment* target = findAt(row, col);
    if (target == nullptr) {
        return cut;
    }
    else if (target == head) {
        cut.head = head;
        cut.tail = tail;
        cut.length = length;
        head = nullptr;
        tail = nullptr;
        length = 0;
    }
    else {
        cut.head = target;
        cut.tail = tail;
        tail = target ->prev;
        tail->next = nullptr;
        cut.head->prev = nullptr;

        int count = 0;
        while (target != nullptr) {
            count++;
            target = target->next;}

        cut.length = count;
        length = length - count;
    }
    return cut;
}

void SnakeBody::clear()
{
    Segment* current = head;
    while (current != nullptr) {
        Segment* temp = current->next;
        delete current;
        current = temp;
    }
    head = nullptr;
    tail = nullptr;
    length = 0;

}

// Given ready
std::ostream &operator<<(std::ostream &os, const SnakeBody &b)
{
    for (Segment *cur = b.head; cur; cur = cur->getNext())
    {
        os << *cur;
        if (cur->getNext())
            os << " ";
    }
    return os;
}
