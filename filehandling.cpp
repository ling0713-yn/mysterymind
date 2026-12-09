#include "main.hpp"

// Member 4 - Accusation, Evaluation and Progress Management System
// filehandling.cpp : saveGame(), loadGame()
//
// progress.txt format, one number per line, in this order:
//   currentCase
//   interviewed[0..3]
//   evidence[0..5].collected
//   contradiction[0..1]
//   score

// Programmer :LI YIXUAN (26106121)
// Purpose    : Saves the current investigation progress (case,
//              interviews, evidence, contradictions, score) to
//              progress.txt.
void saveGame() {
    // nothing to save if no case has been started
    if (currentCase != 2 && currentCase != 3) {
        cout << "\nNo active investigation to save.\n";
        return;
    }

    ofstream file("progress.txt");
    if (!file) {
        cout << "\nUnable to save investigation.\n";
        return;
    }

    file << currentCase << endl;

    for (int i = 0; i < SUSPECT_COUNT; i++) {
        file << interviewed[i] << endl;
    }
    for (int i = 0; i < EVIDENCE_COUNT; i++) {
        file << evidence[i].collected << endl;
    }
    for (int i = 0; i < CONTRADICTION_COUNT; i++) {
        file << contradiction[i] << endl;
    }

    file << score << endl;

    if (!file) {
        cout << "\nError writing investigation progress.\n";
        return;
    }
    file.close();

    cout << "\nInvestigation saved successfully!\n";
    cout << "Saved case: " << caseTitle << endl;
}

// Programmer : LI YIXUAN (26106121)
// Purpose    : Reads progress.txt, checks that the data is valid and
//              restores the saved investigation. Returns true if the
//              load succeeded, false otherwise.
bool loadGame() {
    ifstream file("progress.txt");
    if (!file) {
        cout << "\nNo saved investigation found.\n";
        return false;
    }
// put the file data into temp variables first, check it is ok, then change the game data
    int savedCase = 0;
    int savedScore = 0;
    bool savedInterviewed[SUSPECT_COUNT];
    bool savedCollected[EVIDENCE_COUNT];
    bool savedContradiction[CONTRADICTION_COUNT];

    file >> savedCase;
    if (!file || (savedCase != 2 && savedCase != 3)) {
        cout << "\nInvalid saved investigation.\n";
        return false;
    }

    for (int i = 0; i < SUSPECT_COUNT; i++) {
        file >> savedInterviewed[i];
    }
    for (int i = 0; i < EVIDENCE_COUNT; i++) {
        file >> savedCollected[i];
    }
    for (int i = 0; i < CONTRADICTION_COUNT; i++) {
        file >> savedContradiction[i];
    }
    file >> savedScore;

    if (!file || savedScore < 0 || savedScore > 100) {
        cout << "\nSave file is incomplete or corrupted.\n";
        return false;
    }
    file.close();
// if the file is ok, set up the case first, then put the saved progress back 
    initializeCase(savedCase);

    for (int i = 0; i < SUSPECT_COUNT; i++) {
        interviewed[i] = savedInterviewed[i];
    }
    for (int i = 0; i < EVIDENCE_COUNT; i++) {
        evidence[i].collected = savedCollected[i];
    }
    for (int i = 0; i < CONTRADICTION_COUNT; i++) {
        contradiction[i] = savedContradiction[i];
    }
    score = savedScore;

    cout << "\nInvestigation loaded successfully!\n";
    cout << "Current case: " << caseTitle << endl;
    return true;
}
