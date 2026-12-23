/**
 * @file game_manager.cpp
 * @brief GameManager implementation: all game rules are here
 */
#include "pch.h"
#pragma warning(disable : 4996)   // allow fopen / fscanf in MSVC (same as _CRT_SECURE_NO_WARNINGS)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game_manager.h"

namespace SnakeGame
{

    /// Classic / Time Attack starting interval for Easy, Normal, Hard (ms)
    static const int BASE_INTERVAL[DIFF_COUNT] = { 160, 140, 115 };
    /// Level mode: added to each stage's interval for Easy, Normal, Hard (ms)
    static const int LEVEL_OFFSET[DIFF_COUNT] = { 20, 0, -20 };
    /// Boss speed in % of the player speed for Easy, Normal, Hard
    static const int BOSS_SPEED_PCT[DIFF_COUNT] = { 60, 75, 100 };
    /// Boss random-move chance in % for Easy, Normal, Hard
    static const int BOSS_MISTAKE_PCT[DIFF_COUNT] = { 25, 15, 2 };

    GameManager::GameManager()
    {
        srand((unsigned int)time(NULL));
        this->viewMode = MODE_CLASSIC;
        this->finalState = STATE_GAMEOVER;
        this->typedName[0] = '\0';
        this->typedLen = 0;
        this->lastRank = -1;
        this->invincible = 0;
        this->mode = MODE_CLASSIC;
        this->difficulty = DIFF_NORMAL;
        this->menuIndex = 0;

        // base-class pointers to the derived items (an Item* can point to any kind of item)
        this->items[ITEM_GOLDEN] = &this->golden;
        this->items[ITEM_SLOW] = &this->slowItem;
        this->items[ITEM_SHRINK] = &this->shrinkItem;
        this->items[ITEM_POISON] = &this->poisonItem;
        this->activeItem = NULL;
        this->lastItem = NULL;
        this->nextCheatItem = 0;
        this->bossActive = 0;
        this->bossFood = 0;
        this->bossStunMs = 0;
        this->bossMoveAcc = 0;
        this->deathReason = DEATH_NONE;

        loadLeaderboards();
        newGame();          // prepare a map so there is something behind the menu
        backToMenu();
    }

    GameManager::~GameManager()
    {
        saveLeaderboards();
    }

    // =====================================================================
    // Menu
    // =====================================================================
    void GameManager::backToMenu()
    {
        this->menuIndex = (int)this->mode;
        this->state = STATE_MENU;
    }

    void GameManager::showLeaderboards()
    {
        if (this->state == STATE_MENU)
        {
            this->viewMode = (GameMode)this->menuIndex;
            this->state = STATE_LEADERBOARD;
        }
    }

    void GameManager::menuMove(int dy)
    {
        this->menuIndex = (this->menuIndex + dy + MODE_COUNT) % MODE_COUNT;
    }

    void GameManager::menuChangeDifficulty(int dx)
    {
        int d = (int)this->difficulty + dx;
        if (d < 0) d = 0;
        if (d >= DIFF_COUNT) d = DIFF_COUNT - 1;
        this->difficulty = (Difficulty)d;
    }

    // =====================================================================
    // Game flow
    // =====================================================================
    void GameManager::newGame()
    {
        this->score = 0;
        this->newRecord = 0;
        this->lastRank = -1;
        this->lastClearBonus = 0;
        this->speedLevel = 1;
        this->timeLeftMs = TIME_LIMIT_MS;
        this->deathReason = DEATH_NONE;
        if (this->mode == MODE_LEVEL)
        {
            this->lives = LEVEL_LIVES;
            loadStage(0);
        }
        else
        {
            this->lives = 1;
            loadOpenField();
        }
    }

    void GameManager::clearObstacles()
    {
        for (int i = 0; i < MAX_OBSTACLES; i++)
        {
            this->obstacles[i].setEnable(0);
        }
        this->obstacleCount = 0;
    }

