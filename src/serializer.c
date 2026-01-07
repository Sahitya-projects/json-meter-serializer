#include "serializer.h"
#include <stdio.h>

#define WRITE(fmt, ...) \
    do { \
        int n = snprintf(ptr, remaining, fmt, ##__VA_ARGS__); \
        if (n < 0 || (size_t)n >= remaining) { \
            return SERIALIZE_ERR_BUFFER_TOO_SMALL; \
        } \
        ptr += n; \
        remaining -= n; \
    } while (0)

serialize_status_t serialize_to_json(
    const gateway_data_t *input,
    char *output_buffer,
    size_t buffer_size,
    size_t *bytes_written
) {
    if (!input || !output_buffer || buffer_size == 0) {
        return SERIALIZE_ERR_INVALID_INPUT;
    }

    char *ptr = output_buffer;
    size_t remaining = buffer_size;

    WRITE("[{");
    WRITE("\"gatewayId\":\"%s\",", input->gateway_id);
    WRITE("\"date\":\"%s\",", input->date);
    WRITE("\"deviceType\":\"%s\",", input->device_type);
    WRITE("\"interval_minutes\":%d,", input->interval_minutes);
    WRITE("\"total_readings\":%d,", input->total_readings);

    WRITE("\"values\":{");
    WRITE("\"device_count\":%d,", input->device_count);
    WRITE("\"readings\":[");

    for (int i = 0; i < input->device_count; i++) {
        device_reading_t *dev = &input->devices[i];

        WRITE("{");
        WRITE("\"media\":\"%s\",", dev->media);
        WRITE("\"meter\":\"%s\",", dev->meter);
        WRITE("\"deviceId\":\"%s\",", dev->device_id);
        WRITE("\"unit\":\"%s\",", dev->unit);
        WRITE("\"data\":[");

        for (int j = 0; j < dev->data_count; j++) {
            data_point_t *dp = &dev->data[j];

            WRITE("{");
            WRITE("\"timestamp\":\"%s\",", dp->timestamp);
            WRITE("\"meter_datetime\":\"%s\",", dp->meter_datetime);
            WRITE("\"total_m3\":%.3f,", dp->total_m3);
            WRITE("\"status\":\"%s\"", dp->status);
            WRITE("}");

            if (j < dev->data_count - 1) {
                WRITE(",");
            }
        }

        WRITE("]}");

        if (i < input->device_count - 1) {
            WRITE(",");
        }
    }
    WRITE("]}");
    WRITE("}]");
    if (bytes_written) {
        *bytes_written = buffer_size - remaining;
    }
    return SERIALIZE_OK;
}
