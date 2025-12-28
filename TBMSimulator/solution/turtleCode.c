#include "../headers/turtleCode.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

#include "sequenceLogic.h"
#include "../headers/outputLogic.h"

// Macro Definitions.

// Define the value of PI
#define PI 3.14159265

// Define the bits that correspond to each atomic step type.
#define LCW    0b00000001  // bit 0
#define LCCW   0b00000010  // bit 1
#define RCW    0b00000100  // bit 2
#define RCCW   0b00001000  // bit 3
#define PENUP  0b00010000  // bit 4
#define PENDOWN  0b00100000  // bit 5

// Define using bitmasks, the bits for the basic movements.
#define FORWARD(step)         ( ( (step) & LCW)  && ((step) & RCCW)   )
#define BACKWARD(step)        ( ( (step) & LCCW) && ((step) & RCW)    )
#define PIROUETTE_RIGHT(step) ( ( (step) & LCW)  && ((step) & RCW)    )
#define PIROUETTE_LEFT(step)  ( ( (step) & LCCW) && ((step) & RCCW)   )

// Definitions for single-wheeled movement.
#define SINGLE_LCW(step)    ((step & LCW)  && !(step & (RCW|RCCW|LCCW)))
#define SINGLE_LCCW(step)   ((step & LCCW) && !(step & (RCW|RCCW|LCW)))
#define SINGLE_RCW(step)    ((step & RCW)  && !(step & (LCW|LCCW|RCCW)))
#define SINGLE_RCCW(step)   ((step & RCCW) && !(step & (LCW|LCCW|RCW)))

// There is no definition for the 6th and 7th bit since we do not consider "FULL RANGE".

// This function is used to initialize all the bots values to their default values.
void initializeBot (TurtleBot *turtleBot) {
    // Initialize pen positions.
    turtleBot->angle = 0.0f;
    turtleBot->x = 105.0f;
    turtleBot->y = 148.5f;
    // Initialize TurtleBot Calibrations.
    turtleBot->axle_length = 0.0f;
    turtleBot->wheel_diameter = 0.0f;
    turtleBot->steps_per_wheel_rotation = 0.0f;
    // Initialize Dynamic Arrays, this is to avoid the danger of dangling pointers.
    turtleBot->penLines        = NULL;
    turtleBot->rightWheelLines = NULL;
    turtleBot->leftWheelLines  = NULL;
    turtleBot->sequenceRows    = NULL;
    turtleBot->steps           = NULL;
    turtleBot->lineCount       = 0;
    turtleBot->sequenceRowCount= 0;
    // Initialize pen state.
    turtleBot-> penDown = false;
    // Initialize Statistics.
    turtleBot->stats.forwardMoves = 0;
    turtleBot->stats.backwardMoves = 0;
    turtleBot->stats.pirouetteRight = 0;
    turtleBot->stats.pirouetteLeft = 0;
    turtleBot->stats.singleWheelRightCW = 0;
    turtleBot->stats.singleWheelRightCCW = 0;
    turtleBot->stats.singleWheelLeftCW = 0;
    turtleBot->stats.singleWheelLeftCCW = 0;
}

// Function used to covert degrees to radians.
double degToRad(double deg) {
    return deg * (M_PI / 180.0f);
}

// This function calculates the Distance a full wheel rotation makes the turtleBot move.
double calculateDistancePerStep(TurtleBot *turtleBot) {
    double circumference = M_PI * turtleBot->wheel_diameter;
    double distancePerStep = circumference / turtleBot->steps_per_wheel_rotation;
    return distancePerStep;
}

// This function calculates the angle at which a step tilts the turtleBot.
double calculateStepAngle(TurtleBot *turtleBot) {
    double distancePerStep = calculateDistancePerStep(turtleBot);
    return (distancePerStep / (turtleBot->axle_length * 2.0f * M_PI)) * 360.0f;
}

// This function calculates the angle at which the turtleBot tilts when it pirouettes.
double calculatePirouetteAngle(TurtleBot *turtleBot) {
    double stepAngle = calculateStepAngle(turtleBot);
    double pirouetteAngle = stepAngle * 2;
    return pirouetteAngle;
}

// This function calculates the new position of the turtleBot after it moves forwards.
void forward(TurtleBot *turtleBot, double stepDistance) {
    double rad = degToRad(turtleBot->angle);
    turtleBot->x += stepDistance * sin(rad);
    turtleBot->y -= stepDistance * cos(rad);
}
// This function calculates the new position of the turtleBot after it moves backwards.
void backward(TurtleBot *turtleBot, double stepDistance) {
    double rad = degToRad(turtleBot->angle);
    turtleBot->x -= stepDistance * sin(rad);
    turtleBot->y += stepDistance * cos(rad);
}

