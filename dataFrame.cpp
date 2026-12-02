/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: Johnatanel Perez Lopez
 * Project: CoRe Data Analyzer
 * Description: Defines the in-memory operations: display, add, delete and search (options 1 through 6).
 * Due Date: December 2, 2026
 */
#include <iostream> // Provides terminal output
#include <iomanip> // Provides setw, left, fixed and setprecision for the aligned table
#include <string> // Provides to_string for the displayed-row message
#include <sstream> // Provides istringstream to check a whole line as one number
#include "dataFrame.h" // Checks the definitions against their declarations
#include "utils.h" // Provides pressAnyKey and readInteger

using namespace std;

// Input helpers used only by Add, so they are declared here instead of in dataFrame.h.
bool readNonEmptyLine(string &value);
bool readVoteCount(int &value);
bool readShare(double &value);

// Column widths are kept in one place so the labels and the values always line up.
const int ID_WIDTH = 6;
const int STATE_WIDTH = 7;
const int COUNTY_WIDTH = 23; // Lab 11 asks for at least 22; the longest county in the CSV has 21 characters
const int TOTAL_WIDTH = 13;
const int DEM_WIDTH = 11;
const int REP_WIDTH = 11;


void displayTableHeader() {
    cout << left; // Aligns every following column to the left, like the sample output
    cout << setw(ID_WIDTH) << "ID" << setw(STATE_WIDTH) << "STATE"
         << setw(COUNTY_WIDTH) << "COUNTY" << setw(TOTAL_WIDTH) << "TOTAL VOTES"
         << setw(DEM_WIDTH) << "DEM VOTES" << setw(REP_WIDTH) << "REP VOTES"
         << "DEM SHARE" << '\n';
    cout << setw(ID_WIDTH) << "---" << setw(STATE_WIDTH) << "-----"
         << setw(COUNTY_WIDTH) << "---------------------" << setw(TOTAL_WIDTH) << "-----------"
         << setw(DEM_WIDTH) << "---------" << setw(REP_WIDTH) << "---------"
         << "---------" << '\n';
}

void displayObservationRow(Observation observation) {
    cout << left << setw(ID_WIDTH) << observation.id
         << setw(STATE_WIDTH) << observation.state
         << setw(COUNTY_WIDTH) << observation.county
         << setw(TOTAL_WIDTH) << observation.totalVotes
         << setw(DEM_WIDTH) << observation.democraticVotes
         << setw(REP_WIDTH) << observation.republicanVotes
         << fixed << setprecision(2) << observation.democraticShare << '\n'; // The project asks for two decimals
}

void displayTableFooter() {
    cout << "--------------------------------------------------------------------------------\n";
}

int findById(const Observation data[], int capacity, int targetId) {
    for (int index = 0; index < capacity; index++) {
        // Checks isEmpty first: a deleted slot can still hold its old ID, but it is no longer an observation.
        if (!data[index].isEmpty && data[index].id == targetId) {
            return index; // Returns the position in the array, not the ID
        }
    }
    return -1; // No occupied slot has that ID
}

int findEmptySlot(const Observation data[], int capacity) {
    for (int index = 0; index < capacity; index++) {
        if (data[index].isEmpty) {
            return index; // Reuses the first free slot, including one left by Delete
        }
    }
    return -1; // Every slot is occupied
}

// Reads a whole line, keeping its spaces, and asks again while it is blank.
bool readNonEmptyLine(string &value) {
    string line;
    while (true) {
        if (!getline(cin, line)) {
            return false; // Input ended
        }
        if (line.find_first_not_of(" \t\r") != string::npos) { // True when the line has at least one visible character
            value = line;
            return true;
        }
        cout << "This field cannot be empty. Try again: ";
    }
}

