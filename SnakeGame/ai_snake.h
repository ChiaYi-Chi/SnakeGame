#pragma once
/**
 * @file ai_snake.h
 * @brief Computer-controlled snake (the boss of the last stage)
 */
#include "data_format.h"
#include "snake.h"

namespace SnakeGame
{
    /**
     * @brief A snake that chooses its own direction (inherits Snake, L12)
     *
     * Everything about moving, growing and collisions is inherited from Snake.
     * AISnake only adds think(): it looks at the map and calls setDirection() by itself,
     * just like the player does with the keyboard.
     *
     * How it thinks:
     * 1. BFS (breadth-first search) from the head to the target: the first step of the
     *    shortest path is the new direction.
     * 2. If there is no path, it picks the free neighbor with the most room around it
     *    (flood fill), so it does not trap itself.
     * 3. With mistakePercent % chance it picks a random free neighbor instead (easier boss).
     */
    class AISnake : public Snake
    {
    public:
        AISnake();

        /**
         * @brief Choose the next direction
         * @param blocked blocked[y][x] = 1 for walls and snake bodies (2D array, L7)
         * @param target cell to go to (the food)
         * @param mistakePercent 0 .. 100, chance of a random move
         */
        void think(const bool blocked[GRID_H][GRID_W], struct position target, int mistakePercent);

    private:
        /// next cell from p in direction d
        static struct position step(struct position p, Direction d);
        /// is p inside the board and not blocked
        static bool IsFree(const bool blocked[GRID_H][GRID_W], struct position p);
        /// BFS: first direction of the shortest path from the head to target, or -1
        int shortestPathDir(const bool blocked[GRID_H][GRID_W], struct position target) const;
        /// how many cells can be reached from start (flood fill, up to limit)
        static int countRoom(const bool blocked[GRID_H][GRID_W], struct position start, int limit);
    };
}
