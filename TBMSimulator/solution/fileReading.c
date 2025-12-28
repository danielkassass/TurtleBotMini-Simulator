#include "../headers/fileReading.h"
#include "../headers/turtleCode.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>



//Function which handles the calibration file reading, as well assigning the values to the turtle structure.
void loadCalibration(TurtleBot *turtle, const char* filename) {
    // Open file in read mode.
    FILE *file = fopen(filename, "r");
    // Check if the file exists.
    if (file == NULL) {
        printf("Error loading calibration file %s\n", filename);
        return;
    }

    char lineBuffer[256];
    // While a line exists in the file, read from it.
    while (fgets(lineBuffer, sizeof(lineBuffer), file) != NULL) {

        // Skip comments
        if (lineBuffer[0] == '#') {
            continue;
        }

        char key[100]; // Variable name to be retrieved from the file.
        float value; // Value of the Variable (Key).


        // Check if the variable has a value.
        if (sscanf(lineBuffer, "%99s %f", key, &value) == 2) {
            // Check what variable it is, Assignment the configuration fields inside the turtle
            // Structure accordingly.
            if (strcmp(key, "wheel_diameter") == 0) {
                turtle->wheel_diameter = value;
            }
            else if (strcmp(key, "axle_length") == 0) {
                turtle->axle_length = value;
                turtle->wheelsOffSet = turtle->axle_length / 2.0f;
            }
            else if (strcmp(key, "steps_per_wheel_rotation") == 0) {
                turtle->steps_per_wheel_rotation = value;
            }
            // Print the TurtleBot configurations, for manual testing.
            printf("%lf %lf %lf\n",
                   turtle->axle_length,
                   turtle->wheel_diameter,
                   turtle->steps_per_wheel_rotation);
        }
    }
    // Close the steam.
    fclose(file);
}

// Function for the menu, used from loading the Calibration file.
void handleCalibration(TurtleBot *turtle) {
    int choice = -1;

    printf("\nPlease select a calibration file:\n");
    printf("1. Normal Configuration\n");
    printf("2. Oversized Axle\n");
    printf("3. Oversized Wheels\n");
    printf("4. Undersized Wheels\n");
    printf("0. Cancel\n");
    printf("Enter choice: ");

    scanf("%d", &choice);

    switch (choice) {
        case 1:
            loadCalibration(turtle, "../turtle_configurations/cfg_nominal_config.txt");
            break;
        case 2:
            loadCalibration(turtle, "../turtle_configurations/cfg_oversize_axle.txt");
            break;
        case 3:
            loadCalibration(turtle, "../turtle_configurations/cfg_oversize_wheels.txt");
            break;
        case 4:
            loadCalibration(turtle, "../turtle_configurations/cfg_undersize_wheels.txt");
            break;
        case 0:
            printf("Cancelled.\n");
            return;
        default:
            printf("Invalid choice.\n");
    }
}



// Function used to read the step file, store the data inside an uint8_t dynamic array.
void loadStepData(TurtleBot *turtle) {

    char fileName[100];
    uint8_t* steps = nullptr;
    int count = 0;

    printf("\nPlease enter the name of the step file:\n");
    // Check the fileName is a String.
    if (scanf("%s", fileName) != 1 ) {
        printf("Invalid choice.\n");
   }

    char stepFilePath[200];

    // Cope the directory to the string.
    strcpy(stepFilePath, "../step_data/");

    // Append the user's choice to the path.
    strcat(stepFilePath, fileName);
    // Open the file specified in read mode.
    FILE *file = fopen(stepFilePath, "r");

    if (file == NULL) {
        printf("Error loading step file %s\n", fileName);
        return;
    }

    char lineBuffer[256];

    while (fgets(lineBuffer, sizeof(lineBuffer), file) != NULL) {
        if (lineBuffer[0] == '#') continue;

        unsigned int hexToInt;

        // Retrieve input
        if (sscanf(lineBuffer, "%x", &hexToInt) != 1) {
            continue; // Skip invalid lines
        }

        uint8_t step = hexToInt;
        // Dynamically grow the sizd of the array.
        steps = realloc(steps, (count + 1) * sizeof(uint8_t));
        // Add the step to the array.
        steps[count] = step;
        // Increment the count.
        count++;

        // Stop if we encounter 0xFF (end of sequence)
        if (step == 0xFF) {
            break;
        }
    }
    // Close the stream.
    fclose(file);

    // Assign the Steps and Number of total steps to the turtle structure.
    turtle->steps = steps;
    turtle-> totalSteps = count;
}