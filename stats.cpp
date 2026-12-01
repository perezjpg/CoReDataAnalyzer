/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Jadiel Ortiz Rodriguez]
 * Project: CoRe Data Analyzer
 * Description: Defines the histogram bonus and the measures of central tendency (options 9 and 10).
 * Due Date: December 2, 2026
 */
#include <iostream> // Provides terminal output
#include <iomanip> // Provides fixed decimal formatting
#include <string> // Provides numeric labels
#include <vector> // Provides storage for sorting and mode calculations
#include <algorithm> // Provides sorting
#include <cmath> // Provides finite-number checks
#include "stats.h" // Checks the definitions against their declarations
#include "utils.h" // Provides pressAnyKey

using namespace std;

double calculateMean(const vector<double> &values) {
    if (values.empty()) {
        return 0.0;
    }
    double sum = 0.0;
    for (double value : values) {
        sum += value;
    }
    return sum / static_cast<double>(values.size());
}

double calculateMedian(vector<double> values) {
    if (values.empty()) {
        return 0.0;
    }
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2.0;
}

bool calculateMode(const vector<double> &values, double &mode) {
    if (values.empty()) {
        return false;
    }

    // Sorting groups equal values so the most frequent value can be counted in one pass.
    vector<double> sorted = values;
    sort(sorted.begin(), sorted.end());
    double bestValue = sorted[0];
    int bestCount = 1;
    int currentCount = 1;

    for (size_t index = 1; index < sorted.size(); index++) {
        if (sorted[index] == sorted[index - 1]) {
            currentCount++;
        } else {
            if (currentCount > bestCount) {
                bestCount = currentCount;
                bestValue = sorted[index - 1];
            }
            currentCount = 1;
        }
    }
    if (currentCount > bestCount) {
        bestValue = sorted.back();
    }

    // A mode is reported only when at least one value appears more than once.
    if (bestCount <= 1) {
        return false;
    }
    mode = bestValue;
    return true;
}

void printMeasure(const string &label, const vector<double> &values) {
    double mean = calculateMean(values);
    double median = calculateMedian(values);
    double mode = 0.0;
    bool hasMode = calculateMode(values, mode);

    cout << label << '\n';
    cout << "  Mean: " << fixed << setprecision(2) << mean << '\n';
    cout << "  Median: " << fixed << setprecision(2) << median << '\n';
    if (hasMode) {
        cout << "  Mode: " << fixed << setprecision(2) << mode << '\n';
    } else {
        cout << "  Mode: no repeated value\n";
    }
}

void createHistogram(const Observation data[], int capacity) {
    cout << "\nCREATE HISTOGRAM\n";
    cout << "---------------------------------------------------\n";

    int bins[10] = {};
    int occupiedCount = 0;
    for (int index = 0; index < capacity; index++) {
        if (data[index].isEmpty) {
            continue;
        }

        double share = data[index].democraticShare;
        if (!isfinite(share)) {
            continue;
        }
        if (share < 0.0) {
            share = 0.0;
        } else if (share > 100.0) {
            share = 100.0;
        }

        // Put exactly 100% in the final bin instead of creating an eleventh bin.
        int bin = static_cast<int>(share / 10.0);
        if (bin > 9) {
            bin = 9;
        }
        bins[bin]++;
        occupiedCount++;
    }

    if (occupiedCount == 0) {
        pressAnyKey("The Data Frame is empty!");
        return;
    }

    cout << "Democratic vote share histogram\n";
    for (int bin = 0; bin < 10; bin++) {
        cout << setw(3) << bin * 10 << "-" << setw(3) << (bin + 1) * 10 - 1 << "% | ";
        for (int star = 0; star < bins[bin]; star++) {
            cout << '*';
        }
        cout << " (" << bins[bin] << ")\n";
    }
    pressAnyKey("Observations in histogram: " + to_string(occupiedCount));
}

void calculateCentralTendency(const Observation data[], int capacity) {
    cout << "\nMEASURES OF CENTRAL TENDENCY\n";
    cout << "---------------------------------------------------\n";

    // Calculate each measure from occupied records only.
    vector<double> totalVotes;
    vector<double> democraticVotes;
    vector<double> republicanVotes;
    vector<double> democraticShares;

    for (int index = 0; index < capacity; index++) {
        if (!data[index].isEmpty) {
            totalVotes.push_back(static_cast<double>(data[index].totalVotes));
            democraticVotes.push_back(static_cast<double>(data[index].democraticVotes));
            republicanVotes.push_back(static_cast<double>(data[index].republicanVotes));
            democraticShares.push_back(data[index].democraticShare);
        }
    }

    if (totalVotes.empty()) {
        pressAnyKey("The Data Frame is empty!");
        return;
    }

    printMeasure("Total Votes:", totalVotes);
    printMeasure("Democratic Votes:", democraticVotes);
    printMeasure("Republican Votes:", republicanVotes);
    printMeasure("Democratic Share:", democraticShares);
    pressAnyKey("Central tendency calculations complete.");
}
