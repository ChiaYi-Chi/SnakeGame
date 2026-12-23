#pragma once
/**
 * @file stage.h
 * @brief Stage data for the stage mode (map, target, speed)
 *
 * Every map is a 2D char array (L7 Array):
 * '#' = wall, '.' = empty, 'S' = player start (moves right),
 * 'B' = boss start (moves left). A map with a 'B' is a boss stage.
 */
#include "data_format.h"

namespace SnakeGame
{
    const int STAGE_COUNT = 4;   ///< number of stages

    /**
     * @brief Data of one stage
     */
    struct StageInfo
    {
        const char* name;            ///< stage name shown on screen
        int target;                  ///< foods needed to clear the stage
        int interval;                ///< timer interval (ms per step)
        const char* map[GRID_H];     ///< map rows, each row has GRID_W chars
    };

    /**
     * @brief Read-only access to all stages (only static members, L11)
     *
     * No object is needed: call StageLibrary::getStage(i) directly.
     */
    class StageLibrary
    {
    public:
        static int getStageCount();                       ///< number of stages
        static const StageInfo& getStage(int index);      ///< stage data (index 0 .. STAGE_COUNT-1)
        static bool IsWall(int index, int x, int y);      ///< is (x,y) a wall in stage index
        static struct position getStart(int index);       ///< snake start cell of stage index
        static bool HasBoss(int index);                   ///< does stage index have a boss ('B' in the map)
        static struct position getBossStart(int index);   ///< boss start cell of stage index

    private:
        static struct position findChar(int index, char c);   ///< first cell with char c, or (-1,-1)
        static const StageInfo stages[STAGE_COUNT];       ///< the stage table
    };
}
