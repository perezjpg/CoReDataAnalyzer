/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Partner A Full Name]
 * Project: CoRe Data Analyzer
 * Description: Defines the in-memory operations: display, add, delete and search (options 1 through 6).
 * Due Date: December 2, 2026
 */
#include <iostream> // Provides terminal output
#include "dataFrame.h" // Checks the definitions against their declarations
#include "utils.h" // Provides pressAnyKey and readInteger

using namespace std;

// TODO (Partner A): replace each placeholder body with the real operation.
// Until then each option only reports that it is not ready, so the whole program still compiles.

int findById(const Observation data[], int capacity, int targetId) {
    return -1; // Placeholder: no observation is found yet
}

int findEmptySlot(const Observation data[], int capacity) {
    return -1; // Placeholder: the data frame looks full until this is written
}

void displayDataFrame(const Observation data[], int capacity) {
    pressAnyKey("Display Data Frame is not implemented yet.");
}

void displayOneObservation(const Observation data[], int capacity) {
    pressAnyKey("Display an observation is not implemented yet.");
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
