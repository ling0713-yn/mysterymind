#include "main.hpp"
#include "storyline.hpp"
#include "filehandling.hpp"
// Programmer: Li Yi Xuan 26106121
// Saves the investigation progress to progress.txt and loads it back.

void saveGame() {

    ofstream file("progress.txt");

    if (!file) {

        cout << "\nUnable to save investigation.\n";
        return;
    }

    // Save current case
    file << currentCase << endl;

    // Save interviewed suspects
    for (int i = 0; i < SUSPECT_COUNT; i++) {

        file << interviewed[i] << endl;
    }

    // Save collected evidence
    for (int i = 0; i < EVIDENCE_COUNT; i++) {

        file << evidence[i].collected << endl;
    }

    // Save discovered contradictions
    for (int i = 0; i < CONTRADICTION_COUNT; i++) {

        file << contradiction[i] << endl;
    }

    // Save score
    file << score << endl;

    if (!file) {
        cout << "\nError writing investigation progress.\n";
        return;
    }

    file.close();

    cout << "\nInvestigation saved successfully!\n";
    cout << "Saved case: " << caseTitle << endl;
}

bool loadGame() {

    ifstream file("progress.txt");

    if (!file) {

        cout << "\nNo saved investigation found.\n";
        return false;
    }

    int savedCase;
    int savedScore;

    bool savedInterviewed[SUSPECT_COUNT];
    bool savedEvidence[EVIDENCE_COUNT];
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

        file >> savedEvidence[i];
    }

    for (int i = 0; i < CONTRADICTION_COUNT; i++) {

        file >> savedContradiction[i];
    }

    file >> savedScore;

    if (!file || savedScore < 0 || savedScore > 100) {

        cout << "\nSave file is incomplete or corrupted.\n";
        return false;
    }

    initializeCase(savedCase);

    for (int i = 0; i < SUSPECT_COUNT; i++) {

        interviewed[i] = savedInterviewed[i];
    }

    for (int i = 0; i < EVIDENCE_COUNT; i++) {

        evidence[i].collected = savedEvidence[i];
    }

    for (int i = 0; i < CONTRADICTION_COUNT; i++) {

        contradiction[i] = savedContradiction[i];
    }

    score = savedScore;

    file.close();

    cout << "\nInvestigation loaded successfully!\n";
    cout << "Current case: " << caseTitle << endl;

    return true;
}
