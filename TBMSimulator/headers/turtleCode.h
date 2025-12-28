//
// Created by danie on 11/14/2025.
//

#ifndef UNTITLED1_TURTLECODE_H
#define UNTITLED1_TURTLECODE_H
#include <stdint.h>

// This struct is used to store the change in positions for the pen of the turtleBot.
typedef struct {
    // Initial Position.
    double x1, y1;
    // Final Position.
    double x2, y2;
    // Pen State During Movement.
    bool penDown;
} LineSegment;

// This struct similarly to "LineSegment", Stores the change in positions for a wheel.
typedef struct {
    // Initial position.
    double x1, y1;
    // Final position.
    double x2, y2;
} WheelLines;

// This struct is used to store all relevant values of the movement statistics of the turtleBot.
typedef struct {
    int forwardMoves;
    int backwardMoves;
    int pirouetteRight;
    int pirouetteLeft;

    int singleWheelRightCW;
    int singleWheelRightCCW;
    int singleWheelLeftCW;
    int singleWheelLeftCCW;
} MovementStatistics;

// Struct used to store wheel movement step sequences.
typedef struct {
    int length;
    int rightCW;
    int rightCCW;
    int leftCW;
    int leftCCW;
} SequenceRow;


// This struct stores all relevant technical and mathematical information about the turtleBot.
typedef struct {

    // Calibration.
    double wheel_diameter;
    double axle_length;
    double steps_per_wheel_rotation;

    // Step Data.
    uint8_t* steps; // Steps Array.
    int totalSteps; // Total Number of steps.

    // Movement Statistics.
    MovementStatistics stats;
    SequenceRow *sequenceRows;
    int sequenceRowCount;

    // Position + Angle (in radians).
    double x;
    double y;
    double angle;

    // Offset used to calculate the position of the wheels relative to the pen of the robot.
    double wheelsOffSet;

    // Pen state.
    bool penDown;

    // SVG Resolution (scaling factor).
    double resolution;

    // Line segments for SVG output.
    LineSegment *penLines; // Lines for when the pen is Down.
    WheelLines *leftWheelLines; // Lines for the left wheel.
    WheelLines *rightWheelLines; // Lines for the right wheel.
    int lineCount; // Number of lines in the drawing.

} TurtleBot;

void initializeBot (TurtleBot *turtleBot);
void initializeArrays (TurtleBot *turtleBot);
void runSimulation (TurtleBot *turtleBot);

#endif //UNTITLED1_TURTLECODE_H