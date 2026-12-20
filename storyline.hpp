// Declares the case management functions so other files can access them.
#ifndef STORYLINE_HPP
#define STORYLINE_HPP
#include "main.hpp"
Suspect suspects[SUSPECT_COUNT];
Evidence evidence[EVIDENCE_COUNT];

bool interviewed[SUSPECT_COUNT] = {};
bool contradiction[CONTRADICTION_COUNT] = {};

int currentCase = 0;
int correctSuspect = 0;
int score = 0;

string caseTitle;
string caseLocation;
string caseTime;
string caseBriefing;

void selectCase();
void initializeCase(int caseNumber);
void resetGame();
void showBriefing();
#endif