#pragma once
/**
 * @file game_object.h
 * @brief Base class for game objects and derived classes (food, obstacle); special items are in item.h
 *
 * Follows L12 baseClass / class_obs / class_item:
 * shared members (position, enable, hit test) are in the base class GameObject,
 * each derived class only adds what is special to it.
 */
#include "data_format.h"

namespace SnakeGame
{
    /**
     * @brief Base class of all game objects
     *
     * pos and enable are protected so derived classes can use them directly (L12 protected).
     */
    class GameObject
    {
    public:
        GameObject();
        GameObject(const GameObject& other);
        ~GameObject();

        struct position getPosition() const;     ///< get position
        void setPosition(struct position p);     ///< set position
        bool IsEnable() const;                   ///< does the object exist
        void setEnable(bool en);                 ///< set whether the object exists

        /**
         * @brief Is target in the same cell as this object
         * @param target cell to check
         * @return 1 = hit, 0 = no hit (always 0 if the object is disabled)
         */
        bool IsHit(struct position target) const;

        /** @brief Number of GameObjects that exist (static member function, L11 EX11-3) */
        static int getObjectCount();

    protected:
        struct position pos;   ///< position (cells)
        bool enable;           ///< 1 = exists / 0 = gone

    private:
        static int objectCount;   ///< counter shared by all objects (static data member)
    };

    /**
     * @brief Normal food: +score and the snake grows
     */
    class Food : public GameObject
    {
    public:
        explicit Food(int s = 10);
        void spawn(struct position p);   ///< spawn food at p
        int getScore() const;            ///< points for eating it

    protected:
        int score;   ///< points
    };

    /**
     * @brief Obstacle: hitting it means Game Over
     */
    class Obstacle : public GameObject
    {
    public:
        void place(struct position p);   ///< place the obstacle
    };
}
