/**
 * @file game_object.cpp
 * @brief GameObject / Food / Obstacle implementation
 */
#include "pch.h"
#include "game_object.h"

namespace SnakeGame
{
    // a static data member must be defined once in a .cpp (L11: "declare this static int!")
    int GameObject::objectCount = 0;

    // ---------------- GameObject ----------------
    GameObject::GameObject()
    {
        this->pos.X = 0;
        this->pos.Y = 0;
        this->enable = 0;
        objectCount++;
    }

    GameObject::GameObject(const GameObject& other)
    {
        this->pos = other.pos;
        this->enable = other.enable;
        objectCount++;
    }

    GameObject::~GameObject()
    {
        objectCount--;
    }

    struct position GameObject::getPosition() const
    {
        return this->pos;
    }

    void GameObject::setPosition(struct position p)
    {
        this->pos = p;
    }

    bool GameObject::IsEnable() const
    {
        return this->enable;
    }

    void GameObject::setEnable(bool en)
    {
        this->enable = en;
    }

    bool GameObject::IsHit(struct position target) const
    {
        if (this->enable == 1 && target.X == this->pos.X && target.Y == this->pos.Y)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }

    int GameObject::getObjectCount()
    {
        return objectCount;
    }

    // ---------------- Food ----------------
    Food::Food(int s)
    {
        this->score = s;
    }

    void Food::spawn(struct position p)
    {
        this->pos = p;
        this->enable = 1;
    }

    int Food::getScore() const
    {
        return this->score;
    }

    // ---------------- Obstacle ----------------
    void Obstacle::place(struct position p)
    {
        this->pos = p;
        this->enable = 1;
    }
}
