#include "logger.h"
#include "util.h"
#include <fstream>
#include <iostream>
#include <iomanip>
using namespace std;

// File persistence for savegame.txt and game_summary.txt using primitive variables


static bool readLabel(ifstream& in, const char* expected)
{
    char word[MAX_NAME_LEN];
    in >> setw(MAX_NAME_LEN) >> word;
    return in && stringEquals(word, expected);
}


static bool readIntField(ifstream& in, const char* label, int& value)
{
    return readLabel(in, label) && (in >> value);
}

bool saveGameStateToFile(const char* filename,
                         int playerFloor, int playerRoom,
                         int energy, int time, int score,
                         const char inventory[MAX_INVENTORY_CAPACITY], int inventoryCount,
                         const bool objectives[NUM_OBJECTIVES], int emergencyTripsLeft,
                         const char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                         const int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    if (inventoryCount < 0 || inventoryCount > MAX_INVENTORY_CAPACITY)
    {
        cout << "Invalid inventory count." << endl;
        return false;
    }

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            if (entityCounts[f][r] < 0 || entityCounts[f][r] > MAX_ENTITIES_PER_ROOM)
            {
                cout << "Invalid room entity count." << endl;
                return false;
            }
        }
    }

    ofstream out(filename);
    if (!out.is_open())
    {
        cout << "Error opening file: " << filename << endl;
        return false;
    }

    out << "PLAYER_FLOOR " << playerFloor << '\n';
    out << "PLAYER_ROOM " << playerRoom << '\n';
    out << "ENERGY " << energy << '\n';
    out << "TIME " << time << '\n';
    out << "SCORE " << score << '\n';
    out << "EMERGENCY_TRIPS " << emergencyTripsLeft << '\n';
    out << "INVENTORY_COUNT " << inventoryCount << '\n';

    out << "INVENTORY";
    for (int i = 0; i < inventoryCount; i++)
    {
        out << " " << inventory[i];
    }
    out << '\n';

    out << "OBJECTIVES";
    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        out << " " << objectives[i];
    }
    out << '\n';

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            if (entityCounts[f][r] > 0)
            {
                out << "ROOM " << f << " " << r << " " << entityCounts[f][r];
                for (int i = 0; i < entityCounts[f][r]; i++)
                {
                    out << " " << roomEntities[f][r][i];
                }
                out << '\n';
            }
        }
    }

    out.close();
    return !out.fail();
}

