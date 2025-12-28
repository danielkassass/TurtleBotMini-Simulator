//
// Created by danie on 11/14/2025.
//

#ifndef UNTITLED1_TURTLEBOT_H
#define UNTITLED1_TURTLEBOT_H
#include "turtleCode.h"

//My Functions For File Reading and storing Values in variables.
void loadCalibration(TurtleBot *turtle, const char* calibration_file);
void handleCalibration(TurtleBot *turtle);
void loadStepData(TurtleBot *turtle);
void handleStepData(TurtleBot *turtle);


#endif //UNTITLED1_TURTLEBOT_H