    void GameManager::loadOpenField()
    {
        this->stageIndex = 0;
        this->bossActive = 0;
        this->boss.setEnable(0);
        clearObstacles();
        this->foodEaten = 0;
        clearItems();
        respawnSnake();
        spawnFood();
        this->state = STATE_READY;
    }

    void GameManager::loadStage(int index)
    {
        this->stageIndex = index;
        clearObstacles();

        // build the walls from the map (one Obstacle object per '#')
        for (int y = 0; y < GRID_H; y++)
        {
            for (int x = 0; x < GRID_W; x++)
            {
                if (StageLibrary::IsWall(index, x, y) && this->obstacleCount < MAX_OBSTACLES)
                {
                    struct position p;
                    p.X = x;
                    p.Y = y;
                    this->obstacles[this->obstacleCount].place(p);
                    this->obstacleCount++;
                }
            }
        }

        this->foodEaten = 0;
        clearItems();
        respawnSnake();

        // boss stage?
        this->bossActive = StageLibrary::HasBoss(index);
        this->bossFood = 0;
        this->bossMoveAcc = 0;
        if (this->bossActive)
        {
            respawnBoss();
        }
        else
        {
            this->boss.setEnable(0);
        }

        spawnFood();
        this->state = STATE_READY;
    }

    void GameManager::respawnSnake()
    {
        struct position start;
        if (this->mode == MODE_LEVEL)
        {
            start = StageLibrary::getStart(this->stageIndex);
        }
        else
        {
            start.X = GRID_W / 2;   // center of the map
            start.Y = GRID_H / 2;
        }
        this->snake.init(start, 3, DIR_RIGHT);
    }

    void GameManager::start()
    {
        switch (this->state)
        {
        case STATE_MENU:
            this->mode = (GameMode)this->menuIndex;
            newGame();
            break;
        case STATE_READY:
        case STATE_LIFELOST:
        case STATE_PAUSED:
            this->state = STATE_RUNNING;
            break;
        case STATE_STAGECLEAR:
            loadStage(this->stageIndex + 1);   // shows the next map, Space again to play
            break;
        case STATE_GAMEOVER:
        case STATE_WIN:
        case STATE_TIMEUP:
            newGame();                         // same mode again
            break;
        case STATE_LEADERBOARD:
            this->state = STATE_MENU;
            break;
        default:
            break;
        }
    }

    void GameManager::togglePause()
    {
        if (this->state == STATE_RUNNING)
        {
            this->state = STATE_PAUSED;
        }
        else if (this->state == STATE_PAUSED)
        {
            this->state = STATE_RUNNING;
        }
    }

    void GameManager::changeDirection(Direction d)
    {
        if (this->state == STATE_MENU)
        {
            // in the menu the direction keys move the cursor
            if (d == DIR_UP) menuMove(-1);
            if (d == DIR_DOWN) menuMove(1);
            if (d == DIR_LEFT) menuChangeDifficulty(-1);
            if (d == DIR_RIGHT) menuChangeDifficulty(1);
            return;
        }
        if (this->state == STATE_LEADERBOARD)
        {
            // Left/Right: look at another mode's leaderboard
            if (d == DIR_LEFT)  this->viewMode = (GameMode)((this->viewMode + MODE_COUNT - 1) % MODE_COUNT);
            if (d == DIR_RIGHT) this->viewMode = (GameMode)((this->viewMode + 1) % MODE_COUNT);
            return;
        }
        if (this->state == STATE_READY || this->state == STATE_LIFELOST)
        {
            this->state = STATE_RUNNING;   // a direction key also starts the game
        }
        if (this->state == STATE_RUNNING)
        {
            this->snake.setDirection(d);
        }
    }

