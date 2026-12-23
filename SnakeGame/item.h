#pragma once
/**
 * @file item.h
 * @brief Special items: an abstract base class Item and four derived items
 *
 * Inheritance chain: GameObject -> Food -> Item -> GoldenApple / SpeedDownItem / ShrinkItem / PoisonItem
 *
 * Every item has its own effect. GameManager keeps an Item* pointer to the item on the
 * board and calls item->applyEffect(...) without knowing which kind it is:
 * the virtual function picks the right version at run time (polymorphism).
 */
#include "data_format.h"
#include "game_object.h"
#include "snake.h"

namespace SnakeGame
{
    /**
     * @brief Abstract base class of all special items (it has pure virtual functions)
     *
     * An item appears for a few seconds (lifeMs) and then disappears.
     */
    class Item : public Food
    {
    public:
        static const int DEFAULT_LIFE_MS = 6000;   ///< items stay 6 seconds on the board
        static const int EFFECT_MS = 5000;         ///< speed effects last 5 seconds

        Item(int score, int lifeMs);
        virtual ~Item();

        void spawn(struct position p);       ///< put the item on the board, start its life timer
        void update(int elapsedMs);          ///< count down the life; disappears at 0
        int getLifeMs() const;               ///< remaining life (ms)
        int getMaxLifeMs() const;            ///< full life (ms), for the life bar

        /** @brief Which kind of item this is */
        virtual ItemType getType() const = 0;

        /** @brief Name shown on screen */
        virtual const char* getName() const = 0;

        /**
         * @brief Apply the effect of this item (score is handled by GameManager with getScore())
         * @param snake the snake that ate the item (pointer, L8)
         * @param effect the speed effect to change (pointer, L8)
         */
        virtual void applyEffect(Snake* snake, struct SpeedEffect* effect) const = 0;

    protected:
        int lifeMs;
        int maxLifeMs;
    };

    /** @brief Golden Apple (yellow): length +1, +30 points */
    class GoldenApple : public Item
    {
    public:
        GoldenApple();
        virtual ItemType getType() const;
        virtual const char* getName() const;
        virtual void applyEffect(Snake* snake, struct SpeedEffect* effect) const;
    };

    /** @brief Speed Down (blue): slower for 5 seconds, +5 points */
    class SpeedDownItem : public Item
    {
    public:
        static const int SLOW_MS = 40;   ///< +40 ms per step
        SpeedDownItem();
        virtual ItemType getType() const;
        virtual const char* getName() const;
        virtual void applyEffect(Snake* snake, struct SpeedEffect* effect) const;
    };

    /** @brief Shrink (green): length -3 (never shorter than 3), +5 points */
    class ShrinkItem : public Item
    {
    public:
        static const int CUT = 3;        ///< segments removed
        static const int MIN_LEN = 3;    ///< shortest possible snake
        ShrinkItem();
        virtual ItemType getType() const;
        virtual const char* getName() const;
        virtual void applyEffect(Snake* snake, struct SpeedEffect* effect) const;
    };

    /** @brief Poison (purple): length +3, faster for 5 seconds, -10 points */
    class PoisonItem : public Item
    {
    public:
        static const int FAST_MS = 30;   ///< -30 ms per step
        PoisonItem();
        virtual ItemType getType() const;
        virtual const char* getName() const;
        virtual void applyEffect(Snake* snake, struct SpeedEffect* effect) const;
    };
}