bool loadGameStateFromFile(const char* filename,
                           int& playerFloor, int& playerRoom,
                           int& energy, int& time, int& score,
                           char inventory[MAX_INVENTORY_CAPACITY], int& inventoryCount,
                           bool objectives[NUM_OBJECTIVES], int& emergencyTripsLeft,
                           char roomEntities[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM],
                           int entityCounts[NUM_FLOORS][ROOMS_PER_FLOOR])
{
    ifstream in(filename);
    if (!in.is_open())
    {
        cout << "Error opening file: " << filename << endl;
        return false;
    }

    // Everything is read into temporary variables first, so a corrupt file
    // never leaves the real game state half-changed.
    int tmpFloor = 0, tmpRoom = 0, tmpEnergy = 0, tmpTime = 0;
    int tmpScore = 0, tmpTrips = 0, tmpCount = 0;
    char tmpInv[MAX_INVENTORY_CAPACITY];
    bool tmpObj[NUM_OBJECTIVES];
    char tmpEnt[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int tmpCounts[NUM_FLOORS][ROOMS_PER_FLOOR];

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            tmpCounts[f][r] = 0;
        }
    }

    if (!readIntField(in, "PLAYER_FLOOR", tmpFloor) ||
        !readIntField(in, "PLAYER_ROOM", tmpRoom) ||
        !readIntField(in, "ENERGY", tmpEnergy) ||
        !readIntField(in, "TIME", tmpTime) ||
        !readIntField(in, "SCORE", tmpScore) ||
        !readIntField(in, "EMERGENCY_TRIPS", tmpTrips) ||
        !readIntField(in, "INVENTORY_COUNT", tmpCount))
    {
        cout << "Corrupt save file." << endl;
        return false;
    }

    if (tmpCount < 0 || tmpCount > MAX_INVENTORY_CAPACITY || !readLabel(in, "INVENTORY"))
    {
        cout << "Corrupt save file." << endl;
        return false;
    }

    for (int i = 0; i < tmpCount; i++)
    {
        if (!(in >> tmpInv[i]))
        {
            cout << "Corrupt save file." << endl;
            return false;
        }
    }

    if (!readLabel(in, "OBJECTIVES"))
    {
        cout << "Corrupt save file." << endl;
        return false;
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        int value = 0;
        if (!(in >> value) || (value != 0 && value != 1))
        {
            cout << "Corrupt save file." << endl;
            return false;
        }
        tmpObj[i] = (value == 1);
    }

  
    char word[MAX_NAME_LEN];
    while (in >> setw(MAX_NAME_LEN) >> word)
    {
        int f = 0, r = 0, n = 0;
        if (!stringEquals(word, "ROOM") || !(in >> f >> r >> n) ||
            f < 0 || f >= NUM_FLOORS ||
            r < 0 || r >= ROOMS_PER_FLOOR ||
            n < 0 || n > MAX_ENTITIES_PER_ROOM)
        {
            cout << "Corrupt save file." << endl;
            return false;
        }

        for (int i = 0; i < n; i++)
        {
            if (!(in >> tmpEnt[f][r][i]))
            {
                cout << "Corrupt save file." << endl;
                return false;
            }
        }
        tmpCounts[f][r] = n;
    }

    if (tmpFloor < 0 || tmpFloor >= NUM_FLOORS ||
        tmpRoom < 0 || tmpRoom >= ROOMS_PER_FLOOR ||
        tmpEnergy < 0 || tmpEnergy > MAX_ENERGY ||
        tmpTime < 0 || tmpTime > MAX_TIME ||
        tmpTrips < 0)
    {
        cout << "Corrupt save file." << endl;
        return false;
    }

    
    playerFloor = tmpFloor;
    playerRoom = tmpRoom;
    energy = tmpEnergy;
    time = tmpTime;
    score = tmpScore;
    emergencyTripsLeft = tmpTrips;
    inventoryCount = tmpCount;

    for (int i = 0; i < inventoryCount; i++)
    {
        inventory[i] = tmpInv[i];
    }

    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        objectives[i] = tmpObj[i];
    }

    for (int f = 0; f < NUM_FLOORS; f++)
    {
        for (int r = 0; r < ROOMS_PER_FLOOR; r++)
        {
            entityCounts[f][r] = tmpCounts[f][r];
            for (int i = 0; i < tmpCounts[f][r]; i++)
            {
                roomEntities[f][r][i] = tmpEnt[f][r][i];
            }
        }
    }

    return true;
}

void writeGameSummaryReport(const char* filename,
                            int score, int remainingEnergy, int remainingTime,
                            const bool objectives[NUM_OBJECTIVES], bool victory)
{
    ofstream out(filename);
    if (!out.is_open())
    {
        cout << "Error opening file: " << filename << endl;
        return;
    }

    out << "THE LAST TRAIN - GAME SUMMARY\n";
    out << (victory ? "Result: VICTORY\n" : "Result: DEFEAT\n");
    out << "Final Score: " << score << '\n';
    out << "Remaining Energy: " << remainingEnergy << '\n';
    out << "Remaining Time: " << remainingTime << '\n';

    static const char* const labels[NUM_OBJECTIVES] = {
        "Master Key",
        "Clue 4",
        "Clue 2",
        "Clue 7",
        "Cabinet unlocked",
        "Train Key",
        "Fuse collected",
        "Fuse installed",
        "Lift Pass",
        "Lift 2 active",
        "Passenger rescued",
        "Cat carrier",
        "Cat secured",
        "Train prepared",
        "Mission won",
        "Mission failed"
    };

    int completed = 0;
    for (int i = 0; i < NUM_OBJECTIVES; i++)
    {
        out << (objectives[i] ? "[X] " : "[ ] ") << labels[i] << '\n';
        if (objectives[i])
        {
            completed++;
        }
    }

    out << "Objectives completed: " << completed << " / " << NUM_OBJECTIVES << '\n';
    out.close();
}