    void GameManager::tickClock(int elapsedMs)
    {
        if (this->state != STATE_RUNNING)
        {
            return;   // nothing counts down while paused or waiting
        }

        // speed effect (Speed Down / Poison)
        if (this->speedEffect.timeLeftMs > 0)
        {
            this->speedEffect.timeLeftMs = this->speedEffect.timeLeftMs - elapsedMs;
            if (this->speedEffect.timeLeftMs <= 0)
            {
                this->speedEffect.timeLeftMs = 0;
                this->speedEffect.deltaMs = 0;
            }
        }

        // knocked-out boss comes back
        if (this->bossActive && !this->boss.IsEnable())
        {
            this->bossStunMs = this->bossStunMs - elapsedMs;
            if (this->bossStunMs <= 0)
            {
                respawnBoss();
            }
        }

        // "Got: ..." message
        if (this->lastItemMsgMs > 0)
        {
            this->lastItemMsgMs = this->lastItemMsgMs - elapsedMs;
        }

        // item on the board disappears after a while; then wait for the next one
        if (this->activeItem != NULL)
        {
            this->activeItem->update(elapsedMs);
            if (!this->activeItem->IsEnable())
            {
                this->activeItem = NULL;
            }
        }
        else
        {
            this->itemWaitMs = this->itemWaitMs - elapsedMs;
            if (this->itemWaitMs <= 0)
            {
                spawnRandomItem();
            }
        }

        // Time Attack clock
        if (this->mode == MODE_TIMEATTACK)
        {
            this->timeLeftMs = this->timeLeftMs - elapsedMs;
            if (this->timeLeftMs <= 0)
            {
                this->timeLeftMs = 0;
                endGame(STATE_TIMEUP);
            }
        }
    }

    void GameManager::update()
    {
        if (this->state != STATE_RUNNING)
        {
            return;
        }

        // 1. apply direction, compute next head
        this->snake.applyDirection();
        struct position next = this->snake.getNextHead();

        // 2. border: Classic wraps around, other modes crash (unless invincible)
        if (!IsInside(next))
        {
            if (this->mode == MODE_CLASSIC || this->invincible)
            {
                next.X = (next.X + GRID_W) % GRID_W;
                next.Y = (next.Y + GRID_H) % GRID_H;
            }
            else
            {
                loseLife(DEATH_CRASH);
                return;
            }
        }

        // 3. hit self / wall cell of the map / the boss
        if (!this->invincible)
        {
            if (this->snake.willHitSelf(next))
            {
                loseLife(DEATH_CRASH);
                return;
            }
            for (int i = 0; i < this->obstacleCount; i++)
            {
                if (this->obstacles[i].IsHit(next))
                {
                    loseLife(DEATH_CRASH);
                    return;
                }
            }
            if (bossOccupies(next))
            {
                loseLife(DEATH_HIT_BOSS);
                return;
            }
        }

        // 4. move
        this->snake.move(next);

        // 5. eat food
        if (this->food.IsHit(next))
        {
            this->score = this->score + this->food.getScore();
            this->snake.grow(1);
            this->foodEaten++;
            if (this->mode == MODE_LEVEL && this->foodEaten >= getFoodTarget())
            {
                stageClear();
                return;
            }
            spawnFood();
        }

        // 6. eat a special item: one call works for every kind (virtual function)
        if (this->activeItem != NULL && this->activeItem->IsHit(next))
        {
            this->score = this->score + this->activeItem->getScore();
            if (this->score < 0)
            {
                this->score = 0;   // Poison cannot make the score negative
            }
            this->activeItem->applyEffect(&this->snake, &this->speedEffect);
            this->lastItem = this->activeItem;
            this->lastItemMsgMs = ITEM_MSG_MS;
            this->activeItem->setEnable(0);
            this->activeItem = NULL;
        }

        // 7. speed level
        checkLevelUp();

        // 8. the boss moves after the player
        if (this->bossActive)
        {
            updateBoss();
        }
    }

    void GameManager::checkLevelUp()
    {
        if (this->mode == MODE_LEVEL)
        {
            return;   // Level mode uses the speed of each stage
        }
        while (this->speedLevel < MAX_LEVEL && this->score >= this->speedLevel * SCORE_PER_LEVEL)
        {
            this->speedLevel++;
        }
    }

