#include <iostream>
#include "simulator.h"
using namespace std;

int main() {
 char conn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] = { {'W', ' ', 'D'}, {'D', ' ', 'D'}, {'L', 'W', 'D'}, {'W', '#', 'D'}, {'D', 'D', 'W'} };
 char inv[MAX_INVENTORY_CAPACITY] = {};
 int f = 0, r = 0, e = 100, t = 50, trips = 3;
 cout << handleMoveCommand(0, 1, f, r, e, t, conn, inv, 0, trips, false) << " " << f << r << " " << e << " " << t << endl; 
 cout << handleMoveCommand(0, 3, f, r, e, t, conn, inv, 0, trips, false) << " " << f << r << " " << e << " " << t << endl; 
 cout << handleMoveCommand(1, 2, f, r, e, t, conn, inv, 0, trips, false) << " " << f << r << " " << e << " " << t << endl; 
 
 char rooms[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {};
 int counts[NUM_FLOORS][ROOMS_PER_FLOOR] = {};
 rooms[0][1][0] = '<';  counts[0][1] = 1;
 rooms[0][3][0] = ')';  rooms[0][3][1] = ')';  counts[0][3] = 2;
 rooms[3][0][0] = '!';  counts[3][0] = 1;
 bool obj[NUM_OBJECTIVES] = {};
 char inv2[MAX_INVENTORY_CAPACITY] = {};
 int invCount2 = 0, sc = 0, e2 = 50, t2 = 40;
 cout << handleCollectCommand('<', 0, 1, e2, t2, sc, rooms, counts[0][1], inv2, invCount2, obj) << " " << e2 << " " << t2 << " " << sc << " " << invCount2 << endl;  
 cout << handleCollectCommand('<', 0, 1, e2, t2, sc, rooms, counts[0][1], inv2, invCount2, obj) << " " << e2 << " " << t2 << " " << sc << " " << invCount2 << endl;  
 cout << handleCollectCommand(')', 0, 3, e2, t2, sc, rooms, counts[0][3], inv2, invCount2, obj) << " " << e2 << " " << t2 << " " << sc << " " << invCount2 << endl;  
 cout << handleCollectCommand(')', 0, 3, e2, t2, sc, rooms, counts[0][3], inv2, invCount2, obj) << " " << e2 << " " << t2 << " " << sc << " " << invCount2 << endl; 
 cout << handleCollectCommand('!', 3, 0, e2, t2, sc, rooms, counts[3][0], inv2, invCount2, obj) << " " << e2 << " " << t2 << " " << sc << " " << invCount2 << endl;  
         
 char rooms2[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {};
 rooms2[2][1][0] = '4';  rooms2[2][1][1] = '*';
 bool obj2[NUM_OBJECTIVES] = {};
 int e3 = 50, t3 = 40, sc3 = 0;
 cout << handleInspectCommand(2, 1, e3, t3, rooms2, 2, obj2, sc3) << " " << e3 << " " << t3 << " " << sc3 << endl; 
 cout << handleInspectCommand(2, 1, e3, t3, rooms2, 2, obj2, sc3) << " " << e3 << " " << t3 << " " << sc3 << endl;  
 cout << handleInspectCommand(0, 0, e3, t3, rooms2, 0, obj2, sc3) << " " << e3 << " " << t3 << " " << sc3 << endl;  
 cout << handleInspectCommand(9, 0, e3, t3, rooms2, 0, obj2, sc3) << " " << e3 << " " << t3 << " " << sc3 << endl;  
 
 char inv4[MAX_INVENTORY_CAPACITY] = {'%', '@', '*'};
 int ic4 = 3, e4 = 50, t4 = 40, sc4 = 0;
 bool obj4[NUM_OBJECTIVES] = {};
 cout << handleUseCommand('%', 0, 0, e4, t4, sc4, inv4, ic4, obj4) << " " << e4 << " " << t4 << " " << sc4 << endl;  
 cout << handleUseCommand('%', 3, 0, e4, t4, sc4, inv4, ic4, obj4) << " " << e4 << " " << t4 << " " << sc4 << endl;  
 cout << handleUseCommand('%', 3, 0, e4, t4, sc4, inv4, ic4, obj4) << " " << e4 << " " << t4 << " " << sc4 << endl; 
 cout << handleUseCommand('@', 2, 2, e4, t4, sc4, inv4, ic4, obj4) << " " << e4 << " " << t4 << " " << sc4 << endl;  
 cout << handleUseCommand('*', 2, 3, e4, t4, sc4, inv4, ic4, obj4) << " " << e4 << " " << t4 << " " << sc4 << " " << ic4 << endl; 
 cout << handleUseCommand('<', 2, 3, e4, t4, sc4, inv4, ic4, obj4) << " " << e4 << " " << t4 << " " << sc4 << endl;  
 
 char rooms5[NUM_FLOORS][ROOMS_PER_FLOOR][MAX_ENTITIES_PER_ROOM] = {};
 rooms5[4][0][0] = '7';  rooms5[4][0][1] = '^';
 int cnt5 = 2, sc5 = 0;
 bool obj5[NUM_OBJECTIVES] = {};
 cout << handleUnlockCabinetCommand("427", 4, 0, obj5, sc5, rooms5, cnt5) << " " << sc5 << " " << cnt5 << endl;  
 obj5[OBJ_CLUE_4] = obj5[OBJ_CLUE_2] = obj5[OBJ_CLUE_7] = true;
 cout << handleUnlockCabinetCommand("999", 4, 0, obj5, sc5, rooms5, cnt5) << " " << sc5 << " " << cnt5 << endl;  
 cout << handleUnlockCabinetCommand("427", 0, 0, obj5, sc5, rooms5, cnt5) << " " << sc5 << " " << cnt5 << endl; 
 cout << handleUnlockCabinetCommand("427", 4, 0, obj5, sc5, rooms5, cnt5) << " " << sc5 << " " << cnt5 << endl;  
 cout << handleUnlockCabinetCommand("427", 4, 0, obj5, sc5, rooms5, cnt5) << " " << sc5 << " " << cnt5 << endl; 
 
bool objE[NUM_OBJECTIVES] = {};
 cout << checkEndConditions(50, 40, objE) << endl; 
 cout << checkEndConditions(0, 40, objE) << endl;  
 cout << checkEndConditions(50, 0, objE) << endl;   
 objE[OBJ_MISSION_WON] = true;
 cout << checkEndConditions(50, 40, objE) << endl;   
 cout << checkEndConditions(0, 0, objE) << endl;     
 return 0;
}
