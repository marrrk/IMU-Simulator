
#ifdef TEST

#include "unity.h"

#include "data_processing.h"

void setUp(void)
{
}

void tearDown(void)
{
}


void test_interpolation(void)
{
    data_packet_t before = { .time = 0.0f, .gyro = {1.0f, 2.0f, 3.0f}, .accel = {4.0f, 5.0f, 6.0f} };
    data_packet_t after = { .time = 1.0f, .gyro = {2.0f, 3.0f, 4.0f}, .accel = {5.0f, 6.0f, 7.0f} };
    float target_time = 0.5f;

    data_packet_t result = interpolate_data(before, after, target_time);

    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.5f, result.time);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.5f, result.gyro.x);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.5f, result.gyro.y);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 3.5f, result.gyro.z);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 4.5f, result.accel.x);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 5.5f, result.accel.y);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 6.5f, result.accel.z);
}

void test_ring_buffer(void)
{
    ring_buffer_t buffer = {0};
    data_packet_t item1 = { .time = 1.0f };
    data_packet_t item2 = { .time = 2.0f };

    add_data_to_ring_buffer(&buffer, item1);
    add_data_to_ring_buffer(&buffer, item2);

    TEST_ASSERT_EQUAL(2, buffer.count);

    data_packet_t read_item1 = read_data_from_ring_buffer(&buffer);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.0f, read_item1.time);

    data_packet_t read_item2 = read_data_from_ring_buffer(&buffer);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.0f, read_item2.time);

    TEST_ASSERT_EQUAL(0, buffer.count);
    
}

void test_get_sample_before(void)
{
    ring_buffer_t buffer = {0};
    data_packet_t previous_sample = { .time = 0.0f };
    data_packet_t item1 = { .time = 1.0f };
    data_packet_t item2 = { .time = 2.0f };

    add_data_to_ring_buffer(&buffer, item1);
    add_data_to_ring_buffer(&buffer, item2);

    data_packet_t result = get_sample_before(&buffer, previous_sample, 1.5f);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.0f, result.time);

    result = get_sample_before(&buffer, previous_sample, 0.5f);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 0.0f, result.time); // previous sample

    // reset ring buffer
    buffer = (ring_buffer_t){0};
    add_data_to_ring_buffer(&buffer, item1);
    add_data_to_ring_buffer(&buffer, item2);

    result = get_sample_before(&buffer, previous_sample, 1.0f);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.0f, result.time);
}


void test_get_sample_after(void)
{
    ring_buffer_t buffer = {0};
    data_packet_t item1 = { .time = 1.0f, .gyro = {1.0f, 2.0f, 3.0f}, .accel = {4.0f, 5.0f, 6.0f} };
    data_packet_t item2 = { .time = 2.0f, .gyro = {7.0f, 8.0f, 9.0f}, .accel = {10.0f, 11.0f, 12.0f} };
    data_packet_t item3 = { .time = 3.0f, .gyro = {13.0f, 14.0f, 15.0f}, .accel = {16.0f, 17.0f, 18.0f} };


    add_data_to_ring_buffer(&buffer, item1);
    add_data_to_ring_buffer(&buffer, item2);
    add_data_to_ring_buffer(&buffer, item3);

    data_packet_t result = get_sample_after(&buffer, 0.5f);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 1.0f, result.time);


    //reset ring buffer
    buffer = (ring_buffer_t){0};
    item1 = (data_packet_t){ .time = 1.0f, .gyro = {7.0f, 9999.0f, 9.0f}, .accel = {10.0f, 11.0f, 12.0f} };

    add_data_to_ring_buffer(&buffer, item1);    // invalid data
    add_data_to_ring_buffer(&buffer, item2);
    add_data_to_ring_buffer(&buffer, item3);

    result = get_sample_after(&buffer, 0.5f);
    TEST_ASSERT_FLOAT_WITHIN(0.0001f, 2.0f, result.time);


}

void test_repackage_data(void)
{
    data_packet_t data1 = { .time = 0.0f, .gyro = {1.0f, 2.0f, 3.0f}, .accel = {4.0f, 5.0f, 6.0f} };
    data_packet_t data2 = { .time = 1.0f, .gyro = {7.0f, 8.0f, 9.0f}, .accel = {10.0f, 11.0f, 12.0f} };
    data_packet_t data3 = { .time = 2.0f, .gyro = {13.0f, 14.0f, 15.0f}, .accel = {16.0f, 17.0f, 18.0f} };

    char* json_string = repackage_data(data1, data2, data3);

    TEST_ASSERT_NOT_NULL(json_string);
    // Further JSON structure validation can be done here if needed.

    TEST_ASSERT_EQUAL_STRING("{\"imu\":[{\"time\":0,\"gyro\":{\"x\":1,\"y\":2,\"z\":3},\"accel\":{\"x\":4,\"y\":5,\"z\":6}},{\"time\":1,\"gyro\":{\"x\":7,\"y\":8,\"z\":9},\"accel\":{\"x\":10,\"y\":11,\"z\":12}},{\"time\":2,\"gyro\":{\"x\":13,\"y\":14,\"z\":15},\"accel\":{\"x\":16,\"y\":17,\"z\":18}}]}", json_string);

    // Free the allocated JSON string after test
    free(json_string);
}
#endif // TEST
