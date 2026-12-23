/**
 * @file ai_snake.cpp
 * @brief AISnake implementation: BFS path finding
 */
#include "pch.h"
#include <stdlib.h>
#include "ai_snake.h"

namespace SnakeGame
{
    /// the four directions in a fixed order (index = Direction)
    static const Direction ALL_DIRS[4] = { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };

    AISnake::AISnake()
    {
        // nothing extra: the Snake constructor does the work
    }

    struct position AISnake::step(struct position p, Direction d)
    {
        if (d == DIR_UP)    p.Y = p.Y - 1;
        if (d == DIR_DOWN)  p.Y = p.Y + 1;
        if (d == DIR_LEFT)  p.X = p.X - 1;
        if (d == DIR_RIGHT) p.X = p.X + 1;
        return p;
    }

    bool AISnake::IsFree(const bool blocked[GRID_H][GRID_W], struct position p)
    {
        if (p.X < 0 || p.X >= GRID_W || p.Y < 0 || p.Y >= GRID_H)
        {
            return 0;
        }
        return !blocked[p.Y][p.X];
    }

    int AISnake::shortestPathDir(const bool blocked[GRID_H][GRID_W], struct position target) const
    {
        // firstDir[y][x] = which first step from the head reaches (x,y); -1 = not visited
        static int firstDir[GRID_H][GRID_W];
        static struct position queue[GRID_W * GRID_H];
        for (int y = 0; y < GRID_H; y++)
            for (int x = 0; x < GRID_W; x++)
                firstDir[y][x] = -1;

        int head = 0, tail = 0;
        struct position start = getBody(0);

        // the first ring: the free neighbors of the head
        for (int k = 0; k < 4; k++)
        {
            struct position n = step(start, ALL_DIRS[k]);
            if (IsFree(blocked, n) && firstDir[n.Y][n.X] == -1)
            {
                firstDir[n.Y][n.X] = k;
                queue[tail] = n;
                tail++;
            }
        }

        // breadth-first search: cells closer to the head are visited first
        while (head < tail)
        {
            struct position c = queue[head];
            head++;
            if (c.X == target.X && c.Y == target.Y)
            {
                return firstDir[c.Y][c.X];
            }
            for (int k = 0; k < 4; k++)
            {
                struct position n = step(c, ALL_DIRS[k]);
                if (IsFree(blocked, n) && firstDir[n.Y][n.X] == -1)
                {
                    firstDir[n.Y][n.X] = firstDir[c.Y][c.X];   // keep the same first step
                    queue[tail] = n;
                    tail++;
                }
            }
        }
        return -1;   // the target cannot be reached
    }

    int AISnake::countRoom(const bool blocked[GRID_H][GRID_W], struct position start, int limit)
    {
        static bool seen[GRID_H][GRID_W];
        static struct position queue[GRID_W * GRID_H];
        for (int y = 0; y < GRID_H; y++)
            for (int x = 0; x < GRID_W; x++)
                seen[y][x] = 0;

        int head = 0, tail = 0;
        seen[start.Y][start.X] = 1;
        queue[tail] = start;
        tail++;
        while (head < tail && tail < limit)
        {
            struct position c = queue[head];
            head++;
            for (int k = 0; k < 4; k++)
            {
                struct position n = step(c, ALL_DIRS[k]);
                if (IsFree(blocked, n) && !seen[n.Y][n.X])
                {
                    seen[n.Y][n.X] = 1;
                    queue[tail] = n;
                    tail++;
                }
            }
        }
        return tail;
    }

    void AISnake::think(const bool blocked[GRID_H][GRID_W], struct position target, int mistakePercent)
    {
        struct position headPos = getBody(0);

        // list the free neighbors
        int freeDirs[4];
        int freeCount = 0;
        for (int k = 0; k < 4; k++)
        {
            if (IsFree(blocked, step(headPos, ALL_DIRS[k])))
            {
                freeDirs[freeCount] = k;
                freeCount++;
            }
        }
        if (freeCount == 0)
        {
            return;   // trapped: keep going and crash
        }

        // sometimes make a mistake (easier difficulty)
        if (rand() % 100 < mistakePercent)
        {
            setDirection(ALL_DIRS[freeDirs[rand() % freeCount]]);
            return;
        }

        // 1. shortest path to the target, but only if there is enough room after that step
        int d = shortestPathDir(blocked, target);
        int need = getLength() + 2;
        if (d >= 0 && countRoom(blocked, step(headPos, ALL_DIRS[d]), need) >= need)
        {
            setDirection(ALL_DIRS[d]);
            return;
        }

        // 2. no safe path: go where there is the most room
        int best = freeDirs[0];
        int bestRoom = -1;
        for (int i = 0; i < freeCount; i++)
        {
            int room = countRoom(blocked, step(headPos, ALL_DIRS[freeDirs[i]]), GRID_W * GRID_H);
            if (room > bestRoom)
            {
                bestRoom = room;
                best = freeDirs[i];
            }
        }
        setDirection(ALL_DIRS[best]);
    }
}
