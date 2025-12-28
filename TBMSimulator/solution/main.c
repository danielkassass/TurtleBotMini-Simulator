#include <stdio.h>
#include <stdbool.h>
#include "../headers/fileReading.h"
#include "../headers/turtleCode.h"

int main(void) {

    int userChoice = -1;
    bool running = true;

    // Declare TurtleBot struct.
    TurtleBot myTurtle;
    initializeBot(&myTurtle);

    // Initialize turtle defaults.

    while (running) {

        printf("\n--- TurtleBot Mini Simulator ---\n");
        printf("1. Load Calibration File\n");
        printf("2. Load Step Data File\n");
        printf("3. Calibrate Resolution\n");
        printf("4. Run Simulation\n");
        printf("0. Exit\n");
        printf("----------------------------------\n");
        printf("Enter your choice: ");

        scanf("%d", &userChoice);

        switch (userChoice) {
            case 1: // Calibrate the turtle.
                handleCalibration(&myTurtle);
                break;
            case 2: // Load the steps.
                loadStepData(&myTurtle);
                break;
            case 3: // Resolution of Image.
                printf("Please Pick A resolution Value. (mm)");
                scanf("%d", (int*)&myTurtle.resolution);
                break;
            case 4: // Run the simulation
                runSimulation(&myTurtle);
                break;
            case 0:
                printf("Quitting TurtleBot Simulator, Goodbye!\n");
                running = false;
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    }

}
