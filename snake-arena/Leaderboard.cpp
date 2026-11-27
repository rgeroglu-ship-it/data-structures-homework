#include "Leaderboard.h"
#include <iostream>

Leaderboard::~Leaderboard() { clear(); }

void Leaderboard::insertSorted(Snake *s)
{
    remove(s);
    RankNode* newNode = new RankNode(s);
    size++;
    if ((!head || s->getScore() > head->snake->getScore()) || (s->getScore() == head->snake->getScore() && s->getId() < head->snake->getId())) {
        newNode->next = head;
        head = newNode;
        return;
    }

    RankNode* current = head;
    while (current->next != nullptr) {
        Snake* nextsnake = current->next->snake;

        bool insertbefore = false;
        if (s->getScore() > nextsnake->getScore()) {
            insertbefore = true;
        }
        else if (s->getScore() == nextsnake->getScore() && s->getId() < nextsnake->getId()) {
            insertbefore = true;
        }

        if (insertbefore) {
            break;
        }
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
}

bool Leaderboard::remove(Snake *s)
{
    if (head == nullptr) {
        return false;
    }
    if (head->snake == s) {
        RankNode* temp = head;
        head = head->next;
        delete temp;
        size--;
        return true;
    }
    
     RankNode* current = head;
     while (current->next != nullptr && current->next->snake != s) {
        current = current->next;
      }
     if (current->next == nullptr) {
         return false;
     }
        

      RankNode* curr = current->next;
      current->next = curr->next;
      delete curr;
      size--;
      return true;
    
}

void Leaderboard::reposition(Snake *s)
{
    Leaderboard::insertSorted(s);
}

void Leaderboard::clear()
{
    RankNode* current = head;

    if (head != nullptr) {
        while (current != nullptr) {
            RankNode* temp = current->next;
            delete current;
            current = temp;
        }
        head = nullptr;
        size = 0;
    }
}

// Given ready
void Leaderboard::print() const
{
    std::cout << "--- Leaderboard ---" << std::endl;
    if (!head)
    {
        std::cout << "No snakes in the arena." << std::endl;
        return;
    }
    int rank = 1;
    for (RankNode *cur = head; cur; cur = cur->next, ++rank)
    {
        std::cout << rank << ". " << cur->snake->getId()
                  << " score=" << cur->snake->getScore()
                  << " length=" << cur->snake->getLength() << std::endl;
    }
}
