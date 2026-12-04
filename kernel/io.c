#include "io.h"
#include <drivers/video/vga.h>
#include <drivers/serial/serial.h>

void kwrite(const device_type device, const char* message){
    switch (device) {
        case DEVICE_VGA:
            vga_print(message);
            break;
        case DEVICE_SERIAL:
            serial_print(message);
            break;
        default:
            serial_print("Device not supported!");
    }
}