    void GameManager::loseLife(DeathReason reason)
    {
        this->deathReason = reason;
        this->lives--;
        if (this->lives <= 0)
        {
            this->lives = 0;
            endGame(STATE_GAMEOVER);
            return;
        }
        // Level mode: same stage, keep the foods already eaten
        clearItems();
        respawnSnake();
        if (this->bossActive)
        {
            if (reason == DEATH_BOSS_WON)
            {
                this->foodEaten = 0;   // the race starts again
                this->bossFood = 0;
            }
            respawnBoss();
        }
        if (this->food.IsEnable() &&
            (this->snake.IsOnBody(this->food.getPosition()) || bossOccupies(this->food.getPosition())))
        {
            spawnFood();   // food was under a new snake, move it
        }
        this->state = STATE_LIFELOST;
    }

    void GameManager::stageClear()
    {
        this->lastClearBonus = CLEAR_BONUS * getStageNumber() * this->lives;
        this->score = this->score + this->lastClearBonus;
        this->food.setEnable(0);
        clearItems();

        if (this->stageIndex + 1 >= StageLibrary::getStageCount())
        {
            endGame(STATE_WIN);
        }
        else
        {
            this->state = STATE_STAGECLEAR;
        }
    }

    void GameManager::endGame(GameState endState)
    {
        this->finalState = endState;
        this->newRecord = this->score > this->boards[this->mode].getBest();
        this->lastRank = -1;
        if (this->boards[this->mode].IsQualified(this->score))
        {
            // top 10: ask for the name first
            this->typedLen = 0;
            this->typedName[0] = '\0';
            this->state = STATE_NAMEENTRY;
        }
        else
        {
            this->state = endState;
        }
    }

    // =====================================================================
    // Name entry
    // =====================================================================
    void GameManager::nameAddChar(char c)
    {
        if (this->state != STATE_NAMEENTRY || this->typedLen >= NAME_LEN)
        {
            return;
        }
        bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') ||
            c == ' ' || c == '-' || c == '_' || c == '.';
        if (c == ' ' && this->typedLen == 0)
        {
            ok = 0;   // no leading space
        }
        if (ok)
        {
            this->typedName[this->typedLen] = c;
            this->typedLen++;
            this->typedName[this->typedLen] = '\0';
        }
    }

    void GameManager::nameBackspace()
    {
        if (this->state == STATE_NAMEENTRY && this->typedLen > 0)
        {
            this->typedLen--;
            this->typedName[this->typedLen] = '\0';
        }
    }

    void GameManager::nameConfirm()
    {
        if (this->state != STATE_NAMEENTRY)
        {
            return;
        }
        // remove trailing spaces
        while (this->typedLen > 0 && this->typedName[this->typedLen - 1] == ' ')
        {
            this->typedLen--;
            this->typedName[this->typedLen] = '\0';
        }
        const char* name = this->typedName;
        if (this->typedLen == 0)
        {
            name = "Player";
        }
        this->lastRank = this->boards[this->mode].insert(name, this->score);
        this->boards[this->mode].save(getRankFile(this->mode));
        this->state = this->finalState;
    }

    void GameManager::nameSkip()
    {
        if (this->state == STATE_NAMEENTRY)
        {
            this->lastRank = -1;
            this->newRecord = 0;   // not saved, so not a record
            this->state = this->finalState;
        }
    }

    // =====================================================================
    // Backdoor keys
    // =====================================================================
    void GameManager::cheatGrow(int n)
    {
        if (this->state != STATE_MENU)
        {
            this->snake.grow(n);
        }
    }

    void GameManager::cheatToggleInvincible()
    {
        this->invincible = !this->invincible;
    }

    void GameManager::cheatSkip()
    {
        bool playing = this->state == STATE_READY || this->state == STATE_RUNNING ||
            this->state == STATE_PAUSED || this->state == STATE_LIFELOST;
        if (!playing)
        {
            return;
        }
        if (this->mode == MODE_LEVEL)
        {
            stageClear();
        }
        else if (this->speedLevel < MAX_LEVEL)
        {
            this->speedLevel++;
        }
    }

