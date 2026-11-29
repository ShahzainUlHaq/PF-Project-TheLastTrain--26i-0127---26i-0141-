#include <iostream>
#include "simulator.h"
using namespace std;

int main() {
 char conn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] = { {'W', ' ', 'D'}, {'D', ' ', 'D'}, {'L', 'W', 'D'}, {'W', '#', 'D'}, {'D', 'D', 'W'} };
 char rooms[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {};
 int counts[NUM_FLOORS][ROOMS_PER_FLOOR] = {};
 rooms[0][0][0] = '4'; rooms[0][1][0] = '<'; counts[0][1] = 1;  counts[0][0] = 1;
 char inv[MAX_INVENTORY_CAPACITY] = {};
 int ic = 0, f = 0, r = 0, e = 100, t = 50, s = 0, trips = 0;
 bool obj[NUM_OBJECTIVES] = {};
 runSimulation(f, r, e, t, s, inv, ic, obj, trips, conn, rooms, counts);
 cout << "FINAL " << e << " " << t << " " << s << endl;
 return 0;
}
