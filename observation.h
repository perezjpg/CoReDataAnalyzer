/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: Johnatanel Perez Lopez and Jadiel Ortiz Rodriguez
 * Project: CoRe Data Analyzer
 * Description: Defines the Observation record and the data frame capacity shared by every file.
 * Due Date: December 2, 2026
 */
#ifndef OBSERVATION_H
#define OBSERVATION_H

#include <string> // Provides the string fields used by each observation

const int CAPACITY = 100; // Maximum number of observations the data frame can hold

struct Observation {
    int id = 0; // Unique identifier read from the CSV or entered by the user
    std::string state; // State abbreviation, such as PA, OH or FL
    std::string county; // Complete county name, which can contain spaces
    int totalVotes = 0;
    int democraticVotes = 0;
    int republicanVotes = 0;
    double democraticShare = 0.0; // Percentage from 0 through 100
    bool isEmpty = true; // Marks each newly created slot as available; never saved in the CSV
};

#endif
