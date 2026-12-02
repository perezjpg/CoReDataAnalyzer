/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: Johnatanel Perez Lopez and Jadiel Ortiz Rodriguez
 * Project: CoRe Data Analyzer
 * Description: Creates the data frame array and runs the 11-option menu loop.
 * Due Date: December 2, 2026
 */
#include <iostream> // Provides terminal output
#include "observation.h" // Provides the Observation type and CAPACITY
#include "utils.h" // Declares input and pause helpers
#include "dataFrame.h" // Declares options 1 through 6 (Partner A)
#include "fileIO.h" // Declares options 7 and 8 (Partner B)
#include "stats.h" // Declares options 9 and 10 (Partner B)

using namespace std;

int main() {
    Observation data[CAPACITY] = {}; // All 100 slots start empty because isEmpty defaults to true
    int option;
    bool done = false; // Controls the menu loop

    while (!done) {
        cout << "\nCoRe Data Analyzer APPLICATION\n";
        cout << "--------------------------\n";
        cout << "1. Display Data Frame\n";
        cout << "2. Display an observation\n";
        cout << "3. Add an observation\n";
        cout << "4. Delete an observation\n";
        cout << "5. Find observation by state\n";
        cout << "6. Find observation by county\n";
        cout << "7. Save observation to file\n";
        cout << "8. Load observation from file\n";
        cout << "9. Create Histogram (Bonus)\n";
        cout << "10. Calculate Measures of Central Tendency\n";
        cout << "11. Exit application\n";
        cout << "--------------------------\nEnter option number: ";
        option = getOptionFromUser(); // Reads one complete integer response

        switch (option) {
            case 1:
                displayDataFrame(data, CAPACITY);
                break;
            case 2:
                displayOneObservation(data, CAPACITY);
                break;
            case 3:
                addObservation(data, CAPACITY); // Changes the array, so it is not const
                break;
            case 4:
                deleteObservation(data, CAPACITY);
                break;
            case 5:
                findByState(data, CAPACITY);
                break;
            case 6:
                findByCounty(data, CAPACITY);
                break;
            case 7:
                saveObservations(data, CAPACITY);
                break;
            case 8:
                loadObservations(data, CAPACITY); // Replaces the array contents with the CSV
                break;
            case 9:
                createHistogram(data, CAPACITY);
                break;
            case 10:
                calculateCentralTendency(data, CAPACITY);
                break;
            case 11:
                done = true;
                break;
            default:
                pressAnyKey("Invalid option! Enter a number from 1 through 11."); // Pauses after an invalid menu selection
                break;
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}
