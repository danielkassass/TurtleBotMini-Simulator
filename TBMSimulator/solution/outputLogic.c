#include <stdio.h>
#include <string.h>
#include "../headers/turtleCode.h"


/**
 * AI NOTE:
 *
 * AI was used to format the fprintf statement.
 * There was an ambiguity on how to write it in a way where the Double quotes for the print
 * Statement don't conflict with the double quotes of the SVG code.
 */

/**
 * This function Creates the SVG file with a name based on user choice.
 * As-well It loops through the elements inside the Pen and Wheel Lines Arrays and Writes them into the SVG File.
 *
 * The runtime for this function is O(PL + RW + LW),
 * Where PL -> No. of Pen Lines, RW -> No. of Right Wheel Lines, LW -> No. of Left Wheel Lines.
 *
 * @param turtleBot The current TurtleBot instance the user is using.
 * @param fileName Name that the user has chosen for the output file.
 */

void svg (const TurtleBot *turtleBot, char fileName[200]) {

    // If the input doesn't include .svg, append it to the string.
    if (!strstr(fileName, ".svg")) {
        strcat(fileName, ".svg");
    }
    // Create a file
    FILE *svgFile = fopen(fileName, "r");

    if (svgFile) {
        printf("This file already exists!, Pick another name.");
        fclose(svgFile);
        return;
    }

    // Open the file.
    svgFile = fopen(fileName, "w");

    // Error checking if there is an issue opening the file/
    if (!svgFile) {
        printf("Error opening file!\n");
    }

    // SVG File format.
    fprintf(svgFile,
        "<svg height=\"297mm\" width=\"210mm\" xmlns=\"http://www.w3.org/2000/svg\" "
        "viewBox=\"-50 -50 310 397\">\n");

    fprintf(svgFile,
            "<rect style=\"fill:none;stroke:#00008f;stroke-width:1.5\" "
            "id=\"A4sheet\" width=\"210\" height=\"297\" x=\"0\" y=\"0\"/>\n");

    // Loop through all the Line Segments for Pen,Right and Left wheel; Draw them.
    for (int i = 0; i < turtleBot->lineCount; i++) {

        LineSegment currentLineSegment = turtleBot->penLines[i];
        WheelLines rightWheelLine = turtleBot->rightWheelLines[i];
        WheelLines leftWheelLine = turtleBot->leftWheelLines[i];

        // If the bot is drawing, Use a thicker line to represent what its drawing.
        if (currentLineSegment.penDown) {
            fprintf(svgFile, "<line x1=\"%f\" y1=\"%f\" x2=\"%f\" y2=\"%f\" stroke=\"black\" stroke-width=\"1\" />\n",
                currentLineSegment.x1, currentLineSegment.y1,currentLineSegment.x2, currentLineSegment.y2);
        } else {
            fprintf(svgFile, "<line x1=\"%f\" y1=\"%f\" x2=\"%f\" y2=\"%f\" stroke=\"black\" stroke-width=\"0.5\" />\n",
                currentLineSegment.x1, currentLineSegment.y1,currentLineSegment.x2, currentLineSegment.y2);
        }
        // Right wheel.
        fprintf(svgFile,
            "<line x1=\"%f\" y1=\"%f\" x2=\"%f\" y2=\"%f\" stroke=\"green\" stroke-width=\"2\" />\n",
            rightWheelLine.x1, rightWheelLine.y1, rightWheelLine.x2, rightWheelLine.y2);

        // Left wheel.
        fprintf(svgFile,
            "<line x1=\"%f\" y1=\"%f\" x2=\"%f\" y2=\"%f\" stroke=\"red\" stroke-width=\"2\" />\n",
            leftWheelLine.x1, leftWheelLine.y1, leftWheelLine.x2, leftWheelLine.y2);
    }

    fprintf(svgFile,"</svg>");

    printf("Your File has been successfully created!");
    // Close the file
    fclose(svgFile);

}