// This function checks that the TurtleBot Has been Calibrated.
bool isCalibrated (TurtleBot *turtleBot) {
    if (turtleBot->wheel_diameter == 0.0f || turtleBot->axle_length == 0.0f || turtleBot->steps_per_wheel_rotation == 0) {
        printf("The Turtle Bot has not been calibrated!, Please select a calibration file to proceed\n");
        return false;
    } else return true;
}
// This function checks that a step file has been selected and is stored inside the TurtleBot "Dynamic Step Array".
bool hasStepFileLoaded (TurtleBot *turtleBot) {
    if (turtleBot->steps == NULL || turtleBot->totalSteps == 0) {
        printf("No step instructions has been loaded, Please select a step file to proceed\n");
        return false;
    } else return true;
}
// This function checks is the user has inputted an appropriate resolution for the SVG.
bool hasResolution (TurtleBot *turtleBot) {
    if (turtleBot->resolution <= 0) {
        printf("No resolution has been entered...");
        return false;
    } else return true;
}

// This function is essential, It contains the logic for decoding the step data to see in which direction the robot is moving and what the movement is.
void bitDecoder(uint8_t step,TurtleBot *turtleBot) {
    // For this function I opted to use bit masks with AND operators I pre-defined the Bits to make the code more readable.

    // This logic was adapted from a Geeks for Geeks article found online.
    // ( https://www.geeksforgeeks.org/c/extract-bits-in-c/ ).

    // Change pen state.
    if ( step & PENUP ) turtleBot->penDown = 0;
    if ( step & PENDOWN ) turtleBot->penDown = 1;

    // Movement classification.

    // Forward.
    if (FORWARD(step)) {
        turtleBot->stats.forwardMoves++;
    }
    // Backward.
    else if (BACKWARD(step)) {
        turtleBot->stats.backwardMoves++;
    }
    // Pirouette Right.
    else if (PIROUETTE_RIGHT(step)) {
        turtleBot->stats.pirouetteRight++;
    }
    // Pirouette Left.
    else if (PIROUETTE_LEFT(step)) {
        turtleBot->stats.pirouetteLeft++;
    }
    // Right CW.
    else if (SINGLE_RCW(step)) {
        turtleBot->stats.singleWheelRightCW++;
    }
    // Right CCW.
    else if (SINGLE_RCCW(step)) {
        turtleBot->stats.singleWheelRightCCW++;
    }
    // Left CW.
    else if (SINGLE_LCW(step)) {
        turtleBot->stats.singleWheelLeftCW++;
    }
    // Left CCW.
    else if (SINGLE_LCCW(step)) {
        turtleBot->stats.singleWheelLeftCCW++;
    }
}

