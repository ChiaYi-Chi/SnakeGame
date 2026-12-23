#pragma once
/**
 * @file snake.h
 * @brief The snake (player) class
 */
#include "data_format.h"
#include "game_object.h"

namespace SnakeGame
{
    /**
     * @brief Player-controlled snake (inherits GameObject; pos is the head)
     *
     * The body is stored in array body[] (L7 Array); body[0] is the head, body[length-1] is the tail.
     */
    class Snake : public GameObject
    {
    public:
        Snake();

        /**
         * @brief Initialize the snake
         * @param head head position
         * @param len initial length
         * @param d initial direction (body extends the opposite way)
         */
        void init(struct position head, int len, Direction d);

        /**
         * @brief Set the direction for the next step (no U-turn)
         * @return 1 = accepted, 0 = rejected (e.g. LEFT while moving RIGHT)
         */
        bool setDirection(Direction d);

        /** @brief Apply the direction stored by setDirection (call at the start of each tick) */
        void applyDirection();

        /** @brief Next head position in the current direction (does not move yet) */
        struct position getNextHead() const;

        /** @brief Move the head to newHead, the body follows; grows if growth is pending */
        void move(struct position newHead);

        /** @brief Grow n segments starting next tick */
        void grow(int n);

        /**
         * @brief Remove n segments from the tail right away
         * @param n segments to remove
         * @param minLen the snake never gets shorter than this
         */
        void shrink(int n, int minLen);

        /**
         * @brief Would the head hit the body by moving to p
         *
         * If the snake is not growing this step the tail moves away, so the tail cell is not counted.
         */
        bool willHitSelf(struct position p) const;

        /** @brief Is p on the snake (head included) */
        bool IsOnBody(struct position p) const;

        int getLength() const;                    ///< current length
        struct position getBody(int i) const;     ///< position of segment i
        Direction getDirection() const;           ///< current direction

    private:
        struct position body[MAX_SNAKE_LEN];   ///< position of every segment
        int length;                            ///< current length
        int growPending;                       ///< segments still to grow
        Direction dir;                         ///< current moving direction
        Direction nextDir;                     ///< direction requested by the player for the next step

        static bool IsOpposite(Direction a, Direction b);   ///< are two directions opposite
    };
}
