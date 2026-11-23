#ifndef _DEVICES_H
#define _DEVICES_H

#include <list.h>
#include <stdint.h>
#include <unistd.h>
#include <vmm.h>

#define DEVICE_NAME_MAX_LEN 32

typedef struct {
    enum {
        fd_invalid_descriptor,
        fd_vnode_descriptor,
        fd_device_descriptor
    } type;
    void *pointer;
} file_descriptor_t;

typedef enum {
    DEVICE_T
} device_type_t;

typedef struct list_item_t driver_item_t;

struct driver_header {    
    driver_item_t drivers; //the first item of a struct is guaranteed to have the same address of the struct itself.
    device_type_t device_type; // TODO: not sure about the type for now let's use a ushort
    char device_name[DEVICE_NAME_MAX_LEN];
};

typedef struct driver_header driver_header_t;

typedef struct userspace_buffer_t {
    // We need to pass the VMM info in order to be able to get the physical address and then the hhdm mapping of the buffer
    // since we don't want to make a paging switch for every character read.
    VmmInfo info;
    uintptr_t buffer_base; /**< this is the base address received relative to the task */
    uintptr_t buffer_virtual; /**< this the virtual address in kernel space of the buffer */
    size_t length;
} userspace_buffer_t;

/*
 * This structure contains a single operation.
 * userspace buffer is a special structure that contains the mapping of the userspace buffer in kernel space.
 * Once we wnat to issue a ps2 operation we create a new isntance of thist structure.
 */
typedef struct pending_operation_t {
    userspace_buffer_t *buffer; /**< The buffer information passed as \ref userspace_buffer_t */
    size_t nbytes; /**< The number of bytes to read */
    // TODO: Add a semaphore
    bool read; /**< This field is set to true when the read operation has been completed. */
    struct pending_operation_t *next; /**< Pointer to next operation */
} pending_operation_t;

//typedef struct driver_item_t driver_item_t;
//typedef unsigned char _device_descriptor;

typedef struct {
    driver_header_t header;
    //driver_item_t drivers;
    unsigned char device_id;
    void (*init)(/* init args */);
    void (*shutdown)();
    void (*read)(void *dst, uint8_t len); // Pointer is void* so various driver will know how to cast it. 
    void (*write)();
    void (*ioctl)();
} device_t;

extern unsigned char _device_descriptor;

void _device_add_driver(device_t device);
void add_driver(driver_header_t *driver_header); // either this or the one above can be removed
void init_known_drivers();
driver_header_t* get_device(unsigned char _device_item);
driver_header_t* get_first_driver();
#endif