// This is a helper function used in simulateStep. The function applies the change in movement for the bot.
void applyMovement(uint8_t step, TurtleBot *turtleBot) {

    // Calculate the necessary physics values for the steps.
    double stepDistance = calculateDistancePerStep(turtleBot);
    double pirouetteAngle = calculatePirouetteAngle(turtleBot);

    // Calculate the angle change for a single-wheel turn.
    double turnAngleRad = stepDistance / turtleBot->axle_length;
    double turnAngleDeg = (turnAngleRad * 180.0) / M_PI;

    // Right Pirouette (Dual Wheel Move)
    if (PIROUETTE_RIGHT(step)) {
        turtleBot->angle += pirouetteAngle;
    }
    // Left Pirouette (Dual Wheel Move)
    else if (PIROUETTE_LEFT(step)) {
        turtleBot->angle -= pirouetteAngle;
    }
    // Forward (Dual Wheel Move)
    else if (FORWARD(step)) {
        forward(turtleBot, stepDistance);
    }
    // Backward (Dual Wheel Move)
    else if (BACKWARD(step)) {
        backward(turtleBot, stepDistance);
    }


    // Right Wheel CW.
    else if (SINGLE_RCW(step)) {
        double oldRad = degToRad(turtleBot->angle);

        // Find Pivot (Left Wheel).
        double pivotX = turtleBot->x + turtleBot->wheelsOffSet * sin(oldRad - M_PI/2.0); // Pivot is Left Wheel
        double pivotY = turtleBot->y - turtleBot->wheelsOffSet * cos(oldRad - M_PI/2.0);

        // Update Angle.
        turtleBot->angle += turnAngleDeg;

        // Calculate New Center relative to Pivot using New angle.
        double newRad = degToRad(turtleBot->angle);
        turtleBot->x = pivotX + turtleBot->wheelsOffSet * sin(newRad + M_PI/2.0);
        turtleBot->y = pivotY - turtleBot->wheelsOffSet * cos(newRad + M_PI/2.0);
    }

    // Right Wheel CCW.
    else if (SINGLE_RCCW(step)) {
        double oldRad = degToRad(turtleBot->angle);
        // Find Pivot (Left Wheel).
        double pivotX = turtleBot->x + turtleBot->wheelsOffSet * sin(oldRad - M_PI/2.0);
        double pivotY = turtleBot->y - turtleBot->wheelsOffSet * cos(oldRad - M_PI/2.0);

        // Update Angle.
        turtleBot->angle -= turnAngleDeg;

        // Calculate New Center.
        double newRad = degToRad(turtleBot->angle);
        turtleBot->x = pivotX + turtleBot->wheelsOffSet * sin(newRad + M_PI/2.0);
        turtleBot->y = pivotY - turtleBot->wheelsOffSet * cos(newRad + M_PI/2.0);
    }

    // Left Wheel CW.
    else if (SINGLE_LCW(step)) {
        double oldRad = degToRad(turtleBot->angle);

        // Find Pivot (Right Wheel).
        double pivotX = turtleBot->x + turtleBot->wheelsOffSet * sin(oldRad + M_PI/2.0); // Pivot is Right Wheel
        double pivotY = turtleBot->y - turtleBot->wheelsOffSet * cos(oldRad + M_PI/2.0);

        // Update Angle.
        turtleBot->angle += turnAngleDeg;

        // Calculate New Center relative to Pivot using New angle.
        double newRad = degToRad(turtleBot->angle);
        turtleBot->x = pivotX + turtleBot->wheelsOffSet * sin(newRad - M_PI/2.0);
        turtleBot->y = pivotY - turtleBot->wheelsOffSet * cos(newRad - M_PI/2.0);
    }

    // Left Wheel CCW.
    else if (SINGLE_LCCW(step)) {
        double oldRad = degToRad(turtleBot->angle);
        // Find Pivot (Right Wheel).
        double pivotX = turtleBot->x + turtleBot->wheelsOffSet * sin(oldRad + M_PI/2.0);
        double pivotY = turtleBot->y - turtleBot->wheelsOffSet * cos(oldRad + M_PI/2.0);

        // Update Angle.
        turtleBot->angle -= turnAngleDeg;

        // Calculate New Center.
        double newRad = degToRad(turtleBot->angle);
        turtleBot->x = pivotX + turtleBot->wheelsOffSet * sin(newRad - M_PI/2.0);
        turtleBot->y = pivotY - turtleBot->wheelsOffSet * cos(newRad - M_PI/2.0);
    }
}

/**
 * This function is the brains of the code. It stores all the positions of the Pen, Right Wheel and Left Wheel,
 * so that they can be drawn by the SVG functions.
 *
 * This function also considers the resolution of the SVG. We only record line segments when the robot has moved
 * roughly 3mm or the user-specified resolution. Another factor alongside the resolution is the pen state changing.
 * If the pen is lifted or put down, the line must be recorded immediately.
 *
 * The idea is simple. We keep track of the distance moved with each new step. First we store the initial position
 * of the pen, then we keep feeding steps into applyMovement(). Once the distance travelled reaches the resolution
 * limit, the final position is recorded and the line segments for the pen and wheels are stored.
 *
 * Runtime for this method is O(3n) -> O(n), where n is the number of steps executed.
 *
 * This function calls the helper functions declared above in order to execute the logic.
 * @param turtleBot
 */