// Reads a whole number and asks again while it is negative.
bool readVoteCount(int &value) {
    int candidateValue = 0;
    while (true) {
        if (!readInteger(candidateValue)) { // readInteger already rejects letters, decimals and huge numbers
            return false;
        }
        if (candidateValue >= 0) {
            value = candidateValue;
            return true;
        }
        cout << "Vote counts cannot be negative. Enter one whole number: ";
    }
}

// Reads a decimal number from 0 through 100, using the same full-line check as Semana 13.
bool readShare(double &value) {
    string line;
    while (true) {
        if (!getline(cin, line)) {
            return false;
        }
        istringstream input(line);
        double candidateValue = 0.0;
        if (input >> candidateValue) {
            input >> ws; // Skips spaces after the number
            // eof is true only if nothing else is left, so "40.5abc" is rejected.
            // The range check also rejects nan and inf, because they are never between 0 and 100.
            if (input.eof() && candidateValue >= 0.0 && candidateValue <= 100.0) {
                value = candidateValue;
                return true;
            }
        }
        cout << "Enter one number from 0 through 100: ";
    }
}

void displayDataFrame(const Observation data[], int capacity) {
    cout << "\nDISPLAY DATA FRAME\n";
    cout << "---------------------------------------------------\n";

    // Counts occupied slots first, so an empty Data Frame does not print an empty table.
    int occupiedCount = 0;
    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty) {
            occupiedCount++;
        }
    }

    if (occupiedCount == 0) {
        pressAnyKey("The Data Frame is empty!");
        return;
    }

    displayTableHeader();
    // Visits all 100 slots, not only the first occupiedCount, because Delete can leave gaps anywhere.
    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty) {
            displayObservationRow(data[index]);
        }
    }
    displayTableFooter();
    pressAnyKey("Observations displayed: " + to_string(occupiedCount));
}

void displayOneObservation(const Observation data[], int capacity) {
    cout << "\nDISPLAYING AN OBSERVATION\n";
    cout << "---------------------------------------------------\n";
    cout << "Enter the observation id: ";

    int targetId = 0;
    if (!readInteger(targetId)) {
        return; // Input ended, so there is no ID to search for
    }
    cout << "---------------------------------------------------\n";

    int foundIndex = findById(data, capacity, targetId);
    if (foundIndex == -1) {
        pressAnyKey("Did not find any observation with that id!");
        return;
    }

    // foundIndex is where the observation is stored; it is usually different from its ID.
    Observation found = data[foundIndex];
    cout << left;
    cout << setw(12) << "ID" << ": " << found.id << '\n';
    cout << setw(12) << "STATE" << ": " << found.state << '\n';
    cout << setw(12) << "COUNTY" << ": " << found.county << '\n';
    cout << setw(12) << "TOTAL VOTES" << ": " << found.totalVotes << '\n';
    cout << setw(12) << "DEM VOTES" << ": " << found.democraticVotes << '\n';
    cout << setw(12) << "REP VOTES" << ": " << found.republicanVotes << '\n';
    cout << setw(12) << "DEM SHARE" << ": " << fixed << setprecision(2) << found.democraticShare << '\n';
    cout << "---------------------------------------------------\n";
    pressAnyKey("Done!");
}

