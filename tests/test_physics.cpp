#include <iostream>
#include "physics.h"
using namespace std;

int main() {
 char inv[MAX_INVENTORY_CAPACITY] = {'<', ')', '*', '$'};
 int count = 3;
 cout << hasItem(inv, count, '<') << endl; 
 cout << hasItem(inv, count, '*') << endl;  
 cout << hasItem(inv, count, '%') << endl;  
 cout << hasItem(inv, count, '$') << endl;  
  
 char inv2[MAX_INVENTORY_CAPACITY];
 int count2 = 0;
 cout << addItem(inv2, count2, '<') << endl;  
 cout << addItem(inv2, count2, '*') << endl;  
 cout << count2 << endl;                      
 cout << hasItem(inv2, count2, '*') << endl;  
 cout << hasItem(inv2, count2, ')') << endl;  

 for (int i = 0; i < 8; i++) {                   
  addItem(inv2, count2, ')');
 }
 cout << count2 << endl;                      
 cout << addItem(inv2, count2, '$') << endl;  
 cout << count2 << endl;              
 
 char inv3[MAX_INVENTORY_CAPACITY] = {'<', '*', ')', '$'};
 int count3 = 4;
 cout << removeItem(inv3, count3, '*') << endl;  
 cout << count3 << endl;                       
 cout << hasItem(inv3, count3, '*') << endl;    
 cout << hasItem(inv3, count3, '$') << endl;    
 cout << removeItem(inv3, count3, '%') << endl;  
 cout << count3 << endl;                        
 cout << removeItem(inv3, count3, '$') << endl;  
 cout << count3 << endl;                        
 
 int score = 40;
 applyScoreDelta(score, 10);
 cout << score << endl;   
 applyScoreDelta(score, 100);
 cout << score << endl;  
 
 int e = 100, t = 50;
 applyResourceDelta(e, t, -2, -1);
 cout << e << " " << t << endl;   
 e = 90; t = 40;
 applyResourceDelta(e, t, 25, 0);
 cout << e << " " << t << endl;  
 e = 3; t = 2;
 applyResourceDelta(e, t, -4, -3);
 cout << e << " " << t << endl;   
 e = 50; t = 45;
 applyResourceDelta(e, t, 0, 15);
 cout << e << " " << t << endl;
 
 char conn[NUM_FLOORS][ROOMS_PER_FLOOR - 1] = {{'W', ' ', 'D'}, {'D', ' ', 'D'}, {'L', 'W', 'D'},{'W', '#', 'D'}, {'D', 'D', 'W'}};
 char ct = '?';
 cout << isDirectlyConnected(0, 0, 0, 1, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(0, 1, 0, 0, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(2, 0, 2, 1, conn, ct) << " " << ct << endl; 
 cout << isDirectlyConnected(0, 1, 0, 2, conn, ct) << endl;               
 cout << isDirectlyConnected(3, 1, 3, 2, conn, ct) << endl;              
 cout << isDirectlyConnected(0, 0, 0, 2, conn, ct) << endl;               
 cout << isDirectlyConnected(0, 0, 0, 0, conn, ct) << endl;               
 cout << isDirectlyConnected(0, 0, 0, 5, conn, ct) << endl;
 cout << isDirectlyConnected(0, 2, 0, 3, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(3, 2, 3, 3, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(4, 2, 4, 3, conn, ct) << " " << ct << endl;
 
 cout << isDirectlyConnected(0, 0, 1, 0, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(1, 0, 0, 0, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(3, 0, 4, 0, conn, ct) << " " << ct << endl; 
 cout << isDirectlyConnected(2, 0, 3, 0, conn, ct) << endl;               
 cout << isDirectlyConnected(0, 0, 2, 0, conn, ct) << endl;             
 cout << isDirectlyConnected(0, 1, 1, 2, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(1, 2, 0, 1, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(0, 0, 1, 1, conn, ct) << endl;               
 cout << isDirectlyConnected(1, 3, 3, 3, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(3, 3, 4, 3, conn, ct) << " " << ct << endl;  
 cout << isDirectlyConnected(2, 3, 3, 3, conn, ct) << endl;               
 cout << isDirectlyConnected(1, 3, 4, 2, conn, ct) << endl; 
 
 char none[MAX_INVENTORY_CAPACITY] = {};
 char withKey[MAX_INVENTORY_CAPACITY] = {'<'};
 char withCard[MAX_INVENTORY_CAPACITY] = {'$'};
 cout << canTraverse(0, 1, 'D', none, 0, 0, false) << endl;        
 cout << canTraverse(0, 1, 'W', none, 0, 0, false) << endl;       
 cout << canTraverse(1, 0, 'S', none, 0, 0, false) << endl;     
 cout << canTraverse(1, 2, 'A', none, 0, 0, false) << endl;       
 cout << canTraverse(2, 1, 'L', none, 0, 0, false) << endl;      
 cout << canTraverse(2, 1, 'L', withKey, 1, 0, false) << endl;    
 cout << canTraverse(3, 3, 'B', none, 0, 3, false) << endl;      
 cout << canTraverse(3, 3, 'B', withCard, 1, 3, false) << endl;   
 cout << canTraverse(3, 3, 'B', withCard, 1, 0, false) << endl;   
 cout << canTraverse(3, 3, 'B', none, 0, 0, true) << endl;        
 cout << canTraverse(3, 1, '#', none, 0, 0, false) << endl;       
 cout << canTraverse(0, 1, ' ', none, 0, 0, false) << endl;      
 cout << canTraverse(9, 0, 'D', none, 0, 0, false) << endl;
 return 0;
}