    void GameManager::cheatSpawnItem()
    {
        if (this->state == STATE_RUNNING || this->state == STATE_READY || this->state == STATE_PAUSED)
        {
            spawnItem((ItemType)this->nextCheatItem);
            this->nextCheatItem = (this->nextCheatItem + 1) % ITEM_TYPE_COUNT;
        }
    }

    void GameManager::cheatStunBoss()
    {
        if (this->bossActive && this->boss.IsEnable() && this->state != STATE_MENU)
        {
            stunBoss();
        }
    }

    void GameManager::cheatTimeAlmostUp()
    {
        if (this->mode == MODE_TIMEATTACK && this->timeLeftMs > 5000 &&
            (this->state == STATE_READY || this->state == STATE_RUNNING || this->state == STATE_PAUSED))
        {
            this->timeLeftMs = 5000;
        }
    }

    // =====================================================================
    // Getters
    // =====================================================================
    GameState GameManager::getState() const { return this->state; }
    GameMode GameManager::getMode() const { return this->mode; }
    Difficulty GameManager::getDifficulty() const { return this->difficulty; }
    int GameManager::getMenuIndex() const { return this->menuIndex; }
    int GameManager::getScore() const { return this->score; }
    int GameManager::getHighScore() const { return this->boards[this->mode].getBest(); }
    GameMode GameManager::getViewMode() const { return this->viewMode; }
    const char* GameManager::getTypedName() const { return this->typedName; }
    int GameManager::getPendingRank() const { return this->boards[this->mode].getRankOf(this->score); }
    int GameManager::getLastRank() const { return this->lastRank; }
    GameState GameManager::getFinalState() const { return this->finalState; }
    int GameManager::getLives() const { return this->lives; }
    int GameManager::getSpeedLevel() const { return this->speedLevel; }
    int GameManager::getTimeLeftMs() const { return this->timeLeftMs; }
    int GameManager::getStageNumber() const { return this->stageIndex + 1; }
    const char* GameManager::getStageName() const { return StageLibrary::getStage(this->stageIndex).name; }
    int GameManager::getFoodEaten() const { return this->foodEaten; }
    int GameManager::getFoodTarget() const { return StageLibrary::getStage(this->stageIndex).target; }
    int GameManager::getLastClearBonus() const { return this->lastClearBonus; }
    bool GameManager::IsInvincible() const { return this->invincible; }
    bool GameManager::IsNewRecord() const { return this->newRecord; }
    const Snake& GameManager::getSnake() const { return this->snake; }
    const Food& GameManager::getFood() const { return this->food; }
    const Item* GameManager::getActiveItem() const { return this->activeItem; }
    const struct SpeedEffect& GameManager::getSpeedEffect() const { return this->speedEffect; }
    const Item* GameManager::getLastItem() const { return this->lastItem; }
    int GameManager::getLastItemMsgMs() const { return this->lastItemMsgMs; }
    int GameManager::getObstacleCount() const { return this->obstacleCount; }
    bool GameManager::HasBoss() const { return this->bossActive; }
    const AISnake& GameManager::getBoss() const { return this->boss; }
    int GameManager::getBossFood() const { return this->bossFood; }
    int GameManager::getBossStunMs() const { return this->bossStunMs; }
    DeathReason GameManager::getDeathReason() const { return this->deathReason; }

    int GameManager::getHighScore(GameMode m) const
    {
        if (m < 0 || m >= MODE_COUNT) return 0;
        return this->boards[m].getBest();
    }

    const Leaderboard& GameManager::getLeaderboard(GameMode m) const
    {
        if (m < 0 || m >= MODE_COUNT) m = MODE_CLASSIC;
        return this->boards[m];
    }

    const Obstacle& GameManager::getObstacle(int i) const
    {
        if (i < 0) i = 0;
        if (i >= MAX_OBSTACLES) i = MAX_OBSTACLES - 1;
        return this->obstacles[i];
    }

