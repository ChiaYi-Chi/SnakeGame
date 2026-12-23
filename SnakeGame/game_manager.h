#pragma once
/**
 * @file game_manager.h
 * @brief Game controller: menu, game modes, stages, lives, snake, food, walls and score
 */
#include "data_format.h"
#include "game_object.h"
#include "snake.h"
#include "stage.h"
#include "item.h"
#include "ai_snake.h"
#include "leaderboard.h"

namespace SnakeGame
{
    /**
     * @brief Game controller (Composition / has-a: GameManager HAS a snake, food and obstacles, L11)
     *
     * Form1 only does three things:
     * 1. keyboard event -> changeDirection() / start() / backdoor functions
     * 2. timer1_Tick -> tickClock() + update()
     * 3. plot_HMI -> read data with getters and draw it
     *
     * Modes:
     * - Classic: border wraps around, level up every 50 points, one crash ends the game
     * - Time Attack: 90 seconds, border is a wall, one crash ends the game
     * - Level: 3 stages with maps + a boss stage, eat the target number of foods, 3 lives
 *
 * Boss stage: race the AI snake to the target number of foods.
 * Your head hits the boss -> you lose a life. The boss hits you / a wall / itself -> it is
 * knocked out for 3 seconds. The boss reaches the target first -> you lose a life and
 * both counters start again.
     */
    class GameManager
    {
    public:
        static const int LEVEL_LIVES = 3;        ///< lives in Level mode (other modes have 1)
        static const int CLEAR_BONUS = 50;       ///< clear bonus = CLEAR_BONUS * stage number * lives left
        static const int ITEM_WAIT_MIN_MS = 6000;    ///< shortest wait before the next item appears
        static const int ITEM_WAIT_RANGE_MS = 4000;  ///< + random 0 .. 4 s
        static const int ITEM_MSG_MS = 2000;         ///< how long "Got: ..." is shown
        static const int BOSS_STUN_MS = 3000;        ///< boss knocked out for 3 seconds
        static const int SCORE_PER_LEVEL = 50;   ///< Classic / Time Attack: level up every 50 points
        static const int MAX_LEVEL = 10;         ///< Classic / Time Attack: highest speed level
        static const int LEVEL_SPEEDUP = 8;      ///< ms faster per speed level
        static const int MIN_INTERVAL = 50;      ///< fastest ms per step
        static const int TIME_LIMIT_MS = 90000;  ///< Time Attack: 90 seconds

        GameManager();
        ~GameManager();

        // ---------- menu ----------
        void backToMenu();                    ///< go to the start menu
        void menuMove(int dy);                ///< select the previous (-1) / next (+1) mode
        void menuChangeDifficulty(int dx);    ///< easier (-1) / harder (+1)
        void showLeaderboards();              ///< menu -> leaderboard screen (Left/Right change the mode)

        // ---------- name entry (after a top-10 score) ----------
        void nameAddChar(char c);             ///< type one character (letters, digits, space, - _ .)
        void nameBackspace();                 ///< delete the last character
        void nameConfirm();                   ///< save the score with the typed name ("Player" if empty)
        void nameSkip();                      ///< do not save the score

        // ---------- game flow ----------
        void newGame();                       ///< start the selected mode from the beginning (state READY)
        void start();                         ///< Space / Enter: go to the next state
        void togglePause();                   ///< pause <-> resume
        void changeDirection(Direction d);    ///< direction key (moves the cursor in the menu)
        void tickClock(int elapsedMs);        ///< real time since the last tick (clock, item life, speed effect)
        void update();                        ///< called once per timer tick: move + collision + score

        // ---------- backdoor keys (L11: setup some backdoor keys to speed up the test) ----------
        void cheatGrow(int n);                ///< grow n segments
        void cheatToggleInvincible();         ///< invincible mode (pass through walls, body, obstacles)
        void cheatSkip();                     ///< Level mode: clear stage / other modes: level up
        void cheatSpawnItem();                ///< spawn the next kind of item (cycles through all kinds)
        void cheatTimeAlmostUp();             ///< Time Attack: only 5 seconds left
        void cheatStunBoss();                 ///< knock out the boss now

