#include "main.hpp"
#include "scoring.hpp"
// Programmer: Li Yi Xuan 26106121
// Handles the final accusation and calculates the player's investigation score.
void calculateScore(bool suspectCorrect, bool evidenceCorrect) {

    score = 0;

    int interviewScore = 0;
    int evidenceScore = 0;
    int analysisScore = 0;

    for (int i = 0; i < SUSPECT_COUNT; i++) {

        if (interviewed[i]) {
            interviewScore += 2;
        }
    }

    for (int i = 0; i < EVIDENCE_COUNT; i++) {

        if (evidence[i].collected) {
            evidenceScore += 3;
        }
    }

    for (int i = 0; i < CONTRADICTION_COUNT; i++) {

        if (contradiction[i]) {
            analysisScore += 7;
        }
    }

    int suspectScore = suspectCorrect ? 40 : 0;
    int supportingScore = evidenceCorrect ? 20 : 0;

    score = interviewScore
          + evidenceScore
          + analysisScore
          + suspectScore
          + supportingScore;

    cout << "\n========== INVESTIGATION REPORT ==========\n";

    cout << left << setw(30)
         << "Suspect interviews:"
         << interviewScore << "/8\n";

    cout << left << setw(30)
         << "Evidence collection:"
         << evidenceScore << "/18\n";

    cout << left << setw(30)
         << "Statement analysis:"
         << analysisScore << "/14\n";

    cout << left << setw(30)
         << "Correct suspect:"
         << suspectScore << "/40\n";

    cout << left << setw(30)
         << "Supporting evidence:"
         << supportingScore << "/20\n";

    cout << "----------------------------------------\n";

    cout << "Final Score: " << score << "/100\n";

    if (score >= 90) {
        cout << "Rank: Master Detective\n";
    }
    else if (score >= 75) {
        cout << "Rank: Senior Detective\n";
    }
    else if (score >= 60) {
        cout << "Rank: Junior Detective\n";
    }
    else {
        cout << "Rank: Detective Trainee\n";
    }
}

void submitAccusation() {

    int suspectChoice;
    int evidenceChoice;
    int confirm;

    cout << "\n========== FINAL ACCUSATION ==========\n";

    cout << "\nWho do you believe is responsible?\n";

    for (int i = 0; i < SUSPECT_COUNT; i++) {

        cout << i + 1 << ". "
             << suspects[i].name << endl;
    }

    cout << "0. Return\n";

    cout << "\nSelect suspect: ";
    suspectChoice = getChoice();

    if (suspectChoice == 0) {
        return;
    }

    if (suspectChoice < 1 ||
        suspectChoice > SUSPECT_COUNT) {

        cout << "Invalid suspect selection.\n";
        return;
    }

    cout << "\nSelect your supporting evidence:\n";

    for (int i = 0; i < EVIDENCE_COUNT; i++) {

        if (evidence[i].collected) {

            cout << i + 1 << ". "
                 << evidence[i].id << " - "
                 << evidence[i].location << endl;
        }
    }

    cout << "0. Cancel accusation\n";

    cout << "\nSelect evidence: ";
    evidenceChoice = getChoice();

    if (evidenceChoice == 0) {
        return;
    }

    if (evidenceChoice < 1 ||
        evidenceChoice > EVIDENCE_COUNT) {

        cout << "Invalid evidence selection.\n";
        return;
    }

    if (!evidence[evidenceChoice - 1].collected) {

        cout << "You have not collected this evidence.\n";
        return;
    }

    cout << "\nAccused suspect: "
         << suspects[suspectChoice - 1].name << endl;

    cout << "Supporting evidence: "
         << evidence[evidenceChoice - 1].id << endl;

    cout << "\n1. Confirm accusation\n";
    cout << "2. Cancel accusation\n";

    cout << "\nEnter choice: ";
    confirm = getChoice();

    if (confirm != 1) {
        cout << "\nAccusation cancelled.\n";
        return;
    }

    bool suspectCorrect =
        (suspectChoice == correctSuspect);

    bool evidenceCorrect = false;

    if (currentCase == 2) {

        if (evidenceChoice == 6) {
            evidenceCorrect = true;
        }

        else if ((evidenceChoice == 2 ||
                  evidenceChoice == 5) &&
                  evidence[5].collected &&
                  contradiction[1]) {

            evidenceCorrect = true;
        }
    }

    else if (currentCase == 3) {
if (evidenceChoice == 1 ||
            evidenceChoice == 6) {

            evidenceCorrect = true;
        }
    }

    // Supporting evidence must match the correct suspect.
    evidenceCorrect = evidenceCorrect && suspectCorrect;

    cout << "\n========================================\n";

    if (suspectCorrect && evidenceCorrect) {

        cout << "          CASE SOLVED!\n";
        cout << "========================================\n";

        cout << "\nYou identified the intended culprit "
             << "and supporting evidence.\n";
    }

    else if (suspectCorrect) {

        cout << "       INSUFFICIENT EVIDENCE\n";
        cout << "========================================\n";

        cout << "\nCorrect suspect, but your supporting "
             << "evidence is insufficient.\n";
    }

    else {

        cout << "          INCORRECT ACCUSATION\n";
        cout << "========================================\n";
        cout << "\nYour accusation is incorrect.\n";
        cout << "Review the statements and evidence.\n";
    }

    if (suspectCorrect && evidenceCorrect) {

        cout << "\nCase Explanation:\n";

        if (currentCase == 2) {

            cout << "Julian's statement contradicts "
                 << "the Kitchen camera footage.\n";

            cout << "The other evidence provides "
                 << "additional circumstantial links.\n";
        }

        else if (currentCase == 3) {

            cout << "Hafiz's statement conflicts "
                 << "with the tea kiosk records "
                 << "and printer activity.\n";
        }
    }

    calculateScore(suspectCorrect, evidenceCorrect);
}