void addObservation(Observation data[], int capacity) {
    cout << "\nADDING AN OBSERVATION\n";
    cout << "---------------------------------------------------\n";

    // Checks for space first, so the user does not type everything for nothing.
    int emptyIndex = findEmptySlot(data, capacity);
    if (emptyIndex == -1) {
        pressAnyKey("Your Data frame is full!");
        return;
    }

    // Collects the new observation here; the array does not change until every field is valid.
    Observation candidate;

    cout << "Enter observation id : ";
    if (!readInteger(candidate.id)) {
        return;
    }
    if (findById(data, capacity, candidate.id) != -1) {
        cout << "---------------------------------------------------\n";
        pressAnyKey("An observation with ID " + to_string(candidate.id) + " already exists. No observation was added.");
        return; // Stops before asking for the other fields
    }

    cout << "Enter state : ";
    if (!readNonEmptyLine(candidate.state)) {
        return;
    }
    cout << "Enter county : ";
    if (!readNonEmptyLine(candidate.county)) { // getline keeps names with spaces, like Tioga County
        return;
    }
    cout << "Enter total votes : ";
    if (!readVoteCount(candidate.totalVotes)) {
        return;
    }
    cout << "Enter dem votes : ";
    if (!readVoteCount(candidate.democraticVotes)) {
        return;
    }
    cout << "Enter rep votes : ";
    if (!readVoteCount(candidate.republicanVotes)) {
        return;
    }
    cout << "Enter dem share : ";
    if (!readShare(candidate.democraticShare)) {
        return;
    }

    candidate.isEmpty = false; // Marks it occupied only after all fields passed their checks
    data[emptyIndex] = candidate; // Copies every member into the free slot at once
    cout << "---------------------------------------------------\n";
    pressAnyKey(candidate.county + " was added successfully!\nObservation ID: " + to_string(candidate.id));
}

void deleteObservation(Observation data[], int capacity) {
    cout << "\nDELETING AN OBSERVATION\n";
    cout << "---------------------------------------------------\n";
    cout << "Enter observation id: ";

    int targetId = 0;
    if (!readInteger(targetId)) {
        return; // Input ended, so nothing is deleted
    }
    cout << "---------------------------------------------------\n";

    int foundIndex = findById(data, capacity, targetId); // Searches by ID; the ID is never used as an index
    if (foundIndex == -1) {
        pressAnyKey("Did not find observation with that id!");
        return;
    }

    // Shows what is being removed before changing the flag.
    cout << "Deleting " << data[foundIndex].state << ", " << data[foundIndex].county
         << ", " << data[foundIndex].totalVotes << "...\n";
    data[foundIndex].isEmpty = true; // Frees the slot for Add; the other observations keep their IDs and positions
    pressAnyKey("Done!");
}

void findByState(const Observation data[], int capacity) {
    cout << "\nFINDING OBSERVATIONS BY STATE\n";
    cout << "---------------------------------------------------\n";
    cout << "Enter STATE name: ";

    string targetState;
    if (!readNonEmptyLine(targetState)) { // Reuses the Add helper, so an empty answer is asked again
        return;
    }
    cout << "---------------------------------------------------\n";

    // Counts matches first, so no table is printed when nothing matches.
    int matchCount = 0;
    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty && data[index].state == targetState) { // Exact match: PA is not the same as pa
            matchCount++;
        }
    }

    if (matchCount == 0) {
        pressAnyKey("Did not find any Observation with that state!");
        return;
    }

    displayTableHeader();
    // Keeps going after the first match, because a state usually has many counties.
    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty && data[index].state == targetState) {
            displayObservationRow(data[index]);
        }
    }
    displayTableFooter();
    pressAnyKey("Observations found: " + to_string(matchCount));
}

void findByCounty(const Observation data[], int capacity) {
    cout << "\nFINDING OBSERVATION BY COUNTY NAME\n";
    cout << "---------------------------------------------------\n";
    cout << "Enter the county name: ";

    string targetCounty;
    if (!readNonEmptyLine(targetCounty)) { // getline inside keeps the whole name, like "Erie County"
        return;
    }
    cout << "---------------------------------------------------\n";

    // Counts matches first, so no table is printed when nothing matches.
    int matchCount = 0;
    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty && data[index].county == targetCounty) { // Exact, case-sensitive match
            matchCount++;
        }
    }

    if (matchCount == 0) {
        pressAnyKey("Did not find any observation associated with that county name!");
        return;
    }

    displayTableHeader();
    // Does not stop at the first match: different states can have counties with the same name.
    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty && data[index].county == targetCounty) {
            displayObservationRow(data[index]);
        }
    }
    displayTableFooter();
    pressAnyKey("Observations found: " + to_string(matchCount));
}
