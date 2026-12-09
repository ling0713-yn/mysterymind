#include "main.hpp"

// Member 4 - Accusation, Evaluation and Progress Management System
// scoring.cpp : submitAccusation(), calculateScore()

// Programmer : LI YIXUAN (26106121)
// Purpose    : Helper for submitAccusation(). Checks whether the chosen
//              evidence number (1-6) is a valid supporting evidence
//              for the case that is currently being played.
// Assumption : Each case has a fixed set of accepted evidence numbers.
static bool isSupportingEvidence(int number) {
    if (currentCase == 2) {
        // Julian: E06 (E02 and E05 are also accepted)
        return number == 2 || number == 5 || number == 6;
    }
    if (currentCase == 3) {
        // Hafiz: E01 (printer record) or E06 (print spooler log)
        return number == 1 || number == 6;
    }
    return false;
}

// Programmer : LI YIXUAN (26106121)
// Purpose    : Lets the player accuse a suspect and choose one collected
//              piece of evidence, checks the answer, shows the result
//              and then calls calculateScore().
void submitAccusation() {
    cout << "\n========== SUBMIT ACCUSATION ==========\n";

    //  Step 1: Let the player choose the suspect 
    cout << "\nWho do you believe is responsible?\n";
    for (int i = 0; i < SUSPECT_COUNT; i++) {
        cout << i + 1 << ". " << suspects[i].name
             << " (" << suspects[i].occupation << ")" << endl;
    }
    cout << "0. Return\n";
    cout << "\nSelect suspect: ";
    int suspectChoice = getChoice();

    if (suspectChoice == 0) {
        return;
    }
    if (suspectChoice < 1 || suspectChoice > SUSPECT_COUNT) {
        cout << "Invalid suspect selection.\n";
        return;
    }

    // Step 2: the player must own at least one piece of evidence 
    int collected = 0;
    for (int i = 0; i < EVIDENCE_COUNT; i++) {
        if (evidence[i].collected) {
            collected++;
        }
    }
    if (collected == 0) {
        cout << "\nYou have not collected any evidence yet.\n";
        cout << "Search the locations before accusing anyone.\n";
        return;
    }

    //  Step 3: choose the key supporting evidence 
    cout << "\nSelect your key supporting evidence:\n";
    for (int i = 0; i < EVIDENCE_COUNT; i++) {
        cout << i + 1 << ". " << evidence[i].id
             << " - " << evidence[i].location;
        if (!evidence[i].collected) {
            cout << " [Not collected]";
        }
        cout << endl;
    }
    cout << "\nSelect evidence: ";
    int evidenceChoice = getChoice();

    if (evidenceChoice < 1 || evidenceChoice > EVIDENCE_COUNT) {
        cout << "Invalid evidence selection.\n";
        return;
    }
    if (!evidence[evidenceChoice - 1].collected) {
        cout << "\nYou can only use evidence you have collected.\n";
        return;
    }

    // Step 4: check the answer 
    // correctSuspect is stored as 1-4, same as the menu number
    bool suspectCorrect = (suspectChoice == correctSuspect);
    // evidence only counts if the suspect is also correct
    bool evidenceCorrect = suspectCorrect &&
                           isSupportingEvidence(evidenceChoice);

    // Step 5: show the result 
    cout << "\n========================================\n";
    if (suspectCorrect && evidenceCorrect) {
        cout << "            CASE SOLVED!\n";
        cout << "========================================\n";
        cout << "\nYou found the culprit and the supporting evidence.\n";

        cout << "\nCase Explanation:\n";
        if (currentCase == 2) {
            cout << "Julian's statement contradicts the Kitchen "
                 << "camera footage.\n";
        }
        else if (currentCase == 3) {
            cout << "Hafiz's statement conflicts with the tea kiosk "
                 << "records and the printer activity.\n";
        }
    }
    else if (suspectCorrect) {
        cout << "       INSUFFICIENT EVIDENCE\n";
        cout << "========================================\n";
        cout << "\nCorrect suspect, but your supporting evidence "
             << "is not enough.\n";
    }
    else {
        cout << "       INCORRECT ACCUSATION\n";
        cout << "========================================\n";
        cout << "\nYour accusation is incorrect.\n";
        cout << "Review the statements and the evidence.\n";
    }

    calculateScore(suspectCorrect, evidenceCorrect);
}

// Programmer : LI YIXUAN (26106121)
// Purpose    : Calculates the total score (out of 100) from the accusation
//              result and the player's progress, decides the detective
//              rank and prints the score report.
void calculateScore(bool suspectCorrect, bool evidenceCorrect) {
    // Score table (total 100):
    //   correct suspect ............ 40
    //   correct supporting evidence  20
    //   evidence collected ......... up to 15
    //   suspects interviewed ....... up to 10
    //   contradictions found ....... up to 15

    // count how much progress the player made
    int evidenceCollected = 0;
    for (int i = 0; i < EVIDENCE_COUNT; i++) {
      if (evidence[i].collected) {
            evidenceCollected++;
        }
    }

    int suspectsInterviewed = 0;
    for (int i = 0; i < SUSPECT_COUNT; i++) {
      if (interviewed[i]) {
            suspectsInterviewed++;
        }
    }

    int contradictionsFound = 0;
    for (int i = 0; i < CONTRADICTION_COUNT; i++) {
     if (contradiction[i]) {
            contradictionsFound++;
        }
    }

    // turn the counts into points
    int accusationPoints = 0;
   if (suspectCorrect) {
        accusationPoints += 40;
    }
    if (evidenceCorrect) {
        accusationPoints += 20;
    }
    int evidencePoints = evidenceCollected * 15 / EVIDENCE_COUNT;
    int interviewPoints = suspectsInterviewed * 10 / SUSPECT_COUNT;
    int contradictionPoints = contradictionsFound * 15 /
                              CONTRADICTION_COUNT;

    score = accusationPoints + evidencePoints +
            interviewPoints + contradictionPoints;

    // rank from the total score
    string rank;
     if (score >= 90) {
        rank = "Master Detective";
    }
    else if (score >= 70) {
        rank = "Senior Detective";
    }
    else if (score >= 50) {
        rank = "Junior Detective";
    }
    else {
        rank = "Rookie Detective";
    }
    // print the score report
    cout << "\n========== INVESTIGATION SCORE ==========\n";
    cout << left << setw(30) << "Accusation accuracy"
         << setw(4) << accusationPoints << "/ 60" << endl;
    cout << left << setw(30) << "Evidence collected"
         << setw(4) << evidencePoints << "/ 15"
         << "  (" << evidenceCollected << "/" << EVIDENCE_COUNT
         << ")" << endl;
    cout << left << setw(30) << "Suspects interviewed"
         << setw(4) << interviewPoints << "/ 10"
         << "  (" << suspectsInterviewed << "/" << SUSPECT_COUNT
         << ")" << endl;
    cout << left << setw(30) << "Contradictions discovered"
         << setw(4) << contradictionPoints << "/ 15"
         << "  (" << contradictionsFound << "/" << CONTRADICTION_COUNT
         << ")" << endl;
    cout << string(41, '-') << endl;
    cout << left << setw(30) << "TOTAL SCORE"
         << setw(4) << score << "/ 100" << endl;
    cout << "Rank: " << rank << endl;
    cout << "\nUse 'Save Investigation' to store your progress.\n";
}
