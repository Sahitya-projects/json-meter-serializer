#include <stdio.h>
#include "serializer.h"

int main(void) {
    data_point_t data = {
        "1970-01-01 00:00",
        "1970-01-01 00:00",
        107.752f,
        "OK"
    };
    device_reading_t device = {
        "water",
        "waterstarm",
        "stromleser_50898527",
        "m3",
        &data,
        1
    };
    gateway_data_t gateway = {
        "gateway_1234",
        "1970-01-01",
        "stromleser",
        15,
        1,
        &device,
        1
    };
    char buffer[1024];
    size_t written;

    serialize_status_t status =
        serialize_to_json(&gateway, buffer, sizeof(buffer), &written);
    if (status == SERIALIZE_OK) {
        printf("%s\n", buffer);
    } else {
        printf("Serialization failed\n");
    }
    return 0;
}
