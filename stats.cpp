/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: Jadiel Ortiz Rodriguez
 * Project: CoRe Data Analyzer
 * Description: Defines the histogram bonus and the measures of central tendency (options 9 and 10).
 * Due Date: December 2, 2026
 */
#include <iostream> // Provides terminal input and output
#include <iomanip> // Provides setw, fixed and setprecision
#include <string> // Provides the column name and getline
#include "stats.h" // Checks the definitions against their declarations
#include "utils.h" // Provides pressAnyKey

using namespace std;

const int BIN_COUNT = 10; // The project asks for ten bins of 10 percentage points each

// Helpers used only in this file, written like the Lab 12 starter.
int copyColumn(const Observation data[], int capacity, string columnName, double values[]);
void selectionSort(double values[], int count);
double calculateMean(const double values[], int count);
double calculateMedian(const double sortedValues[], int count);
void displayModes(const double sortedValues[], int count);

// Copies the chosen column from occupied slots into values and returns how many were copied.
int copyColumn(const Observation data[], int capacity, string columnName, double values[]) {
    int valueCount = 0;
    for (int index = 0; index < capacity; index++) {
        if (data[index].isEmpty) {
            continue; // Statistics use occupied observations only
        }
        if (columnName == "total_votes") {
            values[valueCount] = data[index].totalVotes;
        } else if (columnName == "dem_votes") {
            values[valueCount] = data[index].democraticVotes;
        } else if (columnName == "rep_votes") {
            values[valueCount] = data[index].republicanVotes;
        } else {
            values[valueCount] = data[index].democraticShare;
        }
        valueCount++;
    }
    return valueCount;
}

// Selection sort from Lab 12: each pass finds the smallest remaining value and moves it to the front.
void selectionSort(double values[], int count) {
    for (int start = 0; start < count - 1; start++) {
        int minIndex = start;
        for (int index = start + 1; index < count; index++) {
            if (values[index] < values[minIndex]) {
                minIndex = index;
            }
        }
        double temp = values[start]; // Swaps using a temporary variable so no value is lost
        values[start] = values[minIndex];
        values[minIndex] = temp;
    }
}

double calculateMean(const double values[], int count) {
    double total = 0.0;
    for (int index = 0; index < count; index++) {
        total += values[index];
    }
    return total / count; // count is never 0 here, because the caller checks for an empty Data Frame first
}

double calculateMedian(const double sortedValues[], int count) {
    int middle = count / 2;
    if (count % 2 == 1) {
        return sortedValues[middle]; // Odd count: the single middle value
    }
    return (sortedValues[middle - 1] + sortedValues[middle]) / 2.0; // Even count: average keeps the decimal part
}

// Equal values sit next to each other after sorting, so each group can be counted in one pass.
void displayModes(const double sortedValues[], int count) {
    // First pass: find the largest group size.
    int maxFrequency = 1;
    int currentFrequency = 1;
    for (int index = 1; index < count; index++) {
        if (sortedValues[index] == sortedValues[index - 1]) {
            currentFrequency++;
        } else {
            currentFrequency = 1;
        }
        if (currentFrequency > maxFrequency) { // Checked on every step, so the last group is not missed
            maxFrequency = currentFrequency;
        }
    }

    if (maxFrequency == 1) {
        cout << "N/A\n"; // No value repeats
        return;
    }

    // Second pass: print every value whose group reaches that size, so ties all appear.
    bool printedOne = false;
    currentFrequency = 1;
    for (int index = 1; index <= count; index++) {
        if (index < count && sortedValues[index] == sortedValues[index - 1]) {
            currentFrequency++;
        } else {
            // The group that ends at index - 1 is complete here.
            if (currentFrequency == maxFrequency) {
                if (printedOne) {
                    cout << ", ";
                }
                cout << sortedValues[index - 1];
                printedOne = true;
            }
            currentFrequency = 1;
        }
    }
    cout << '\n';
}