        // ---------- getters (const member functions: never change data) ----------
        GameState getState() const;
        GameMode getMode() const;
        Difficulty getDifficulty() const;
        int getMenuIndex() const;             ///< selected mode in the menu
        int getScore() const;
        int getHighScore() const;             ///< best score of the current mode (first place)
        int getHighScore(GameMode m) const;   ///< best score of mode m
        const Leaderboard& getLeaderboard(GameMode m) const;
        GameMode getViewMode() const;         ///< which leaderboard the leaderboard screen shows
        const char* getTypedName() const;     ///< name typed so far
        int getPendingRank() const;           ///< rank (0 = first) the score will get, during name entry
        int getLastRank() const;              ///< rank of the score just saved, -1 if none
        GameState getFinalState() const;      ///< GAMEOVER / WIN / TIMEUP that comes after the name entry
        int getLives() const;
        int getSpeedLevel() const;            ///< Classic / Time Attack speed level (1 .. MAX_LEVEL)
        int getTimeLeftMs() const;            ///< Time Attack: remaining time
        int getStageNumber() const;           ///< Level mode: 1 .. STAGE_COUNT (for display)
        const char* getStageName() const;
        int getFoodEaten() const;             ///< Level mode: foods eaten in this stage
        int getFoodTarget() const;            ///< Level mode: foods needed to clear this stage
        int getLastClearBonus() const;        ///< bonus points from the last cleared stage
        int getTimerInterval() const;         ///< current timer1 Interval (ms)
        bool IsInvincible() const;
        bool IsNewRecord() const;             ///< new high score in this game?
        const Snake& getSnake() const;
        const Food& getFood() const;
        const Item* getActiveItem() const;    ///< item on the board, or NULL
        const struct SpeedEffect& getSpeedEffect() const;
        const Item* getLastItem() const;      ///< last item eaten (for the "Got: ..." message)
        int getLastItemMsgMs() const;         ///< > 0 while the message should be shown
        int getObstacleCount() const;
        const Obstacle& getObstacle(int i) const;
        bool HasBoss() const;                 ///< is this a boss stage
        const AISnake& getBoss() const;       ///< the boss (draw it only if IsEnable())
        int getBossFood() const;              ///< foods eaten by the boss in this race
        int getBossStunMs() const;            ///< > 0 while the boss is knocked out
        DeathReason getDeathReason() const;   ///< why the last life was lost

        static const char* getModeName(GameMode m);          ///< "Classic", "Time Attack", "Level Mode"
        static const char* getDifficultyName(Difficulty d);  ///< "Easy", "Normal", "Hard"

        void saveLeaderboards();              ///< write all leaderboards to their files

    private:
        Snake snake;                          ///< the player
        Food food;                            ///< normal food
        GoldenApple golden;                   ///< the four special items (composition)
        SpeedDownItem slowItem;
        ShrinkItem shrinkItem;
        PoisonItem poisonItem;
        Item* items[ITEM_TYPE_COUNT];         ///< base-class pointers to the four items (polymorphism)
        Item* activeItem;                     ///< item on the board, or NULL
        const Item* lastItem;
        int lastItemMsgMs;
        struct SpeedEffect speedEffect;
        int itemWaitMs;                       ///< time until the next item appears
        int nextCheatItem;                    ///< which item the B key spawns next

        AISnake boss;                         ///< computer-controlled rival (boss stage)
        bool bossActive;                      ///< this stage has a boss
        int bossFood;
        int bossStunMs;
        int bossMoveAcc;                      ///< boss speed: moves when this reaches 100
        DeathReason deathReason;
        Obstacle obstacles[MAX_OBSTACLES];    ///< wall cells of the current map
        int obstacleCount;

        GameState state;
        GameMode mode;
        Difficulty difficulty;
        int menuIndex;
        int stageIndex;                       ///< Level mode: 0 .. STAGE_COUNT-1
        int speedLevel;                       ///< Classic / Time Attack
        int timeLeftMs;                       ///< Time Attack
        int lives;
        int score;
        Leaderboard boards[MODE_COUNT];       ///< one top-10 list per mode
        GameMode viewMode;                    ///< leaderboard screen: which mode
        GameState finalState;                 ///< state to show after the name entry
        char typedName[NAME_LEN + 1];         ///< name being typed (C string)
        int typedLen;
        int lastRank;
        int foodEaten;
        int lastClearBonus;
        bool invincible;
        bool newRecord;

        void loadStage(int index);            ///< Level mode: build walls, place snake and food
        void loadOpenField();                 ///< Classic / Time Attack: empty map, snake in the center
        void clearObstacles();
        void respawnSnake();                  ///< put the snake back at the start cell
        void loseLife(DeathReason reason);
        void respawnBoss();
        void stunBoss();
        void updateBoss();                    ///< boss thinks and moves (part of update())
        bool bossOccupies(struct position p) const;   ///< is p on the (awake) boss
        void stageClear();
        void checkLevelUp();                  ///< Classic / Time Attack speed level
        void endGame(GameState endState);     ///< GAMEOVER / WIN / TIMEUP: ask for a name if top 10

        bool IsInside(struct position p) const;        ///< is p inside the board
        bool IsCellFree(struct position p) const;      ///< is cell p empty
        bool randomFreeCell(struct position* out) const;   ///< pick a random empty cell (returned via pointer, L8)
        void spawnFood();
        void clearItems();                    ///< remove the item and the speed effect
        void spawnItem(ItemType t);
        void spawnRandomItem();
        void loadLeaderboards();
        static const char* getRankFile(GameMode m);   ///< file name of the leaderboard of mode m
    };
}