/**
 * This function essentially does the same thing, The difference it doesn't draw the wheels.
 * Large Step Files produce images which cannot be seen due to the amount of movement the robot takes,
 * Making it nearly impossible to make out the image, This function prevents that by Just Visualizing the Drawing.
 * @param turtleBot
 */

void svgNoWheels (const TurtleBot *turtleBot, char fileName[200]) {

    // Create a temporary buffer for the new name so we don't overwrite the original.
    char noWheelsName[250];
    strcpy(noWheelsName, fileName);

    // If the input already has .svg, remove it so we can insert the suffix.
    char *dot = strstr(noWheelsName, ".svg");
    if (dot) {
        *dot = '\0'; // Terminate string at the dot
    }

    // Append the suffix and the extension.
    strcat(noWheelsName, "_noWheels.svg");

    // Create a file
    FILE *svgFile = fopen(noWheelsName, "r");

    if (svgFile) {
        printf("The file %s already exists!, Pick another name.\n", noWheelsName);
        fclose(svgFile);
        return;
    }

    // Open the file.
    svgFile = fopen(noWheelsName, "w");

    // Error checking if there is an issue opening the file/
    if (!svgFile) {
        printf("Error opening file!\n");
        return;
    }

    printf("Generating your SVG, Please be patient...\n");

    // SVG File format.
    fprintf(svgFile,
        "<svg height=\"297mm\" width=\"210mm\" xmlns=\"http://www.w3.org/2000/svg\" "
        "viewBox=\"-50 -50 310 397\">\n");

    fprintf(svgFile,
            "<rect style=\"fill:none;stroke:#00008f;stroke-width:1.5\" "
            "id=\"A4sheet\" width=\"210\" height=\"297\" x=\"0\" y=\"0\"/>\n");

    // Loop through all the Line Segments for Pen; Draw them.
    for (int i = 0; i < turtleBot->lineCount; i++) {

        LineSegment currentLineSegment = turtleBot->penLines[i];

        // If the bot is drawing, Use a thicker line to represent what its drawing.
        if (currentLineSegment.penDown) {
            fprintf(svgFile, "<line x1=\"%f\" y1=\"%f\" x2=\"%f\" y2=\"%f\" stroke=\"black\" stroke-width=\"1\" />\n",
                currentLineSegment.x1, currentLineSegment.y1,currentLineSegment.x2, currentLineSegment.y2);
        } else {
            fprintf(svgFile, "<line x1=\"%f\" y1=\"%f\" x2=\"%f\" y2=\"%f\" stroke=\"black\" stroke-width=\"0.5\" />\n",
                currentLineSegment.x1, currentLineSegment.y1,currentLineSegment.x2, currentLineSegment.y2);
        }

        // Wheels are intentionally omitted in this function.
    }

    fprintf(svgFile,"</svg>");

    printf("Your No-Wheels File (%s) has been successfully created!\n", noWheelsName);
    // Close the file
    fclose(svgFile);
}

