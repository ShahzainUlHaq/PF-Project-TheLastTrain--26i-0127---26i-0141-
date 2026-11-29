#include <iostream>
#include "level.h"
using namespace std;

int main() {
 int f, r, e, t, s, ic, trips;
 char inv[MAX_INVENTORY_CAPACITY];
 bool obj[NUM_OBJECTIVES];
 cout << loadInitialState("data/initial-state.txt", f, r, e, t, s, inv, ic, obj, trips) << " " << e << " " << t << " " << s << " " << ic << " " << trips << endl;  
 cout << loadInitialState("data/nope.txt", f, r, e, t, s, inv, ic, obj, trips) << endl;  
 
 char conn[NUM_FLOORS][ROOMS_PER_FLOOR - 1];
 char rooms[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM];
 int counts[NUM_FLOORS][ROOMS_PER_FLOOR];
 cout << loadBuildingMap("data/building.txt", conn, rooms, counts) << endl;   // expect 1
 for (int f = 0; f < NUM_FLOORS; f++) {
  cout << "F" << f + 1 << " conn: ";
  for (int r = 0; r < ROOMS_PER_FLOOR - 1; r++) {
   cout << "[" << conn[f][r] << "]"; 
  }
  cout << endl;
  for (int r = 0; r < ROOMS_PER_FLOOR; r++) {
   cout << "  F" << f + 1 << "-R" << r + 1 << ":";
   for (int k = 0; k < counts[f][r]; k++) {
    cout << " " << rooms[f][r][k]; 
   }
   cout << endl;
  }
 }
 
 cout << validateStartingRoom(0, 0, conn) << endl;   
 cout << validateStartingRoom(4, 1, conn) << endl;   
 cout << validateStartingRoom(5, 0, conn) << endl;   
 cout << validateStartingRoom(0, 9, conn) << endl;   
 cout << getEntityName('<') << " | " << getEntityName('@') << " | " << getEntityName('?') << endl; 
 return 0;
}
