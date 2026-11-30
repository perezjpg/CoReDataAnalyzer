/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Partner A Full Name]
 * Project: CoRe Data Analyzer
 * Description: Defines the in-memory operations: display, add, delete and search (options 1 through 6).
 * Due Date: December 2, 2026
 */
#include <iostream> // Provides terminal output
#include <iomanip> // Provides setw, left, fixed and setprecision for the aligned table
#include <string> // Provides to_string for the displayed-row message
#include "dataFrame.h" // Checks the definitions against their declarations
#include "utils.h" // Provides pressAnyKey and readInteger

using namespace std;

// Column widths are kept in one place so the labels and the values always line up.
const int ID_WIDTH = 6;
const int STATE_WIDTH = 7;
const int COUNTY_WIDTH = 23; // Lab 11 asks for at least 22; the longest county in the CSV has 21 characters
const int TOTAL_WIDTH = 13;
const int DEM_WIDTH = 11;
const int REP_WIDTH = 11;

// TODO (Partner A): replace each remaining placeholder body with the real operation.
// Until then each option only reports that it is not ready, so the whole program still compiles.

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
    return -1; // Placeholder: the data frame looks full until this is written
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
    pressAnyKey("Add an observation is not implemented yet.");
}

void deleteObservation(Observation data[], int capacity) {
    pressAnyKey("Delete an observation is not implemented yet.");
}

void findByState(const Observation data[], int capacity) {
    pressAnyKey("Find observation by state is not implemented yet.");
}

void findByCounty(const Observation data[], int capacity) {
    pressAnyKey("Find observation by county is not implemented yet.");
}
