#ifndef IO_H
#define IO_H

/*
    For every different device we will have one value.
*/
typedef enum {
    DEVICE_VGA = 0,
    DEVICE_SERIAL = 1
} device_type;

void kwrite(const device_type device, const char* message);

#endif IO_H