/**
 * @file leaderboard.cpp
 * @brief Leaderboard implementation: bubble sort and file I/O
 */
#include "pch.h"
#pragma warning(disable : 4996)   // allow fopen / sscanf / strncpy in MSVC
#include <stdio.h>
#include <string.h>
#include "leaderboard.h"

namespace SnakeGame
{
    Leaderboard::Leaderboard()
    {
        clear();
    }

    void Leaderboard::clear()
    {
        this->count = 0;
        for (int i = 0; i < MAX_ENTRIES; i++)
        {
            this->entries[i].name[0] = '\0';
            this->entries[i].score = 0;
        }
    }

    void Leaderboard::load(const char* fileName)
    {
        clear();
        FILE* pFile = fopen(fileName, "r");
        if (pFile == NULL)
        {
            return;   // no file yet: empty leaderboard
        }

        char line[100];
        while (this->count < MAX_ENTRIES && fgets(line, sizeof(line), pFile) != NULL)
        {
            int score = 0;
            char name[NAME_LEN + 1];
            name[0] = '\0';
            // "%12[^\r\n]" = up to 12 characters until the end of the line (names may contain spaces)
            if (sscanf(line, "%d %12[^\r\n]", &score, name) == 2 && score > 0)
            {
                strncpy(this->entries[this->count].name, name, NAME_LEN);
                this->entries[this->count].name[NAME_LEN] = '\0';
                this->entries[this->count].score = score;
                this->count++;
            }
        }
        fclose(pFile);

        bubbleSort();   // in case the file was edited by hand
    }

    void Leaderboard::save(const char* fileName) const
    {
        FILE* pFile = fopen(fileName, "w");
        if (pFile == NULL)
        {
            return;
        }
        for (int i = 0; i < this->count; i++)
        {
            fprintf(pFile, "%d %s\n", this->entries[i].score, this->entries[i].name);
        }
        fclose(pFile);
    }

    void Leaderboard::bubbleSort()
    {
        // bubble sort: after pass i, the smallest i+1 scores are at the end.
        // Only swap when strictly smaller, so equal scores keep their order (older first).
        for (int i = 0; i < this->count - 1; i++)
        {
            for (int j = 0; j < this->count - 1 - i; j++)
            {
                if (this->entries[j].score < this->entries[j + 1].score)
                {
                    struct ScoreEntry temp = this->entries[j];
                    this->entries[j] = this->entries[j + 1];
                    this->entries[j + 1] = temp;
                }
            }
        }
    }

    bool Leaderboard::IsQualified(int score) const
    {
        if (score <= 0)
        {
            return 0;
        }
        if (this->count < MAX_ENTRIES)
        {
            return 1;
        }
        return score > this->entries[MAX_ENTRIES - 1].score;
    }

    int Leaderboard::getRankOf(int score) const
    {
        int rank = 0;
        while (rank < this->count && this->entries[rank].score >= score)
        {
            rank++;   // a new score goes after older equal scores
        }
        return rank;
    }

    int Leaderboard::insert(const char* name, int score)
    {
        if (!IsQualified(score))
        {
            return -1;
        }

        // put it at the end (if the list is full, it replaces the last one)
        int i = this->count;
        if (i == MAX_ENTRIES)
        {
            i = MAX_ENTRIES - 1;
        }
        else
        {
            this->count++;
        }
        strncpy(this->entries[i].name, name, NAME_LEN);
        this->entries[i].name[NAME_LEN] = '\0';
        this->entries[i].score = score;

        // move it up while the one above has a lower score (one bubble pass)
        while (i > 0 && this->entries[i - 1].score < this->entries[i].score)
        {
            struct ScoreEntry temp = this->entries[i - 1];
            this->entries[i - 1] = this->entries[i];
            this->entries[i] = temp;
            i--;
        }
        return i;
    }

    int Leaderboard::getCount() const
    {
        return this->count;
    }

    const struct ScoreEntry& Leaderboard::getEntry(int i) const
    {
        if (i < 0) i = 0;
        if (i >= MAX_ENTRIES) i = MAX_ENTRIES - 1;
        return this->entries[i];
    }

    int Leaderboard::getBest() const
    {
        if (this->count == 0)
        {
            return 0;
        }
        return this->entries[0].score;
    }
}
