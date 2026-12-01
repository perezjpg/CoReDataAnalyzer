/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Jadiel Ortiz Rodriguez]
 * Project: CoRe Data Analyzer
 * Description: Defines Save and Load for swingStatesDF_50.csv (options 7 and 8).
 * Due Date: December 2, 2026
 */
#include <iostream> // Provides terminal output
#include <fstream> // Provides file input and output
#include <sstream> // Provides CSV field parsing
#include <iomanip> // Provides fixed decimal formatting
#include <string> // Provides file and field names
#include <vector> // Provides temporary load storage
#include "fileIO.h" // Checks the definitions against their declarations
#include "utils.h" // Provides pressAnyKey

using namespace std;

const string OBSERVATION_FILE = "swingStatesDF_50.csv";

string csvField(const string &value) {                      // CSV fields with delimiters or quotes must be wrapped and escaped.
    bool requiresQuotes = value.find(',') != string::npos ||
                          value.find('"') != string::npos ||
                          value.find('\n') != string::npos;
    if (!requiresQuotes) {
        return value;
    }

    string escaped;
    escaped.push_back('"');
    for (char character : value) {
        if (character == '"') {
            escaped += "\"\"";
        } else {
            escaped.push_back(character);
        }
    }
    escaped.push_back('"');
    return escaped;
}

bool parseCsvLine(const string &line, vector<string> &fields) {
    fields.clear();
    string field;
    bool insideQuotes = false;

    for (size_t index = 0; index < line.size(); index++) {
        char character = line[index];
        if (character == '"') {
            if (insideQuotes && index + 1 < line.size() && line[index + 1] == '"') { // Two quotes inside a quoted field represent one literal quote.
                field.push_back('"');
                index++;
            } else {
                insideQuotes = !insideQuotes;
            }
        } else if (character == ',' && !insideQuotes) {
            fields.push_back(field);
            field.clear();
        } else {
            field.push_back(character);
        }
    }

    if (insideQuotes) {
        return false;
    }
    fields.push_back(field);
    return true;
}

bool parseInteger(const string &text, int &value) {
    if (text.empty()) {
        return false;
    }
    istringstream input(text);
    char extra = '\0';
    // Reject trailing non-whitespace characters instead of accepting partial numbers.
    if (!(input >> value) || (input >> ws && input.get(extra))) {
        return false;
    }
    return true;
}

bool parseDouble(const string &text, double &value) {
    if (text.empty()) {
        return false;
    }
    istringstream input(text);
    char extra = '\0';
    // Reject trailing non-whitespace characters instead of accepting partial numbers.
    if (!(input >> value) || (input >> ws && input.get(extra))) {
        return false;
    }
    return true;
}

void saveObservations(const Observation data[], int capacity) {
    cout << "\nSAVE OBSERVATIONS TO FILE\n";
    cout << "---------------------------------------------------\n";

    ofstream output(OBSERVATION_FILE);
    if (!output) {
        pressAnyKey("Could not open " + OBSERVATION_FILE + " for writing.");
        return;
    }

    output << "id,state,county,total_votes,dem_votes,rep_votes,dem_share\n";
    output << fixed << setprecision(2);

    int savedCount = 0;
    for (int index = 0; index < capacity; index++) {
        if (data[index].isEmpty) {
            continue;
        }

        output << data[index].id << ','
               << csvField(data[index].state) << ','
               << csvField(data[index].county) << ','
               << data[index].totalVotes << ','
               << data[index].democraticVotes << ','
               << data[index].republicanVotes << ','
               << data[index].democraticShare << '\n';
        savedCount++;
    }

    if (!output) {
        pressAnyKey("An error occurred while writing " + OBSERVATION_FILE + ".");
        return;
    }

    pressAnyKey("Observations saved: " + to_string(savedCount));
}

void loadObservations(Observation data[], int capacity) {
    cout << "\nLOAD OBSERVATIONS FROM FILE\n";
    cout << "---------------------------------------------------\n";

    ifstream input(OBSERVATION_FILE);
    if (!input) {
        pressAnyKey("Could not open " + OBSERVATION_FILE + " for reading.");
        return;
    }

    // Keep parsed rows separate so a bad file cannot partially replace the current data.
    vector<Observation> loaded;
    string line;
    if (!getline(input, line)) {
        pressAnyKey("The observation file is empty.");
        return;
    }

    while (getline(input, line) && loaded.size() < static_cast<size_t>(capacity)) {
        if (line.empty()) {
            continue;
        }

        vector<string> fields;
        if (!parseCsvLine(line, fields) || fields.size() != 7) {
            pressAnyKey("Could not load " + OBSERVATION_FILE + ": invalid CSV row.");
            return;
        }

        Observation observation;
        observation.state = fields[1];
        observation.county = fields[2];
        if (!parseInteger(fields[0], observation.id) ||
            !parseInteger(fields[3], observation.totalVotes) ||
            !parseInteger(fields[4], observation.democraticVotes) ||
            !parseInteger(fields[5], observation.republicanVotes) ||
            !parseDouble(fields[6], observation.democraticShare)) {
            pressAnyKey("Could not load " + OBSERVATION_FILE + ": invalid numeric value.");
            return;
        }

        if (observation.state.empty() || observation.county.empty() ||
            observation.totalVotes < 0 || observation.democraticVotes < 0 ||
            observation.republicanVotes < 0 || observation.democraticShare < 0.0 ||
            observation.democraticShare > 100.0) {
            pressAnyKey("Could not load " + OBSERVATION_FILE + ": invalid observation value.");
            return;
        }

        observation.isEmpty = false;
        loaded.push_back(observation);
    }

    // Clear old records only after every loaded row has passed validation.
    for (int index = 0; index < capacity; index++) {
        data[index] = Observation();
    }
    for (size_t index = 0; index < loaded.size(); index++) {
        data[index] = loaded[index];
    }

    pressAnyKey("Observations loaded: " + to_string(loaded.size()));
}
