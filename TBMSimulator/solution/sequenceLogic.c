#include "../headers/sequenceLogic.h"
#include "../headers/turtleCode.h"
#include <stdio.h>
#include <stdlib.h>

// Define the bits that correspond to each atomic step type.
#define LCW    0b00000001  // bit 0
#define LCCW   0b00000010  // bit 1
#define RCW    0b00000100  // bit 2
#define RCCW   0b00001000  // bit 3
#define PENUP  0b00010000  // bit 4
#define PENDOWN  0b00100000  // bit 5

// Definitions for single-wheeled movement.
#define SINGLE_LCW(step)    ((step & LCW)  && !(step & (RCW|RCCW|LCCW)))
#define SINGLE_LCCW(step)   ((step & LCCW) && !(step & (RCW|RCCW|LCW)))
#define SINGLE_RCW(step)    ((step & RCW)  && !(step & (LCW|LCCW|RCCW)))
#define SINGLE_RCCW(step)   ((step & RCCW) && !(step & (LCW|LCCW|RCW)))


/**
 * This helper function returns an existing row with the same sequence length.
 * If no such row exists, we create a new one.
 * @param turtleBot
 * @param length The sequence length we want to store.
 */
SequenceRow* getSequenceRow(TurtleBot *turtleBot, int length) {

    // Look for an existing row with this sequence length.
    for (int i = 0; i < turtleBot->sequenceRowCount; i++) {
        if (turtleBot->sequenceRows[i].length == length) {
            return &turtleBot->sequenceRows[i];
        }
    }

    // Create a new row.
    turtleBot->sequenceRows =
        realloc(turtleBot->sequenceRows,
                (turtleBot->sequenceRowCount + 1) * sizeof(SequenceRow));

    if (!turtleBot->sequenceRows) {
        printf("Memory Allocation failed...\n");
        return NULL;
    }

    // Initialise the new last row directly.
    turtleBot->sequenceRows[turtleBot->sequenceRowCount].length   = length;
    turtleBot->sequenceRows[turtleBot->sequenceRowCount].rightCW  = 0;
    turtleBot->sequenceRows[turtleBot->sequenceRowCount].rightCCW = 0;
    turtleBot->sequenceRows[turtleBot->sequenceRowCount].leftCW   = 0;
    turtleBot->sequenceRows[turtleBot->sequenceRowCount].leftCCW  = 0;

    // Return pointer to that row, then increment count.
    SequenceRow *result =
        &turtleBot->sequenceRows[turtleBot->sequenceRowCount];

    turtleBot->sequenceRowCount++;

    return result;
}

/**
 * This function increments the correct counter inside the sequence row.
 * The 'movementType' values are:
 * 1 = RCW, 2 = RCCW, 3 = LCW, 4 = LCCW.
 * @param turtleBot
 * @param length length of the sequence.
 * @param movementType type of movement.
 */
void updateSequence(TurtleBot *turtleBot, int length, int movementType) {

    SequenceRow *row = getSequenceRow(turtleBot, length);
    if (!row) return;

    if (movementType == 1)      row->rightCW++;
    else if (movementType == 2) row->rightCCW++;
    else if (movementType == 3) row->leftCW++;
    else if (movementType == 4) row->leftCCW++;
}

/**
 * This function performs the sequence detection logic.
 * We keep track of the previous direction and how long it lasted.
 * Only single-wheeled steps count toward a sequence.
 * @param turtleBot
 */

void analyseSequence(TurtleBot *turtleBot) {

    turtleBot->sequenceRows = NULL;
    turtleBot->sequenceRowCount = 0;

    int previousStep = 0;      // 1=RCW, 2=RCCW, 3=LCW, 4=LCCW
    int previousCount = 0;

    for (int i = 0; i < turtleBot->totalSteps; i++) {

        uint8_t step = turtleBot->steps[i];
        int currentStep = 0;

        // Determine what single-wheel movement we have.
        if (SINGLE_RCW(step))       currentStep = 1;
        else if (SINGLE_RCCW(step)) currentStep = 2;
        else if (SINGLE_LCW(step))  currentStep = 3;
        else if (SINGLE_LCCW(step)) currentStep = 4;
        else                        currentStep = 0;

        // Continue the ongoing sequence if we are still on the same type of step.
        if (currentStep == previousStep) {
            if (currentStep != 0) previousCount++;
        }
        else {
            // If direction changed, store previous sequence.
            if (previousStep != 0) {
                updateSequence(turtleBot, previousCount, previousStep);
            }

            // Reset for new sequence.
            if (currentStep != 0) previousCount = 1;
            else previousCount = 0;

            previousStep = currentStep;
        }
    }

    // Store the final sequence.
    if (previousStep != 0) {
        updateSequence(turtleBot, previousCount, previousStep);
    }
}

/**
 * This Function Prints out the Sequence Table.
 * The format follows the example provided inside the assignment brief.
 * @param turtleBot
 */
void printSequenceTable(TurtleBot *turtleBot) {

    if (turtleBot->sequenceRowCount == 0) {
        printf("No single-wheel movement sequences detected.\n");
        return;
    }

    printf("\nstep count   right CCW   right CW   left CCW   left CW\n");

    for (int i = 0; i < turtleBot->sequenceRowCount; i++) {

        SequenceRow *row = &turtleBot->sequenceRows[i];

        printf("%-11d %-11d %-10d %-10d %-10d\n",
               row->length,
               row->rightCCW,
               row->rightCW,
               row->leftCCW,
               row->leftCW);
    }

    printf("\n");
}
