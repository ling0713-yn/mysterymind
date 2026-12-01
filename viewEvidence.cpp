#include "main.hpp"

void viewEvidence() {
int total = 0;
cout << "\n========== EVIDENCE INVENTORY ==========\n";

for (int i = 0; i < EVIDENCE_COUNT; i++) {
if (evidence[i].collected) {
cout << "\nEvidence ID: " << evidence[i].id << endl;
cout << "Location: " << evidence[i].location << endl;
cout << "Description: " << evidence[i].description << endl;
cout << "----------------------------------------\n";
total++;
}
}

if (total == 0) {
cout << "\nNo evidence collected yet.\n";}
cout << "\nEvidence collected: " << total << "/" << EVIDENCE_COUNT << endl;
}