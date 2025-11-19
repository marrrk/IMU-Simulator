#include "data_processing.h"
#include "cJSON.h"

void initialize_ring_buffer(ring_buffer_t *data_buffer){
    data_buffer->count = 0;
    data_buffer->head = 0;
    data_buffer->tail = 0;
}


void add_data_to_ring_buffer(ring_buffer_t *data_buffer ,data_packet_t item){
    data_buffer->buffer[data_buffer->tail] = item;                          // add item to tail of buffer   
    data_buffer->tail = (data_buffer->tail + 1) % MAX_BUFFER_SIZE;             // move tail forward in ring buffer


    if (data_buffer->count < MAX_BUFFER_SIZE) {
            data_buffer->count++;                                                       // increment count of items in buffer

    } else {
        data_buffer->head = (data_buffer->head + 1) % MAX_BUFFER_SIZE;          // move head forward to overwrite oldest data;

    }

}


data_packet_t read_data_from_ring_buffer(ring_buffer_t *data_buffer){
    data_packet_t item = {0};                                               // default return value if buffer is empty
    if (data_buffer->count > 0) {                                           // check if buffer has data
        item = data_buffer->buffer[data_buffer->head];                      // read item from head of buffer
        data_buffer->head = (data_buffer->head + 1) % MAX_BUFFER_SIZE;      // move head forward in ring buffer
        data_buffer->count--;                                               // decrement count of items in buffer
    }
    return item; //0 if buffer is empty
}


data_packet_t classify_data(char* data) {
    #ifndef __arm__
    data_packet_t output;
    cJSON *json = cJSON_Parse(data);

    // Convert json data and put it into data_packet_t struct
    output.time = (float)cJSON_GetObjectItem(json, "time")->valuedouble;
    output.accel.x = cJSON_GetObjectItem(cJSON_GetObjectItem(json, "accel"), "x")->valuedouble;
    output.accel.y = cJSON_GetObjectItem(cJSON_GetObjectItem(json, "accel"), "y")->valuedouble;
    output.accel.z = cJSON_GetObjectItem(cJSON_GetObjectItem(json, "accel"), "z")->valuedouble;
    output.gyro.x = cJSON_GetObjectItem(cJSON_GetObjectItem(json, "gyro"), "x")->valuedouble;
    output.gyro.y = cJSON_GetObjectItem(cJSON_GetObjectItem(json, "gyro"), "y")->valuedouble;
    output.gyro.z = cJSON_GetObjectItem(cJSON_GetObjectItem(json, "gyro"), "z")->valuedouble;

    cJSON_Delete(json);
        return output;
    #else
    return (data_packet_t){0}; // placeholder for embedded system
    #endif
}

data_packet_t get_sample_before(ring_buffer_t *data_buffer, data_packet_t previous_sample, float target_time) {
    data_packet_t sample_before = {0};

    if (data_buffer->buffer[data_buffer->head].time > target_time) {                   // current head is after the required time, so we need to go back one sample
        sample_before = previous_sample;
    }
    else if (data_buffer->buffer[data_buffer->head].time == target_time) {              // exact match at head
        sample_before = read_data_from_ring_buffer(data_buffer);
    }
    else {
        while (data_buffer->buffer[data_buffer->head].time < target_time && data_buffer->count >1) {        // Loop until we find the sample before the target time
            sample_before = read_data_from_ring_buffer(data_buffer);
        }
    }

    return sample_before;
}

data_packet_t get_sample_after(ring_buffer_t *data_buffer, float target_time) {             // Also Handles Invalid Packets by returning next valid sample
    data_packet_t sample_after = {0};

    sample_after = data_buffer->buffer[data_buffer->head];                                  // peek next sample without removing it for the next cycle.
    
    // Loop until we find a valid sample
    while (sample_after.gyro.x == 9999 || sample_after.gyro.y == 9999 || sample_after.gyro.z == 9999 ||                 
        sample_after.accel.x == 9999 || sample_after.accel.y == 9999 || sample_after.accel.z == 9999) {
        
        // if next sample is invalid, skip it
        sample_after = read_data_from_ring_buffer(data_buffer); // remove invalid sample
        
        sample_after = data_buffer->buffer[data_buffer->head]; // peek at next sample
    }
    
    return sample_after;
}


char * repackage_data(data_packet_t data1, data_packet_t data2, data_packet_t data3){
    #ifndef __arm__
    // create the JSON array to add data packets too
    cJSON *root = cJSON_CreateObject();
    cJSON *json_array = cJSON_CreateArray();

    // set the first key
    cJSON_AddItemToObject(root, "imu", json_array);

    // array of data packets to process
    data_packet_t data_packets[3] = {data1, data2, data3};
    for (int i = 0; i < 3; i++) {

        data_packet_t data = data_packets[i];
        cJSON *data_object = cJSON_CreateObject();

        cJSON_AddNumberToObject(data_object, "time", data.time);

        cJSON *gyro_object = cJSON_CreateObject();
        cJSON_AddNumberToObject(gyro_object, "x", data.gyro.x);
        cJSON_AddNumberToObject(gyro_object, "y", data.gyro.y);
        cJSON_AddNumberToObject(gyro_object, "z", data.gyro.z);
        cJSON_AddItemToObject(data_object, "gyro", gyro_object);

        cJSON *accel_object = cJSON_CreateObject();
        cJSON_AddNumberToObject(accel_object, "x", data.accel.x);
        cJSON_AddNumberToObject(accel_object, "y", data.accel.y);
        cJSON_AddNumberToObject(accel_object, "z", data.accel.z);
        cJSON_AddItemToObject(data_object, "accel", accel_object);

        cJSON_AddItemToArray(json_array, data_object);
    }

    char *json_string = cJSON_PrintUnformatted(root);
    cJSON_Delete(root);
    return json_string;
    #else
    return 0;
    #endif
}



data_packet_t interpolate_data(data_packet_t before, data_packet_t after, float target_time) {
    data_packet_t output;
    float time_diff = after.time - before.time;
    float factor = (target_time - before.time) / time_diff;

    output.time = target_time;
    output.accel.x = before.accel.x + factor * (after.accel.x - before.accel.x);
    output.accel.y = before.accel.y + factor * (after.accel.y - before.accel.y);
    output.accel.z = before.accel.z + factor * (after.accel.z - before.accel.z);
    output.gyro.x = before.gyro.x + factor * (after.gyro.x - before.gyro.x);
    output.gyro.y = before.gyro.y + factor * (after.gyro.y - before.gyro.y);
    output.gyro.z = before.gyro.z + factor * (after.gyro.z - before.gyro.z);

    return output;
}