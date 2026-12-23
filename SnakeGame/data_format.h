#pragma once
/**
 * @file data_format.h
 * @brief Shared data formats: structs, enums and constants (like cpptank's data_format.h)
 *
 * Everything is inside namespace SnakeGame to avoid name collisions with System:: or other libraries (L11 namespace).
 */

namespace SnakeGame
{
    /**
     * @brief Grid coordinate (in cells, not pixels)
     *
     * Top-left is (0,0); X grows to the right, Y grows downward.
     */
    struct position
    {
        int X;
        int Y;
    };

    /** @brief Snake moving direction */
    enum Direction
    {
        DIR_UP = 0,
        DIR_DOWN,
        DIR_LEFT,
        DIR_RIGHT
    };

    /** @brief Game state (state machine) */
    enum GameState
    {
        STATE_MENU = 0,    ///< start menu: choose mode and difficulty
        STATE_READY,       ///< map loaded, waiting to start
        STATE_RUNNING,     ///< playing
        STATE_PAUSED,      ///< paused
        STATE_LIFELOST,    ///< died but still has lives, waiting to retry (Level mode)
        STATE_STAGECLEAR,  ///< stage cleared, waiting to go to the next stage (Level mode)
        STATE_WIN,         ///< all stages cleared (Level mode)
        STATE_TIMEUP,      ///< time is over (Time Attack mode)
        STATE_GAMEOVER,    ///< crashed with no lives left
        STATE_NAMEENTRY,   ///< the score made the top 10: typing the player name
        STATE_LEADERBOARD  ///< looking at the leaderboards (from the menu)
    };

    /** @brief Game mode chosen in the start menu */
    enum GameMode
    {
        MODE_CLASSIC = 0,  ///< no time limit, border wraps around, one crash ends the game
        MODE_TIMEATTACK,   ///< 90 seconds, border is a wall
        MODE_LEVEL,        ///< 5 stages with maps, 3 lives
        MODE_COUNT         ///< number of modes (not a real mode)
    };

    /** @brief Why the player lost a life (shown on screen) */
    enum DeathReason
    {
        DEATH_NONE = 0,
        DEATH_CRASH,       ///< hit a wall, the border or itself
        DEATH_HIT_BOSS,    ///< head hit the boss
        DEATH_BOSS_WON     ///< the boss ate enough food first
    };

    /** @brief Kinds of special items */
    enum ItemType
    {
        ITEM_GOLDEN = 0,   ///< Golden Apple: length +1, +30
        ITEM_SLOW,         ///< Speed Down: slower for 5 s, +5
        ITEM_SHRINK,       ///< Shrink: length -3 (min 3), +5
        ITEM_POISON,       ///< Poison: length +3, faster for 5 s, -10
        ITEM_TYPE_COUNT    ///< number of item types (not a real item)
    };

    /**
     * @brief A temporary change of the snake speed (from Speed Down or Poison)
     */
    struct SpeedEffect
    {
        int deltaMs;       ///< added to the timer interval (+ = slower, - = faster)
        int timeLeftMs;    ///< remaining time; 0 = no effect
    };

    /** @brief Difficulty: changes the starting speed */
    enum Difficulty
    {
        DIFF_EASY = 0,
        DIFF_NORMAL,
        DIFF_HARD,
        DIFF_COUNT         ///< number of difficulties (not a real difficulty)
    };

    const int GRID_W = 40;                       ///< board width (cells)
    const int GRID_H = 28;                       ///< board height (cells)
    const int CELL_SIZE = 20;                    ///< pixels per cell
    const int MAX_SNAKE_LEN = GRID_W * GRID_H;   ///< max snake length (array size)
    const int MAX_OBSTACLES = 300;               ///< max number of wall cells in one map

    // ---- screen layout (pixels), used by Form1.h ----
    const int BOARD_X = 10;                                  ///< board top-left X
    const int BOARD_Y = 10;                                  ///< board top-left Y
    const int HUD_X = BOARD_X + GRID_W * CELL_SIZE + 20;     ///< info panel X (=830)
}
