
#ifndef DATA_PROCESSING_H
#define DATA_PROCESSING_H

// Includes
#include <stdint.h>
#include "config.h"


// Variables
typedef struct{
    float x;
    float y;
    float z;
} three_axis_t;                                 // Accelerometer/Gyroscope X,Y,Z values as a Structure. floats instead of doubles to save memory

typedef struct {
    float time;
    three_axis_t gyro;
    three_axis_t accel;
} data_packet_t;                                // Data packet structure to hold time, gyro and accel data

typedef struct {
    data_packet_t buffer[MAX_BUFFER_SIZE];      // Ring buffer to hold data packets
    uint8_t count;                              // count of items in buffer
    uint8_t head;                               // where data is pulled from, the top end of the buffer (only changes when data is removed)
    uint8_t tail;                               // where data is added, the tail end of the buffer (only changes when data is added)
} ring_buffer_t;                                // Ring buffer structure to hold data packets





// Function Declarations
/**
 * @brief Initializes the ring buffer
 * 
 * @param data_buffer buffer to initialize
 */
void initialize_ring_buffer(ring_buffer_t *data_buffer);


/**
 * @brief Adds A data packet to the ring buffer
 * 
 * @param data_buffer buffer to add data to
 * @param item data packet to add
 */
void add_data_to_ring_buffer(ring_buffer_t *data_buffer ,data_packet_t item);

/**
 * @brief reads a data packet from the ring buffer
 * 
 * @param data_buffer buffer to read data from
 * @return data_packet_t data packet read from the buffer
 */
data_packet_t read_data_from_ring_buffer(ring_buffer_t *data_buffer);

/**
 * @brief Classifies the incoming data. Parses JSON string into data_packet_t structure
 * 
 * @param data JSON string data
 * @return data_packet_t data packet structure
 */
data_packet_t classify_data(char* data);

/**
 * @brief Get the sample before object
 * 
 * @param data_buffer Buffer to read data from
 * @param previous_sample Previous sample data packet, incase we need it
 * @param target_time target time to find sample before
 * @return data_packet_t sample before target time
 */
data_packet_t get_sample_before(ring_buffer_t *data_buffer, data_packet_t previous_sample, float target_time);


/**
 * @brief Get the sample after object
 * 
 * @param data_buffer  Buffer to read data from
 * @param target_time  target time to find sample after
 * @return data_packet_t sample after target time
 */
data_packet_t get_sample_after(ring_buffer_t *data_buffer, float target_time);


/**
 * @brief Interpolates data between two data packets, using the time difference as a factor
 * 
 * @param before Data packet before the target time
 * @param after Data packet after the target time
 * @param target_time Target time to interpolate to
 * @return data_packet_t Interpolated data packet
 */
data_packet_t interpolate_data(data_packet_t before, data_packet_t after, float target_time);



/**
 * @brief Repurposes the data from three data packets into a single JSON string
 * 
 * @param data1 First data packet
 * @param data2 Second data packet
 * @param data3 Third data packet
 * @return char* JSON string representation of the data packets
 */
char * repackage_data(data_packet_t data1, data_packet_t data2, data_packet_t data3);


#endif // DATA_PROCESSING_H
