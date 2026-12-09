#include "main.hpp"

// Programmer: Member 3 (Statement Analysis and Incident Timeline System)

void analyzeStatement() {
    int suspectChoice;
    int evidenceChoice;

    cout << "\n========================================\n";
    cout << "           STATEMENT ANALYSIS\n";
    cout << "========================================\n";

    cout << "\nSelect a suspect to investigate:\n";
    for (int i = 0; i < SUSPECT_COUNT; i++) {
        cout << (i + 1) << ". " << suspects[i].name;
        if (!interviewed[i]) {
            cout << " [Not interviewed]";
        }
        cout << "\n";
    }
    cout << "0. Return\n";
    cout << "\nSelect suspect: ";
    suspectChoice = getChoice();

    if (suspectChoice == 0) {
        return;
    }

    if (suspectChoice < 1 || suspectChoice > SUSPECT_COUNT) {
        cout << "\nInvalid suspect selection.\n";
        return;
    }

    if (!interviewed[suspectChoice - 1]) {
        cout << "\nInterview this suspect first.\n";
        return;
    }

    cout << "\nRecorded statement:\n";
    cout << "\"" << suspects[suspectChoice - 1].statement << "\"\n";

    cout << "\nSelect supporting evidence:\n";
    for (int i = 0; i < EVIDENCE_COUNT; i++) {
        cout << (i + 1) << ". " << evidence[i].id << " - " << evidence[i].location;
        if (!evidence[i].collected) {
            cout << " [Not collected]";
        }
        cout << "\n";
    }
    cout << "\nSelect evidence: ";
    evidenceChoice = getChoice();

    if (evidenceChoice < 1 || evidenceChoice > EVIDENCE_COUNT) {
        cout << "\nInvalid evidence selection.\n";
        return;
    }

    if (!evidence[evidenceChoice - 1].collected) {
        cout << "\nCollect this evidence first.\n";
        return;
    }

    int detected = -1;

    // CASE 002: THE STOLEN DIAMOND
    if (currentCase == 2) {
        if (suspectChoice == 2 && evidenceChoice == 2) {
            detected = 0;
            cout << "\nMarcus claimed he never left the Control Room.\n";
            cout << "However, the Security Control Room access record conflicts with his statement.\n";
        } else if (suspectChoice == 4 && evidenceChoice == 6) {
            detected = 1;
            cout << "\nJulian claimed he stayed in the Kitchen from 10:45 PM until 11:45 PM.\n";
            cout << "However, Kitchen camera footage contradicts his statement.\n";
        }
    }
    // CASE 003: THE VANISHING EXAMINATION PAPER
    else if (currentCase == 3) {
        if (suspectChoice == 2 && evidenceChoice == 2) {
            detected = 0;
            cout << "\nHafiz claimed he was calibrating the printer from 03:30 PM until 04:15 PM.\n";
            cout << "However, a receipt and CCTV snapshot show Hafiz at the Clerk Tea Kiosk at 03:55 PM.\n";
        } else if (suspectChoice == 2 && (evidenceChoice == 1 || evidenceChoice == 6)) {
            detected = 1;
            cout << "\nHafiz claimed he finished at 04:15 PM.\n";
            cout << "However, the printer/spooler record conflicts with his statement.\n";
        }
    }

    if (detected != -1) {
        if (contradiction[detected]) {
            cout << "\nContradiction already recorded.\n";
        } else {
            contradiction[detected] = true;
            cout << "\nContradiction detected!\n";
            cout << "Added to investigation records.\n";
        }
    } else {
        cout << "\nNo direct contradiction detected.\n";
        cout << "Try comparing another piece of evidence.\n";
    }

    int total = 0;
    for (int i = 0; i < CONTRADICTION_COUNT; i++) {
        if (contradiction[i]) {
            total++;
        }
    }
    cout << "\nContradictions discovered: " << total << "/" << CONTRADICTION_COUNT << "\n";
}

void showTimeline() {
    cout << "\n========================================\n";
    cout << "           INCIDENT TIMELINE\n";
    cout << "========================================\n";

    if (currentCase == 2) {
        if (evidence[2].collected) {
            cout << "10:30 PM - Victoria on stage in Main Hall (E03)\n";
        }
        if (evidence[3].collected) {
            cout << "11:00 PM - Elena at Rooftop Terrace (E04)\n";
        }
        if (evidence[5].collected) {
            cout << "11:05 PM - Julian camera activity near Kitchen (E06)\n";
        }
        if (evidence[1].collected) {
            cout << "11:15 PM - Access record logged at Royal Vault (E02)\n";
        }
        if (evidence[5].collected) {
            cout << "11:25 PM - Julian camera activity near Kitchen (E06)\n";
        }
        cout << "11:30 PM - Diamond reported missing\n";
    } else if (currentCase == 3) {
        if (evidence[2].collected) {
            cout << "03:10 PM - Dr. Lim office records logged (E03)\n";
        }
        if (evidence[3].collected) {
            cout << "03:45 PM - Nadia counter duty logged (E04)\n";
        }
        if (evidence[1].collected) {
            cout << "03:55 PM - Hafiz spotted at Clerk Tea Kiosk (E02)\n";
        }
        if (evidence[4].collected) {
            cout << "04:02 PM - Rakesh seen carrying lab manuals (E05)\n";
        }
        if (interviewed[1]) {
            cout << "04:15 PM - Hafiz claims calibration ended\n";
        }
        if (evidence[0].collected || evidence[5].collected) {
            cout << "04:18 PM - Printer/spooler record logged\n";
        }
        cout << "04:30 PM - Examination paper reported missing\n";
    }

    cout << "\nNote: Collect more evidence to complete the timeline.\n";
}