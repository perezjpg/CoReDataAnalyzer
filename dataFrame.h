/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: Johnatanel Perez Lopez
 * Project: CoRe Data Analyzer
 * Description: Declares the in-memory operations: display, add, delete and search (options 1 through 6).
 * Due Date: December 2, 2026
 */
#ifndef DATAFRAME_H
#define DATAFRAME_H

#include "observation.h" // Makes Observation available as a parameter type

int findById(const Observation data[], int capacity, int targetId); // Returns the index of an occupied match, or -1
int findEmptySlot(const Observation data[], int capacity); // Returns the first empty index, or -1 when full

void displayTableHeader(); // Prints the column labels shared by Display and both Find options
void displayObservationRow(Observation observation); // Prints one aligned table row for an occupied observation
void displayTableFooter(); // Prints the closing line of the table

void displayDataFrame(const Observation data[], int capacity); // Option 1
void displayOneObservation(const Observation data[], int capacity); // Option 2
void addObservation(Observation data[], int capacity); // Option 3
void deleteObservation(Observation data[], int capacity); // Option 4
void findByState(const Observation data[], int capacity); // Option 5
void findByCounty(const Observation data[], int capacity); // Option 6

#endif
