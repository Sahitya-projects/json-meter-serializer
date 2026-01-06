#ifndef SERIALIZER_H
#define SERIALIZER_H

#include <stddef.h>

//Status codes
typedef enum {
    SERIALIZE_OK = 0,
    SERIALIZE_ERR_BUFFER_TOO_SMALL,
    SERIALIZE_ERR_INVALID_INPUT
} serialize_status_t;

typedef struct {
    const char *timestamp;
    const char *meter_datetime;
    float total_m3;
    const char *status;
} data_point_t;

typedef struct {
    const char *media;
    const char *meter;
    const char *device_id;
    const char *unit;
    data_point_t *data;
    int data_count;
} device_reading_t;

typedef struct {
    const char *gateway_id;
    const char *date;
    const char *device_type;
    int interval_minutes;
    int total_readings;
    device_reading_t *devices;
    int device_count;
} gateway_data_t;

//API
serialize_status_t serialize_to_json(
    const gateway_data_t *input,
    char *output_buffer,
    size_t buffer_size,
    size_t *bytes_written
);

#endif
