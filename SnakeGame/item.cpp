/**
 * @file item.cpp
 * @brief Item and the four special items: implementation
 */
#include "pch.h"
#include "item.h"

namespace SnakeGame
{
    // ---------------- Item (abstract base class) ----------------
    Item::Item(int score, int lifeMs) : Food(score)   // call the base-class constructor
    {
        this->lifeMs = 0;
        this->maxLifeMs = lifeMs;
    }

    Item::~Item()
    {
    }

    void Item::spawn(struct position p)
    {
        Food::spawn(p);                  // position + enable, from the base class
        this->lifeMs = this->maxLifeMs;
    }

    void Item::update(int elapsedMs)
    {
        if (this->enable == 1)
        {
            this->lifeMs = this->lifeMs - elapsedMs;
            if (this->lifeMs <= 0)
            {
                this->lifeMs = 0;
                this->enable = 0;        // time is up, disappear
            }
        }
    }

    int Item::getLifeMs() const
    {
        return this->lifeMs;
    }

    int Item::getMaxLifeMs() const
    {
        return this->maxLifeMs;
    }

    // ---------------- GoldenApple ----------------
    GoldenApple::GoldenApple() : Item(30, DEFAULT_LIFE_MS) {}
    ItemType GoldenApple::getType() const { return ITEM_GOLDEN; }
    const char* GoldenApple::getName() const { return "Golden Apple"; }

    void GoldenApple::applyEffect(Snake* snake, struct SpeedEffect* effect) const
    {
        snake->grow(1);
    }

    // ---------------- SpeedDownItem ----------------
    SpeedDownItem::SpeedDownItem() : Item(5, DEFAULT_LIFE_MS) {}
    ItemType SpeedDownItem::getType() const { return ITEM_SLOW; }
    const char* SpeedDownItem::getName() const { return "Speed Down"; }

    void SpeedDownItem::applyEffect(Snake* snake, struct SpeedEffect* effect) const
    {
        effect->deltaMs = SLOW_MS;        // a new speed effect replaces the old one
        effect->timeLeftMs = EFFECT_MS;
    }

    // ---------------- ShrinkItem ----------------
    ShrinkItem::ShrinkItem() : Item(5, DEFAULT_LIFE_MS) {}
    ItemType ShrinkItem::getType() const { return ITEM_SHRINK; }
    const char* ShrinkItem::getName() const { return "Shrink"; }

    void ShrinkItem::applyEffect(Snake* snake, struct SpeedEffect* effect) const
    {
        snake->shrink(CUT, MIN_LEN);
    }

    // ---------------- PoisonItem ----------------
    PoisonItem::PoisonItem() : Item(-10, DEFAULT_LIFE_MS) {}
    ItemType PoisonItem::getType() const { return ITEM_POISON; }
    const char* PoisonItem::getName() const { return "Poison"; }

    void PoisonItem::applyEffect(Snake* snake, struct SpeedEffect* effect) const
    {
        snake->grow(3);
        effect->deltaMs = -FAST_MS;
        effect->timeLeftMs = EFFECT_MS;
    }
}
