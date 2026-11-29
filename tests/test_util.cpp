#include <iostream>
#include "util.h"
using namespace std;

int main() {
 cout << clampInt(150, 0, 100) << endl; 
 cout << clampInt(-5, 0, 100) << endl;  
 cout << clampInt(60, 0, 100) << endl; 
 cout << stringEquals("move", "move") << endl; 
 cout << stringEquals("move", "mode") << endl;  
 cout << stringEquals("move", "moves") << endl;
 cout << stringEquals("move", "mov") << endl;
 
 char s1[] = "  hello  ";
 trimWhitespace(s1);
 cout << "[" << s1 << "]" << endl;
 char s2[] = "move 2 3";
 trimWhitespace(s2);
 cout << "[" << s2 << "]" << endl;
 char s3[] = "\t abc\n";
 trimWhitespace(s3);
 cout << "[" << s3 << "]" << endl;
 char s4[] = "     ";
 trimWhitespace(s4);
 cout << "[" << s4 << "]" << endl;
 printHeader("THE LAST TRAIN");
 clearScreen();
 cout << "Screen was cleared" << endl;
 return 0;
}
