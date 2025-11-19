# IMU Simulator
This project emulates a real time processing unit within an embedded system. The main purpose is to read in IMU sensor data, perform some processing and output a consistent stream of clean data for use elsewhere.

## Project Directories
- `simulation/`: C Code as well as tools for building the project
- `graphs/`: Python Script for plotting the JSON data


## Dependencies
- This project was built on a Linux OS.
- cJSON was used in the handling of JSON data, as it is a purely c library it integrated well with the source code and requirements.
- The python script has all dependencies available in `requirements.txt`

## How to run
The makefile inclded in `simulation/` will handle building and running the project. To build for the host machine, you can simply call 

```
make
```

To cross compile using the ARM compiler, call
```
make CC=arm-none-eabi-gcc
```

Finally to clean built files, run
```
make clean
```

Note:  The ARM version of the simulation is just to prove cross-compilation, and has been untested.

## Plotting Files
The simple helper script can be run by navigating to `graphs/` and running `view_data.py`. It will plot two PNG images, one for Accelerometer data and the other for Gyroscope data.

## Unit Testing
This project also uses ceedling to perform some simple unit testing, to emulate a real-world environment.Instructions for installing ceedling are available on the website: https://www.throwtheswitch.org/ceedling. The version used in the project is v1.0.1-fb1ce6c.

The tests are found in the file `simulation/test/test_data_processing.c`, and are basic tests for the intended functionality of the helper functions used in the assessment.

To Run the tests, simply run:
``` 
ceedling test:all
```

The terminal output should show a report of how many tests ran and whether they passed. A failed test will show which test failed and what the expected input/output was.

To clean a build, simply run:

```
ceedling clean
```


# Commentary/Documentation
The first challenge in this project was to simulate moving time to be able to tackle the ingestion and processing of the input data stream in real time as opposed to as a batch. I ended up on achieving this by creating a dummy CPU clock cycle, and tracked the number of clock cycles as time periods. This way, I could also simulate the use of interrupts and interrupt service routines.

The concept relied on each iteration of the loop in main.c representing a clock cycle, and at periodic intervals, the ISR for reading and storing sensor data as well as the ISR for resampling and grouping would be triggered. Both of these would be an overflow interrupt on a real application.

The sensor data is in the form of a 52Hz signal, and the required output is a 60Hz signal. To achieve this,  linear interpolation at the required time intervals is used. The reasons for this decision was based on the need to keep computation,  power consumption and SRAM usage at a minimum.  A large drawback I felt with a higher frequency signal is that it would mean double the amount of sensor reads would take place, which could potentially drastically increase the total CPU load, and memory usage.
There is the disadvantage of having less accuracy with the slower sample rate, especially when we introduce invalid and missed packets, however I felt that with the modules in use, the difference between 52Hz and 60Hz would not introduce large and/or noticeable inaccuracies that would impact signal integrity.


## Graphs of Results
The following graphs show the results of the process;

![Accelerometer Sensor Data](https://github.com/marrrk/IMU-Simulator/blob/main/graphs/Accelerometer.png)

![Gyrosocope Senor Data](https://github.com/marrrk/IMU-Simulator/blob/main/graphs/Gyroscope.png)