/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Jadiel Ortiz Rodriguez]
 * Project: CoRe Data Analyzer
 * Description: Declares Save and Load for swingStatesDF_50.csv (options 7 and 8).
 * Due Date: December 2, 2026
 */
#ifndef FILEIO_H
#define FILEIO_H

#include "observation.h" // Makes Observation available as a parameter type

void saveObservations(const Observation data[], int capacity); // Option 7: writes occupied observations to the CSV
void loadObservations(Observation data[], int capacity); // Option 8: replaces memory with the CSV contents

#endif
