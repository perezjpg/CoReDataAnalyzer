/*
 * Course: COEN 2210 - Introduction to Programming
 * Name: Johnatanel Perez Lopez and Jadiel Ortiz Rodriguez
 * Project: CoRe Data Analyzer
 * Description: Declares the input and pause helpers reused from the Basic Integer Calculator.
 * Due Date: December 2, 2026
 */
#ifndef UTILS_H
#define UTILS_H

#include <string> // Provides the message type used by the pause helper

void pressAnyKey(std::string message); // Retains the original helper name; waits for Enter
bool readInteger(int &value); // Returns false if input ends before a whole number is entered
int getOptionFromUser(); // Retries invalid input and returns 11 when input ends

#endif
