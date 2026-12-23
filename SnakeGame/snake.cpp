/**
 * @file snake.cpp
 * @brief Snake class implementation
 */
#include "pch.h"
#include "snake.h"

namespace SnakeGame
{
    Snake::Snake()
    {
        this->length = 0;
        this->growPending = 0;
        this->dir = DIR_RIGHT;
        this->nextDir = DIR_RIGHT;
    }

    void Snake::init(struct position head, int len, Direction d)
    {
        if (len < 1) len = 1;
        if (len > MAX_SNAKE_LEN) len = MAX_SNAKE_LEN;

        this->length = len;
        this->growPending = 0;
        this->dir = d;
        this->nextDir = d;
        this->pos = head;
        this->enable = 1;

        // body extends in the opposite direction
        int dx = 0, dy = 0;
        if (d == DIR_RIGHT) dx = -1;
        if (d == DIR_LEFT)  dx = 1;
        if (d == DIR_UP)    dy = 1;
        if (d == DIR_DOWN)  dy = -1;

        for (int i = 0; i < len; i++)
        {
            this->body[i].X = head.X + dx * i;
            this->body[i].Y = head.Y + dy * i;
        }
    }

    bool Snake::IsOpposite(Direction a, Direction b)
    {
        return (a == DIR_UP && b == DIR_DOWN) || (a == DIR_DOWN && b == DIR_UP) ||
            (a == DIR_LEFT && b == DIR_RIGHT) || (a == DIR_RIGHT && b == DIR_LEFT);
    }

    bool Snake::setDirection(Direction d)
    {
        // compare with the CURRENT moving direction, so two quick presses in one tick cannot cause a U-turn
        if (IsOpposite(d, this->dir) && this->length > 1)
        {
            return 0;
        }
        this->nextDir = d;
        return 1;
    }

    void Snake::applyDirection()
    {
        this->dir = this->nextDir;
    }

    struct position Snake::getNextHead() const
    {
        struct position p = this->body[0];
        switch (this->dir)
        {
        case DIR_UP:    p.Y = p.Y - 1; break;
        case DIR_DOWN:  p.Y = p.Y + 1; break;
        case DIR_LEFT:  p.X = p.X - 1; break;
        case DIR_RIGHT: p.X = p.X + 1; break;
        }
        return p;
    }

    void Snake::move(struct position newHead)
    {
        // growing: length +1, the old tail stays
        if (this->growPending > 0 && this->length < MAX_SNAKE_LEN)
        {
            this->length++;
            this->growPending--;
        }

        // from tail to head, each segment moves to the previous one
        for (int i = this->length - 1; i > 0; i--)
        {
            this->body[i] = this->body[i - 1];
        }
        this->body[0] = newHead;
        this->pos = newHead;
    }

    void Snake::grow(int n)
    {
        if (n > 0)
        {
            this->growPending = this->growPending + n;
        }
    }

    void Snake::shrink(int n, int minLen)
    {
        int newLen = this->length - n;
        if (newLen < minLen)
        {
            newLen = minLen;
        }
        if (newLen < this->length)
        {
            this->length = newLen;   // the cut tail segments are simply forgotten
        }
    }

    bool Snake::willHitSelf(struct position p) const
    {
        int check = this->length;
        if (this->growPending == 0)
        {
            check = this->length - 1;   // tail will move away, skip it
        }
        for (int i = 0; i < check; i++)
        {
            if (this->body[i].X == p.X && this->body[i].Y == p.Y)
            {
                return 1;
            }
        }
        return 0;
    }

    bool Snake::IsOnBody(struct position p) const
    {
        for (int i = 0; i < this->length; i++)
        {
            if (this->body[i].X == p.X && this->body[i].Y == p.Y)
            {
                return 1;
            }
        }
        return 0;
    }

    int Snake::getLength() const
    {
        return this->length;
    }

    struct position Snake::getBody(int i) const
    {
        if (i < 0) i = 0;
        if (i >= this->length) i = this->length - 1;
        return this->body[i];
    }

    Direction Snake::getDirection() const
    {
        return this->dir;
    }
}