    int GameManager::getTimerInterval() const
    {
        int t;
        if (this->mode == MODE_LEVEL)
        {
            t = StageLibrary::getStage(this->stageIndex).interval + LEVEL_OFFSET[this->difficulty];
        }
        else
        {
            t = BASE_INTERVAL[this->difficulty] - (this->speedLevel - 1) * LEVEL_SPEEDUP;
        }
        if (this->speedEffect.timeLeftMs > 0)
        {
            t = t + this->speedEffect.deltaMs;   // Speed Down (+) or Poison (-)
        }
        if (t < MIN_INTERVAL)
        {
            t = MIN_INTERVAL;
        }
        return t;
    }

    const char* GameManager::getModeName(GameMode m)
    {
        switch (m)
        {
        case MODE_CLASSIC:    return "Classic";
        case MODE_TIMEATTACK: return "Time Attack";
        case MODE_LEVEL:      return "Level Mode";
        default:              return "?";
        }
    }

    const char* GameManager::getDifficultyName(Difficulty d)
    {
        switch (d)
        {
        case DIFF_EASY:   return "Easy";
        case DIFF_NORMAL: return "Normal";
        case DIFF_HARD:   return "Hard";
        default:          return "?";
        }
    }

    // =====================================================================
    // Boss (AI snake)
    // =====================================================================
    bool GameManager::bossOccupies(struct position p) const
    {
        return this->bossActive && this->boss.IsEnable() && this->boss.IsOnBody(p);
    }

    void GameManager::respawnBoss()
    {
        struct position start = StageLibrary::getBossStart(this->stageIndex);

        // the boss body goes to the right of its head; wait if the player is there
        for (int i = 0; i < 3; i++)
        {
            struct position p = start;
            p.X = p.X + i;
            if (this->snake.IsOnBody(p))
            {
                this->boss.setEnable(0);
                this->bossStunMs = 500;   // try again in 0.5 s
                return;
            }
        }
        this->boss.init(start, 3, DIR_LEFT);
        this->bossStunMs = 0;
        this->bossMoveAcc = 0;
        if (this->food.IsEnable() && this->boss.IsOnBody(this->food.getPosition()))
        {
            spawnFood();
        }
    }

    void GameManager::stunBoss()
    {
        this->boss.setEnable(0);
        this->bossStunMs = BOSS_STUN_MS;
    }

    void GameManager::updateBoss()
    {
        if (!this->boss.IsEnable())
        {
            return;   // knocked out
        }

        // speed: Easy 70%, Normal 85%, Hard 100% of the player speed
        this->bossMoveAcc = this->bossMoveAcc + BOSS_SPEED_PCT[this->difficulty];
        if (this->bossMoveAcc < 100)
        {
            return;
        }
        this->bossMoveAcc = this->bossMoveAcc - 100;

        // build the map the boss sees: walls and both snakes are blocked (2D array, L7)
        static bool blocked[GRID_H][GRID_W];
        for (int y = 0; y < GRID_H; y++)
            for (int x = 0; x < GRID_W; x++)
                blocked[y][x] = 0;
        for (int i = 0; i < this->obstacleCount; i++)
        {
            struct position p = this->obstacles[i].getPosition();
            blocked[p.Y][p.X] = 1;
        }
        for (int i = 0; i < this->snake.getLength(); i++)
        {
            struct position p = this->snake.getBody(i);
            blocked[p.Y][p.X] = 1;
        }
        for (int i = 0; i < this->boss.getLength(); i++)
        {
            struct position p = this->boss.getBody(i);
            blocked[p.Y][p.X] = 1;
        }

        // think, then move like the player does
        this->boss.think(blocked, this->food.getPosition(), BOSS_MISTAKE_PCT[this->difficulty]);
        this->boss.applyDirection();
        struct position next = this->boss.getNextHead();

        bool crash = !IsInside(next) || this->boss.willHitSelf(next) || this->snake.IsOnBody(next);
        for (int i = 0; i < this->obstacleCount && !crash; i++)
        {
            if (this->obstacles[i].IsHit(next))
            {
                crash = 1;
            }
        }
        if (crash)
        {
            stunBoss();
            return;
        }

        this->boss.move(next);

        // the boss eats the food
        if (this->food.IsHit(next))
        {
            this->boss.grow(1);
            this->bossFood++;
            if (this->bossFood >= getFoodTarget())
            {
                loseLife(DEATH_BOSS_WON);
                return;
            }
            spawnFood();
        }
    }

