//
// Created by danie on 12/9/2025.
//

#ifndef TURTLEBOT_SEQUENCELOGIC_H
#define TURTLEBOT_SEQUENCELOGIC_H
#include "turtleCode.h"


// Function which analyses the step data and records the sequence statistics.
void analyseSequences(TurtleBot *turtleBot);
// Function used to print the sequence statistics in the required table format.
void printSequenceTable(TurtleBot *turtleBot);

void analyseSequence(TurtleBot *turtleBot);

#endif //TURTLEBOT_SEQUENCELOGIC_H