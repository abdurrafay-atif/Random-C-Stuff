#include "traffic.h"

uint8_t on_cycle;
uint8_t yellow_cycle;

// main file demonstrating functionality of traffic light controller
int main(int argc, char *argv[])
{
    // check that valid number of arguments was given
    if(argc != 3)   // ./light [on_cycle] [yellow_cycle]
    {
        printf("Usage: ./light [on_cycle] [yellow_cycle]\n");
        return 2;
    }
    // extract arguments and validate them
    on_cycle = atoi(argv[1]);
    yellow_cycle = atoi(argv[2]);
    if(on_cycle < 0 || on_cycle > 15 || yellow_cycle < 0 || yellow_cycle > 15 || yellow_cycle > on_cycle)
    {
        printf("Must input 1-15 for cycle duration.\n");
        printf("Yellow cycle must also be less than on cycle\n");
        return 1;
    }
    // setting variables
    light_t light1 = 0;
    light_t light2 = 0;
    set_light(&light1, true);
    set_light(&light2, false);
    // loop (control C to break out)
    while(1)
    {
        printf("LIGHT1: ");
        print_status(light1);
        printf("LIGHT2: ");
        print_status(light2);
        change_state(&light1);
        change_state(&light2);
        switch_control(&light1, &light2);
        printf("\n");
        sleep(1);
    }
    return 0;
}