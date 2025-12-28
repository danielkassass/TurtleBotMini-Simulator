# TurtleBot Mini Simulator.

## 1. Project Overview.
This project is a C based software simulator for the "TurtleBotMini," 
a two-wheeled drawing robot. The simulator Generates the drawing and 
Wheel paths that the robot takes given a set of instructions called Step-data, 
which is a file containing hexadecimal number of size 8 bits which dictate the 
behaviour of the robot. The output of the image generated is in an SVG format as well 
as An output of statistics for wheel movement.

***

## 2. Project Structure.
The project is structured in a way to separate movement logic, File reading, and output generation.

* **`CMakeLists.txt`**: Build configuration file for CMake/CLion.
* **`main.c`**: This File handles the menu and user selection for the simulator.
* **`headers/`**:
    * `turtleCode.h`: Defines the `TurtleBot`,`MovementStatistics`,`LineSegment` and `WheelLines` Structures.
    * `fileReading.h`: Functions for loading Step data and calibration files.
    * `outputLogic.h`: Functions for generating SVG output and printing statistics.
    * `sequenceLogic.h` : Functions for analyzing step sequence and printing statistics.
* **`solution/`**:
      * `main.c` : This file contains the loop logic for the menu as well as function calls for user interaction with the simulator.
      * `turtleCode.c`: This file contains the logic behind the mathematics required for robot movement, Bit Decoding as well as storing changes of position for the Pen and Both wheels.
      * `fileReading.c`: This file loads in The user's selected Calibration/Step parses them into `uint8_t` and store them in a dynamic array which is inside the `TurtleBot` Structure.
      * `outputLogic.c`: Generates standard SVGs and "No-Wheels" SVGs as well as outputs movement statistics to the terminal.
      * `sequenceLogic.c`: Analyzes step sequences and records the statistics as well as generates the output of the statistics to the terminal.
* **`step_data/`**: Input files containing hexadecimal motor instructions.
* **`turtle_configurations/`**: Calibration files (e.g., wheel diameter, axle length).

### Submitted Files:

1. `solution/main.c`
2. `solution/turtleCode.c`
3. `solution/fileReading.c`
4. `solution/outputLogic.c`
5. `solution/sequenceLogic.h`
5. `headers/turtleCode.h`
6. `headers/fileReading.h`
7. `headers/outputLogic.h`
8. `headers/sequenceLogic.h`
8. `CMakeLists.txt`
9. `README.md`

*** 

## 3. How to Build and Run.

This project uses the **C23** language standard.

### CLion (Recommended).

1. Open project folder in CLion.
2. Reload the CMake project if prompted
3. Click **Build > Build Project**.
4. Run the application.

## Running Instructions.
1.  **Calibration:** Upon start, select a calibration configuration (e.g., "Normal", "Oversized Axle"). This loads the specific dimension of the robot used for the math.
2.  **Load Data:** Enter the name of a `.STEPDATA` file located in the `step_data/` folder (e.g`test_sharp_turn_left_wheel_STEPDATA.txt`).
3.  **Calibrate Resolution:** Enter the valid number for the resolution of the SVG output.
4.  **Output:** Enter a name for the output SVG file.
    * The program will generate a full visual simulation (Pen + Wheels).
    * It will automatically generate a second "clean" version (Pen only) appended with `_noWheels`.
    * Movement statistics will be printed to the console/terminal.
    * The program will also generate an SVG File which visualizes the movement stats in the form of a histogram.

## 4. Libraries used.

This project uses only standard C libraries:
- stdio.h
- stdlib.h
- stdint.h
- stdbool.h
- string.h
- math.h

No third-party libraries are required.


****