void svgHistogram(const TurtleBot *turtleBot, const char *baseName) {

    // Create histogram filename-> name_histogram.svg.
    char fileName[250];
    snprintf(fileName, sizeof(fileName), "%s_histogram.svg", baseName);

    FILE *file = fopen(fileName, "w");
    if (!file) {
        printf("Error creating histogram file.\n");
        return;
    }

    // SVG header + outer border.
    fprintf(file,
      "<svg width=\"600\" height=\"400\" xmlns=\"http://www.w3.org/2000/svg\">\n"
      "<rect width=\"600\" height=\"400\" fill=\"white\" />\n"
      "<rect x=\"5\" y=\"5\" width=\"590\" height=\"390\" "
      "fill=\"none\" stroke=\"black\" stroke-width=\"3\" />\n"
      "<text x=\"300\" y=\"30\" font-size=\"20\" text-anchor=\"middle\">Movement Histogram</text>\n");

    // Extract stats.
    int values[8] = {
        turtleBot->stats.forwardMoves,
        turtleBot->stats.backwardMoves,
        turtleBot->stats.pirouetteRight,
        turtleBot->stats.pirouetteLeft,
        turtleBot->stats.singleWheelRightCW,
        turtleBot->stats.singleWheelRightCCW,
        turtleBot->stats.singleWheelLeftCW,
        turtleBot->stats.singleWheelLeftCCW
    };
    // Labels for the X axis.
    const char *labels[8] = {
        "Fwd", "Back", "PirR", "PirL", "RCW", "RCCW", "LCW", "LCCW"
    };

    // Maximum bar height.
    int maxHeight = 300;

    int maxValue = turtleBot->totalSteps;

    // Bar settings.
    int barWidth = 50;
    int gap = 15;
    int xStart = 40;
    int baseY = 350;

    for (int i = 0; i < 8; i++) {

        double barHeight = (values[i] * maxHeight)/maxValue;
        char color[200];

        // Change the color of the bar based on the stat.
        if (strcmp(labels[i], "Fwd") == 0) {
            strcpy(color, "green");
        } else if (strcmp(labels[i], "Back") == 0) {
            strcpy(color, "black");
        } else if (strcmp(labels[i], "PirR") == 0) {
            strcpy(color, "indigo");
        } else if (strcmp(labels[i], "PirL") == 0) {
            strcpy(color, "hotpink");
        } else if (strcmp(labels[i], "RCW") == 0) {
            strcpy(color, "red");
        } else if (strcmp(labels[i], "RCCW") == 0) {
            strcpy(color, "yellow");
        } else if (strcmp(labels[i], "LCW") == 0) {
            strcpy(color, "blue");
        } else if (strcmp(labels[i], "LCCW") == 0) {
            strcpy(color, "orange");
        }

        // Draw the bar.
        fprintf(file,
               "<rect x=\"%d\" y=\"%f\" width=\"%d\" height=\"%f\" fill=\"%s\" />\n",
               xStart + i * (barWidth + gap),
               baseY - barHeight,
               barWidth,
               barHeight,color);

        // Label (italic).
        fprintf(file,
           "<text x=\"%d\" y=\"370\" font-size=\"12\" font-style=\"italic\" text-anchor=\"middle\">%s</text>\n",
            xStart + i * (barWidth + gap) + barWidth/2,
            labels[i]);

        // Value text (bold).
        fprintf(file,
           "<text x=\"%d\" y=\"%f\" font-size=\"12\" font-weight=\"bold\" text-anchor=\"middle\">%d</text>\n",
            xStart + i * (barWidth + gap) + barWidth/2,
            baseY - barHeight - 5,
            values[i]);
    }

    fprintf(file, "</svg>");
    fclose(file);

    printf("Histogram saved to %s\n", fileName);
}

/**
 * This Function Accesses all the statistics Variables inside my TurtleBot Struct and Prints them out.
 * @param turtleBot
 */

void printStatistics(TurtleBot *turtleBot) {

    printf("\n----- TurtleBot Movement Statistics -----\n\n");

    printf("  Total Steps         : %d\n", turtleBot->totalSteps);

    printf("\nClassified Movements:\n");
    printf("  Forward Moves         : %d\n", turtleBot->stats.forwardMoves);
    printf("  Backward Moves        : %d\n", turtleBot->stats.backwardMoves);
    printf("  Pirouette Right       : %d\n", turtleBot->stats.pirouetteRight);
    printf("  Pirouette Left        : %d\n", turtleBot->stats.pirouetteLeft);

    printf("\nSingle Wheel Movements:\n");
    printf("  Right Wheel CW    : %d\n", turtleBot->stats.singleWheelRightCW);
    printf("  Right Wheel CCW   : %d\n", turtleBot->stats.singleWheelRightCCW);
    printf("  Left Wheel CW     : %d\n", turtleBot->stats.singleWheelLeftCW);
    printf("  Left Wheel CCW    : %d\n", turtleBot->stats.singleWheelLeftCCW);

    printf("\n-----------------------------------------\n\n");
}

