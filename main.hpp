#ifndef MAIN_HPP
#define MAIN_HPP
// Contains common libraries, constants,structures,sharedvariables and main function declarations.
#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

const int SUSPECT_COUNT = 4;
const int EVIDENCE_COUNT = 6;
const int CONTRADICTION_COUNT = 2;

struct Suspect {
    string id;
    string name;
    string occupation;
    string statement;
};

struct Evidence {
    string id;
    string location;
    string description;
    bool collected;
};

// Shared variables
extern Suspect suspects[SUSPECT_COUNT];
extern Evidence evidence[EVIDENCE_COUNT];

extern bool interviewed[SUSPECT_COUNT];
extern bool contradiction[CONTRADICTION_COUNT];

extern int currentCase;
extern int correctSuspect;
extern int score;

extern string caseTitle;
extern string caseLocation;
extern string caseTime;
extern string caseBriefing;

// Main system
int getChoice();
void pauseScreen();
void mainMenu();
void investigationMenu();


#endif