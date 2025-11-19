#ifndef __arm__
    #include <stdio.h>
    #include "cJSON.h"                                              // Include cJSON library for JSON handling
    #include <stdlib.h>
#endif
#include "data_processing.h"




// Main Function
int main(void){
    // Initialising Ring Buffers for Sensor Data and Upsampled Data
    ring_buffer_t sensor_ring_buffer;
    ring_buffer_t upsampled_ring_buffer;

    initialize_ring_buffer(&sensor_ring_buffer);
    initialize_ring_buffer(&upsampled_ring_buffer);
    
    // Initialising Simulation Variables
    float current_time = 0.0;
    float sensor_timer = 0.0;
    float upsample_timer = 0.0;
    float target_time = 0.0;

    // If Using Arm Compiler, we are on embedded system and not reading from a file
    #ifndef __arm__
    printf("Running Simulation on Host Machine!\n");    

    //Open Sample Data File for reading
     FILE *read_file = fopen("Sensors_52Hz.json", "r");
      if (read_file == NULL) {
          perror("Failed to open file");
          return 1;
     }

    // open file for writing upsampled data
    FILE *write_file = fopen("Upsampled_60Hz.json", "w");
    if (write_file == NULL) {
        perror("Failed to open file for writing");
        return 1;
    }
    #endif

    
    char line[MAX_LINE_LENGTH];                                   // buffer to hold each line read from file
    char *read_success;                                           // Read Success Flag
    int sensor_count = 0;                                       // Count of sensor samples read  
    int upsampled_count = 0;                                    // Count of upsampled samples generated
    
    // Variables used in upsample process
    data_packet_t sample_before = {0};
    data_packet_t sample_after = {0};
    data_packet_t previous_sample = {0};


    // Main Simulation Loop That runs as long as you want it to, right now set for 2 Seconds as that is the maximum length of the input data file)
    while (current_time <= TOTAL_SIMULATION_TIME) {


        if  (sensor_timer >= SENSOR_TIME_PERIOD) { // Simulating the ISR trigger for reading sensor data
            
            #ifndef __arm__
            // read next line from file
            read_success = fgets(line, sizeof(line), read_file);            // Simulating reading sensor data

            if (read_success == NULL) {
                 break; // end of file
            }
            #else
                // on embedded system, read from sensor here
                //line = read_sensor_data(); // placeholder function to read sensor data into line variable
            #endif

            data_packet_t sensor_data = classify_data(line);                    // Storing the read data into the data packet structure

            add_data_to_ring_buffer(&sensor_ring_buffer, sensor_data);          // Add to the sensor data buffer    
            sensor_count++;                                                     
            sensor_timer = 0.0;                                                 // Timer Overflow reset

        }     
        
        if (upsample_timer >= UPSCALED_TIME_PERIOD) {                                                   // Simulating the interrupt for upsampling data

            if (sensor_ring_buffer.count >= 3){                                                         // we have at least three points so we can interpolate from the data
                sample_before = get_sample_before(&sensor_ring_buffer, previous_sample, target_time);   // get sample before current time

                sample_after = get_sample_after(&sensor_ring_buffer, target_time);                      // get sample after current time    

                #ifndef __arm__
                printf("Upsampling at time: %f between %f and %f\n", target_time, sample_before.time, sample_after.time);
                #endif


                // Interpolate Between the two samples
                if (sample_before.time == target_time) {                    
                    add_data_to_ring_buffer(&upsampled_ring_buffer, sample_before);
                    previous_sample = sample_before;                                            // store previous sample for next iteration
                }
                else {
                    data_packet_t upsampled_sample = interpolate_data(sample_before, sample_after, target_time);            // Interpolate between the two samples
                    add_data_to_ring_buffer(&upsampled_ring_buffer, upsampled_sample);
                    previous_sample = sample_before;                                           // store previous sample for next iteration
                }
                
                // write to file every 3 samples
                if (upsampled_ring_buffer.count >=3) {
                    data_packet_t data1 = read_data_from_ring_buffer(&upsampled_ring_buffer);
                    data_packet_t data2 = read_data_from_ring_buffer(&upsampled_ring_buffer);
                    data_packet_t data3 = read_data_from_ring_buffer(&upsampled_ring_buffer);
                    
                    char* packet = repackage_data(data1, data2, data3);                     // Repackage the data into required format
                    #ifndef __arm__
                        fprintf(write_file, "%s\n", packet);
                        free(packet);                                                      // free the allocated memory for the JSON string
                    #else
                        //  eg, Transmit over UART 
                        // uart_send_string(packet);
                    #endif

                }

                target_time+=UPSCALED_TIME_PERIOD;                                   // increment target time for next upsample
            }

            upsampled_count++;
            upsample_timer = 0.0;       // Timer Overflow reset
        }


        // increment timers
        sensor_timer += SIMULATED_CLOCK_TICK;
        upsample_timer += SIMULATED_CLOCK_TICK;
        current_time += SIMULATED_CLOCK_TICK;
    }

    #ifndef __arm__
    printf("Current Counts after simulation:\n    Sensor Count: %d\n    Upsampled Count: %d\n", sensor_count, upsampled_count);
    printf("Final ring buffer counts:\n    Sensor Ring Buffer Count: %d\n    Upsampled Ring Buffer Count: %d\n", sensor_ring_buffer.count, upsampled_ring_buffer.count);
    #endif


    #ifndef __arm__
    fclose(write_file);
    fclose(read_file);
    #endif  
    return 0;
}