void createHistogram(const Observation data[], int capacity) {
    cout << "\nHISTOGRAM OPTION\n";
    cout << "---------------------------------------------------\n";
    cout << "Column name: DEM SHARE\n";
    cout << "---------------------------------------------------\n";

    // Counts how many observations fall in each 10-point interval.
    int binCounts[BIN_COUNT] = {};
    int occupiedCount = 0;
    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty) {
            int bin = static_cast<int>(data[index].democraticShare / 10); // 0 to 9.99 goes to bin 0, 10 to 19.99 to bin 1, ...
            if (bin == BIN_COUNT) {
                bin = BIN_COUNT - 1; // Exactly 100 belongs in the last interval, 90-100
            }
            binCounts[bin]++;
            occupiedCount++;
        }
    }

    if (occupiedCount == 0) {
        pressAnyKey("The data frame is empty!");
        return;
    }

    int maxCount = 0;
    for (int bin = 0; bin < BIN_COUNT; bin++) {
        if (binCounts[bin] > maxCount) {
            maxCount = binCounts[bin];
        }
    }

    // Builds the picture in a matrix of characters: row 0 is the bottom level of the chart.
    char chart[CAPACITY][BIN_COUNT];
    for (int level = 0; level < maxCount; level++) {
        for (int bin = 0; bin < BIN_COUNT; bin++) {
            if (level < binCounts[bin]) {
                chart[level][bin] = '*';
            } else {
                chart[level][bin] = ' ';
            }
        }
    }

    cout << "\nObservation count\n";
    for (int level = maxCount - 1; level >= 0; level--) { // Prints from the top row down
        cout << right << setw(2) << level + 1 << " |";
        for (int bin = 0; bin < BIN_COUNT; bin++) {
            cout << "   " << chart[level][bin] << "   "; // Each column is 7 characters wide with the star in the middle
        }
        cout << '\n';
    }
    cout << " 0 + ----------------------------------------------------------------------\n";
    cout << "    ";
    for (int bin = 0; bin < BIN_COUNT; bin++) {
        string label = to_string(bin * 10) + "-" + to_string(bin * 10 + 10);
        cout << " " << left << setw(6) << label;
    }
    cout << "\n     Democratic share (%)\n";
    pressAnyKey("Observations in histogram: " + to_string(occupiedCount));
}

void calculateCentralTendency(const Observation data[], int capacity) {
    cout << "\nMEASURES OF CENTRAL TENDENCY BY COLUMN\n";
    cout << "---------------------------------------------------\n";
    cout << "Enter COLUMN name: ";

    string columnName;
    if (!getline(cin, columnName)) {
        return; // Input ended
    }
    cout << "---------------------------------------------------\n";

    // Only the four numeric CSV columns are allowed; id, state and county are not statistics.
    if (columnName != "total_votes" && columnName != "dem_votes"
        && columnName != "rep_votes" && columnName != "dem_share") {
        pressAnyKey("The selected column name is not valid!");
        return;
    }

    double sortedValues[CAPACITY] = {}; // A separate copy, so sorting never changes the observations or their order
    int valueCount = copyColumn(data, capacity, columnName, sortedValues);
    if (valueCount == 0) {
        pressAnyKey("The Data Frame is empty! There are no values to calculate.");
        return;
    }
    selectionSort(sortedValues, valueCount);

    cout << fixed << setprecision(2) << left;
    cout << setw(7) << "COLUMN" << ": " << columnName << '\n';
    cout << setw(7) << "MEAN" << ": " << calculateMean(sortedValues, valueCount) << '\n';
    cout << setw(7) << "MEDIAN" << ": " << calculateMedian(sortedValues, valueCount) << '\n';
    cout << setw(7) << "MODE" << ": ";
    if (columnName != "dem_share") {
        cout << setprecision(0); // Vote counts are whole numbers, so the mode prints without decimals
    }
    displayModes(sortedValues, valueCount);
    cout << setprecision(2); // Restores two decimals for the rest of the program
    cout << "---------------------------------------------------\n";
    pressAnyKey("Done!");
}
