#pragma once
/**
 * @file leaderboard.h
 * @brief Top-10 leaderboard of one game mode, saved to a text file
 */

namespace SnakeGame
{
    const int NAME_LEN = 12;   ///< longest player name (characters)

    /**
     * @brief One line of the leaderboard (struct, L3)
     */
    struct ScoreEntry
    {
        char name[NAME_LEN + 1];   ///< player name (C string)
        int score;
    };

    /**
     * @brief Top-10 list of one game mode
     *
     * The entries are kept sorted from high to low score.
     * File format (one entry per line): "<score> <name>"
     */
    class Leaderboard
    {
    public:
        static const int MAX_ENTRIES = 10;   ///< keep the top 10

        Leaderboard();

        void clear();                          ///< remove all entries
        void load(const char* fileName);       ///< read the file (missing file = empty list), then sort
        void save(const char* fileName) const; ///< write all entries to the file

        bool IsQualified(int score) const;     ///< would this score enter the top 10?
        int getRankOf(int score) const;        ///< index (0 = first) a new score would get

        /**
         * @brief Add a new score (only if it qualifies)
         * @return index of the new entry (0 = first), or -1 if it did not qualify
         */
        int insert(const char* name, int score);

        int getCount() const;                         ///< number of entries (0 .. 10)
        const struct ScoreEntry& getEntry(int i) const;  ///< entry i (0 = best)
        int getBest() const;                          ///< best score, 0 if empty

    private:
        struct ScoreEntry entries[MAX_ENTRIES];   ///< array of structs (L7)
        int count;

        void bubbleSort();   ///< sort entries from high to low score (bubble sort, L7)
    };
}
