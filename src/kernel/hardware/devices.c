#include <devices.h>
#include <ps2_keyboard_driver.h>

unsigned char _device_descriptor;

driver_item_t *_kernel_registered_drivers;

void init_known_drivers() {
    _device_descriptor = 0;
    _kernel_registered_drivers = NULL;
    _ps2_keyboard_driver_init();
    _kernel_registered_drivers = &(_ps2_default_driver.header.drivers);
    //TODO: initialize list and add ps2 keyboard driver
}

void add_driver(driver_header_t *driver_header) {
    driver_header->drivers.next = _kernel_registered_drivers;
    _kernel_registered_drivers = &(driver_header->drivers);
}

driver_header_t* get_first_driver() {
    //This function probably will be removed in the future.
    return (driver_header_t*) _kernel_registered_drivers;
}

driver_header_t* get_device(unsigned char _device_item) {
    //return _device_item - sizeof(driver_item_t);
    //first use container_of to get the header for that driver item, and check if is the one we are looking for
    //if yes we return the pointer to the driver_header_struct.
    //then again with container_of the user can cast it to whatrver it is the correct type
    driver_item_t *node = _kernel_registered_drivers;
    while(node != NULL) {
        driver_header_t *driver_item = (driver_header_t*) CONTAINER_OF(node, driver_header_t, drivers);
        
    }
    //driver_header_t *driver_item = (driver_header_t*) CONTAINER_OF(node, driver_header_t, drivers);
    return NULL;
}
