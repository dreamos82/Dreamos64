#include <test_common.h>
#include <test_stats.h>
#include <devices.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool has_pipe = false;
test_runner_t *tests;
unsigned int number_of_tests = 0;

device_t item_to_add;
device_t _ps2_default_driver;

void prepare_tests();
void init_tests();
void test_add_drivers(unsigned int id);
void _ps2_keyboard_driver_init();

int main(int argc, char **argv){
    int pipe_fd = -1;
    if (argc > 1) {
            //pipe_fd = atoi(argv[1]);
            has_pipe = true;
            pipe_fd = atoi(argv[1]);
            printf("Found pipe id: %d\n", pipe_fd);
    }
    prepare_tests();
    for (unsigned int i = 0; i < number_of_tests; i++) {
        tests[i].handler(i);        
        print_stats(tests[i].stats);
    }
    if ( has_pipe ) {
        write(pipe_fd, &number_of_tests, sizeof(number_of_tests));
        send_stats(pipe_fd, tests[0].stats);
        close(pipe_fd);
    }
}

void prepare_tests() {
    printf("=Testing Devices List functions -\n");
    printf("=================================\n\n");
    test_init(1, &tests);
    init_tests();
    add_test(1, "Testing Add Driver", test_add_drivers, tests);
    number_of_tests++;
}

void _ps2_keyboard_driver_init(){
    return;
}

void init_tests() {
    _device_descriptor = 0;
    _ps2_default_driver.header.device_type = DEVICE_T;
    strcpy(_ps2_default_driver.header.device_name, "keyboard");
    _ps2_default_driver.header.drivers.next = NULL;
    _ps2_default_driver.device_id = _device_descriptor++;
    _ps2_default_driver.header.drivers.next = NULL;
    _ps2_default_driver.init = NULL;
    _ps2_default_driver.read = NULL;
    init_known_drivers();
    item_to_add.header.device_type = DEVICE_T;
    strcpy(item_to_add.header.device_name, "otherdriver");
    item_to_add.header.drivers.next = NULL;
    item_to_add.device_id = _device_descriptor++;
    item_to_add.header.drivers.next = NULL;
    item_to_add.init = NULL;
    item_to_add.read = NULL;
    add_driver(&(item_to_add.header));
}

void test_add_drivers(unsigned int id){
    driver_header_t* item = get_first_driver();
    //pretty_assert_stat(NULL, _kernel_registered_drivers, ==, tests[id].stats, "Checking that the list head is null.", has_pipe);
    printf("here");
    pretty_assert_stat(0, strcmp("otherdriver", item->device_name), ==, tests[id].stats, "Checking that the list head is null.", has_pipe);
}
