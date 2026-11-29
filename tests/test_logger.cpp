#include <iostream>
#include "logger.h"
using namespace std;

int main()
{
    char rooms[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {};
    int counts[NUM_FLOORS][ROOMS_PER_FLOOR] = {};
    rooms[0][3][0] = ')';  rooms[0][3][1] = ')';  counts[0][3] = 2;
    char inv[MAX_INVENTORY_CAPACITY] = {'<', '*'};
    bool obj[NUM_OBJECTIVES] = {};
    obj[OBJ_MASTER_KEY] = true;

    cout << saveGameStateToFile("out/savegame.txt", 1, 2, 80, 40, 10, inv, 2, obj, 3, rooms, counts) << endl;  // expect 1

    int f, r, e, t, s, ic, trips;
    char inv2[MAX_INVENTORY_CAPACITY];
    bool obj2[NUM_OBJECTIVES];
    char rooms2[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
    int counts2[NUM_FLOORS][ROOMS_PER_FLOOR];

    cout << loadGameStateFromFile("out/savegame.txt", f, r, e, t, s, inv2, ic, obj2, trips, rooms2, counts2)
         << " " << f << r << " " << e << " " << t << " " << s << " " << ic << " " << trips
         << " " << counts2[0][3] << " " << obj2[OBJ_MASTER_KEY] << endl;   // expect 1 12 80 40 10 2 3 2 1

    writeGameSummaryReport("out/game_summary.txt", 10, 80, 40, obj, false);
    cout << loadGameStateFromFile("out/nope.txt", f, r, e, t, s, inv2, ic, obj2, trips, rooms2, counts2) << endl;  // error message, then 0
    return 0;
}
