/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: Jadiel Ortiz Rodriguez
 * Project: CoRe Data Analyzer
 * Description: Defines Save and Load for swingStatesDF_50.csv (options 7 and 8).
 * Due Date: December 2, 2026
 */
#include <iostream> // Provides terminal output
#include <fstream> // Provides ifstream and ofstream for the CSV file
#include <sstream> // Provides istringstream to read the fields of one CSV line
#include <iomanip> // Provides fixed and setprecision for democratic share
#include <string> // Provides lines, field text and to_string
#include "fileIO.h" // Checks the definitions against their declarations
#include "dataFrame.h" // Provides findById to reject repeated IDs while loading
#include "utils.h" // Provides pressAnyKey

using namespace std;

const string FILENAME = "swingStatesDF_50.csv"; // The project requires this exact file name
const string HEADER = "id,state,county,total_votes,dem_votes,rep_votes,dem_share";

void saveObservations(const Observation data[], int capacity) {
    cout << "\nSAVING TO FILE\n";
    cout << "---------------------------------------------------\n";

    ofstream output(FILENAME); // Opening without append replaces the old contents
    if (!output) {
        pressAnyKey("Could not save to file!");
        return;
    }

    output << HEADER << '\n';
    output << fixed << setprecision(2); // Writes democratic share with two decimals, like the original file
    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty) { // Saves only occupied slots; the isEmpty flag is never written
            output << data[index].id << ',' << data[index].state << ',' << data[index].county << ','
                   << data[index].totalVotes << ',' << data[index].democraticVotes << ','
                   << data[index].republicanVotes << ',' << data[index].democraticShare << '\n';
        }
    }
    output.close(); // Closing finishes the write, so errors that happen at the end are also detected
    if (!output) {
        pressAnyKey("Could not save to file!");
        return;
    }
    pressAnyKey("Your observations were successfully saved!");
}

void loadObservations(Observation data[], int capacity) {
    cout << "\nLOADING FROM FILE\n";
    cout << "---------------------------------------------------\n";

    ifstream input(FILENAME);
    if (!input) {
        pressAnyKey("Could not load file!"); // Returns before touching data, so memory stays the same
        return;
    }

    // Builds the replacement in a separate array, so a bad row cannot leave memory half replaced (Semana 13).
    Observation loaded[CAPACITY] = {};
    string line;
    if (!getline(input, line)) {
        pressAnyKey("Could not load file! The file is empty.");
        return;
    }
    // The first line is the header with the column names, not an observation, so it is skipped.

    int loadedCount = 0;
    bool rowsLeftOut = false;
    while (getline(input, line)) {
        if (line.empty() || line == "\r") {
            continue; // Ignores a blank line, such as one at the end of the file
        }
        if (loadedCount == capacity) {
            rowsLeftOut = true; // Remembers that the file had more rows than the array can hold
            break;
        }

        istringstream row(line); // Reads the fields from this line instead of from the keyboard
        Observation candidate;
        char separator = '\0';
        // Each numeric field must be followed by exactly one comma; getline with ',' stops at the comma for text.
        if (!(row >> candidate.id) || !row.get(separator) || separator != ','
            || !getline(row, candidate.state, ',')
            || !getline(row, candidate.county, ',')
            || !(row >> candidate.totalVotes) || !row.get(separator) || separator != ','
            || !(row >> candidate.democraticVotes) || !row.get(separator) || separator != ','
            || !(row >> candidate.republicanVotes) || !row.get(separator) || separator != ','
            || !(row >> candidate.democraticShare)) {
            pressAnyKey("Could not load file! Row " + to_string(loadedCount + 1) + " is not in the expected format.");
            return;
        }

        // Applies the same rules as Add, so the file cannot bring in values Add would reject.
        if (candidate.state.empty() || candidate.county.empty()
            || candidate.totalVotes < 0 || candidate.democraticVotes < 0 || candidate.republicanVotes < 0
            || candidate.democraticShare < 0.0 || candidate.democraticShare > 100.0) {
            pressAnyKey("Could not load file! Row " + to_string(loadedCount + 1) + " has an invalid value.");
            return;
        }
        if (findById(loaded, capacity, candidate.id) != -1) {
            pressAnyKey("Could not load file! The ID " + to_string(candidate.id) + " appears more than once.");
            return;
        }

        candidate.isEmpty = false;
        loaded[loadedCount] = candidate;
        loadedCount++;
    }
    if (input.bad()) {
        pressAnyKey("Could not load file!"); // A serious read error happened, so the old data is kept
        return;
    }

    // Copies all 100 positions, including the empty ones, so nothing from the previous data survives.
    for (int index = 0; index < capacity; index++) {
        data[index] = loaded[index];
    }

    cout << "Observations loaded: " << loadedCount << '\n';
    if (rowsLeftOut) {
        cout << "The Data Frame holds only " << capacity << " observations. The remaining observations were not loaded.\n";
    }
    pressAnyKey("Your observations were successfully loaded!");
}
