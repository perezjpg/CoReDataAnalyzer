/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: [Jadiel Ortiz Rodriguez]
 * Project: CoRe Data Analyzer
 * Description: Declares the histogram bonus and the measures of central tendency (options 9 and 10).
 * Due Date: December 2, 2026
 */
#ifndef STATS_H
#define STATS_H

#include "observation.h" // Makes Observation available as a parameter type

void createHistogram(const Observation data[], int capacity); // Option 9 (bonus)
void calculateCentralTendency(const Observation data[], int capacity); // Option 10: mean, median and mode

#endif