// This function is the mother function, It calls the helper functions in order to execute the logic.
void simulateStep(TurtleBot *turtleBot) {

    // Variables used for the resolution logic.

    // Accumulated distance.
    double distanceTravelled = 0.0;
    // Last SVG point X.
    double lastX = turtleBot->x;
    // Last SVG point Y.
    double lastY = turtleBot->y;
    // Last angle.
    double lastAngle = turtleBot->angle;
    // Reset counter.
    turtleBot->lineCount = 0;

    // Loop Through each step inside the turtleBot "steps" array and compute the steps.
    for (int i = 0; i < turtleBot->totalSteps - 1; i++) {

        // Initial position.
        double x1 = turtleBot->x;
        double y1 = turtleBot->y;
        bool penBefore = turtleBot->penDown;

        uint8_t currentStep = turtleBot->steps[i];

        // Helper function calls.
        bitDecoder(currentStep, turtleBot);
        applyMovement(currentStep, turtleBot);

        // Final position.
        double x2 = turtleBot->x;
        double y2 = turtleBot->y;
        double angleEnd = turtleBot->angle;
        bool penAfter = turtleBot->penDown;

        // Calculate Distance travelled in this step.
        double dx = x2 - x1;
        double dy = y2 - y1;
        double stepDistance = sqrt(dx * dx + dy * dy);

        // Accumulate movement.
        distanceTravelled += stepDistance;

        // Check if pen state changed.
        bool penStateChanged = (penBefore != penAfter);

        // Resolution condition.
        if (distanceTravelled >= turtleBot->resolution || penStateChanged) {

            // Increase size of dynamic arrays.
            int index = turtleBot->lineCount;

            turtleBot->penLines =
                realloc(turtleBot->penLines, (index + 1) * sizeof(LineSegment));
            turtleBot->rightWheelLines =
                realloc(turtleBot->rightWheelLines, (index + 1) * sizeof(WheelLines));
            turtleBot->leftWheelLines =
                realloc(turtleBot->leftWheelLines, (index + 1) * sizeof(WheelLines));

            if (!turtleBot->penLines || !turtleBot->rightWheelLines || !turtleBot->leftWheelLines) {
                printf("Memory Allocation failed...\n");
                return;
            }

            // Record the line segments for Pen and Wheels.

            // Pen line.
            turtleBot->penLines[index].x1 = lastX;
            turtleBot->penLines[index].y1 = lastY;
            turtleBot->penLines[index].x2 = x2;
            turtleBot->penLines[index].y2 = y2;
            turtleBot->penLines[index].penDown = penAfter;

            // Right wheel.
            double rightXStart = lastX + turtleBot->wheelsOffSet * sin(degToRad(lastAngle + 90.0f));
            double rightYStart = lastY - turtleBot->wheelsOffSet * cos(degToRad(lastAngle + 90.0f));
            double rightXEnd = x2 + turtleBot->wheelsOffSet * sin(degToRad(angleEnd + 90.0f));
            double rightYEnd = y2 - turtleBot->wheelsOffSet * cos(degToRad(angleEnd + 90.0f));

            turtleBot->rightWheelLines[index].x1 = rightXStart;
            turtleBot->rightWheelLines[index].y1 = rightYStart;
            turtleBot->rightWheelLines[index].x2 = rightXEnd;
            turtleBot->rightWheelLines[index].y2 = rightYEnd;

            // Left wheel.
            double leftXStart = lastX + turtleBot->wheelsOffSet * sin(degToRad(lastAngle - 90.0f));
            double leftYStart = lastY - turtleBot->wheelsOffSet * cos(degToRad(lastAngle - 90.0f));
            double leftXEnd = x2 + turtleBot->wheelsOffSet * sin(degToRad(angleEnd - 90.0f));
            double leftYEnd = y2 - turtleBot->wheelsOffSet * cos(degToRad(angleEnd - 90.0f));

            turtleBot->leftWheelLines[index].x1 = leftXStart;
            turtleBot->leftWheelLines[index].y1 = leftYStart;
            turtleBot->leftWheelLines[index].x2 = leftXEnd;
            turtleBot->leftWheelLines[index].y2 = leftYEnd;

            // Increase line count.
            turtleBot->lineCount++;

            // Reset accumulator.
            distanceTravelled = 0.0;

            // Update last output location.
            lastX = x2;
            lastY = y2;
            lastAngle = angleEnd;
        }
    }
}


// Simulation Function, It calls method that is required to begin the simulation.
void runSimulation (TurtleBot *turtleBot) {
    // Name of the SVG
    char svgName[200];
    printf("Enter a name for the SVG file: ");
    // Retrieve User input.
    scanf("%199s", svgName);
    // Check everything is correct.
    if (!isCalibrated(turtleBot) || !hasStepFileLoaded(turtleBot) || !hasResolution(turtleBot)) return;
    // Run the simulation mathematically.
    simulateStep(turtleBot);
    // Generate the SVG.
    svg(turtleBot, svgName);
    // Generate SVG Without the wheels.
    svgNoWheels(turtleBot, svgName);
    // Print Statistics.
    printStatistics(turtleBot);
    // Analyze the Sequences
    analyseSequence(turtleBot);
    // Sequence Print
    printSequenceTable((turtleBot));
    // Histogram.
    svgHistogram(turtleBot, svgName);
    // Reset the robot.
    initializeBot(turtleBot);
}