    // =====================================================================
    // Internal functions
    // =====================================================================
    bool GameManager::IsInside(struct position p) const
    {
        return p.X >= 0 && p.X < GRID_W && p.Y >= 0 && p.Y < GRID_H;
    }

    bool GameManager::IsCellFree(struct position p) const
    {
        if (!IsInside(p)) return 0;
        if (this->snake.IsOnBody(p)) return 0;
        if (this->food.IsHit(p)) return 0;
        if (this->activeItem != NULL && this->activeItem->IsHit(p)) return 0;
        if (bossOccupies(p)) return 0;
        for (int i = 0; i < this->obstacleCount; i++)
        {
            if (this->obstacles[i].IsHit(p)) return 0;
        }
        return 1;
    }

    bool GameManager::randomFreeCell(struct position* out) const
    {
        // try random cells first (works almost immediately while the snake is short)
        for (int k = 0; k < 200; k++)
        {
            struct position p;
            p.X = rand() % GRID_W;
            p.Y = rand() % GRID_H;
            if (IsCellFree(p))
            {
                *out = p;
                return 1;
            }
        }
        // board almost full: scan for an empty cell
        for (int y = 0; y < GRID_H; y++)
        {
            for (int x = 0; x < GRID_W; x++)
            {
                struct position p;
                p.X = x;
                p.Y = y;
                if (IsCellFree(p))
                {
                    *out = p;
                    return 1;
                }
            }
        }
        return 0;   // no empty cell left
    }

    void GameManager::spawnFood()
    {
        struct position p;
        this->food.setEnable(0);   // remove first so the old cell counts as empty
        if (randomFreeCell(&p))
        {
            this->food.spawn(p);
        }
    }

    void GameManager::clearItems()
    {
        for (int i = 0; i < ITEM_TYPE_COUNT; i++)
        {
            this->items[i]->setEnable(0);
        }
        this->activeItem = NULL;
        this->lastItemMsgMs = 0;
        this->speedEffect.deltaMs = 0;
        this->speedEffect.timeLeftMs = 0;
        this->itemWaitMs = ITEM_WAIT_MIN_MS;
    }

    void GameManager::spawnItem(ItemType t)
    {
        if (this->activeItem != NULL)
        {
            this->activeItem->setEnable(0);   // only one item at a time
            this->activeItem = NULL;
        }
        struct position p;
        if (randomFreeCell(&p))
        {
            this->items[t]->spawn(p);
            this->activeItem = this->items[t];
        }
        this->itemWaitMs = ITEM_WAIT_MIN_MS + rand() % ITEM_WAIT_RANGE_MS;
    }

    void GameManager::spawnRandomItem()
    {
        // Golden 35%, Speed Down 25%, Shrink 20%, Poison 20%
        int r = rand() % 100;
        ItemType t = ITEM_POISON;
        if (r < 35)      t = ITEM_GOLDEN;
        else if (r < 60) t = ITEM_SLOW;
        else if (r < 80) t = ITEM_SHRINK;
        spawnItem(t);
    }

    const char* GameManager::getRankFile(GameMode m)
    {
        switch (m)
        {
        case MODE_TIMEATTACK: return "snake_rank_timeattack.txt";
        case MODE_LEVEL:      return "snake_rank_level.txt";
        default:              return "snake_rank_classic.txt";
        }
    }

    void GameManager::loadLeaderboards()
    {
        for (int m = 0; m < MODE_COUNT; m++)
        {
            this->boards[m].load(getRankFile((GameMode)m));
        }
    }

    void GameManager::saveLeaderboards()
    {
        for (int m = 0; m < MODE_COUNT; m++)
        {
            this->boards[m].save(getRankFile((GameMode)m));
        }
    }
}
