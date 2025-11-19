#ifndef CONFIG_H
#define CONFIG_H


// Defining Constants
#define MAX_BUFFER_SIZE                 100                         // Size of ring buffers
#define MAX_LINE_LENGTH                 256                         // Maximum length of a line in the input file
#define SENSOR_FREQUENCY                52                          // 52 Hz sensor data frequency
#define SENSOR_TIME_PERIOD              (1.0/SENSOR_FREQUENCY)      // Time period between 52Hz Sensor Readings
#define UPSCALED_FREQUENCY              60                          // 60 Hz upsampled data frequency
#define UPSCALED_TIME_PERIOD            (1.0/UPSCALED_FREQUENCY)    // Time period between 60Hz Upsampled Readings
#define CLOCK_FREQUENCY                 1000                        // 1 kHz clock for simulation
#define SIMULATED_CLOCK_TICK            (1.0/CLOCK_FREQUENCY)       // Time period of each simulated clock tick
#define TOTAL_SIMULATION_TIME           2.0f                        // Simulate X seconds of sensor data reading and upsampling


#endif // CONFIG_H