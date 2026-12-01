#include "main.hpp"
void viewSuspects() {

cout << "\n========== SUSPECT LIST ==========\n";
cout << left << setw(6) << "ID" << setw(15) << "Name" << setw(25) << "Occupation" << "Status" << endl;
cout << string(65, '-') << endl;

for (int i = 0; i < SUSPECT_COUNT; i++) {

cout << left << setw(6) << suspects[i].id << setw(15) << suspects[i].name << setw(25) << suspects[i].occupation;

if (interviewed[i]) {
cout << "Interviewed"; }

else {
cout << "Pending"; }
cout << endl; }

}
