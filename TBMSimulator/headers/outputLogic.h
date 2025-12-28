//
// Created by danie on 11/25/2025.
//

#ifndef UNTITLED1_SVGLOGIC_H
#define UNTITLED1_SVGLOGIC_H

void svg (const TurtleBot *turtleBot, char fileName[200]);
void svgNoWheels (const TurtleBot *turtleBot, char fileName[200]);
void svgHistogram(const TurtleBot *turtleBot, const char *baseName);
void printStatistics(TurtleBot *turtleBot);

#endif //UNTITLED1_SVGLOGIC_H