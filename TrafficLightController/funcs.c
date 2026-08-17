#include "traffic.h"

// sets initial condition for light
// if on, sets the green light & sets it to running
// if off, sets the red light, not running
void set_light(light_t *light, bool on)
{
    if(on)
    {
        *light = *light | 1 | (1 << 3);
    }
    else
    {
        *light |= (1 << 2);
    }
}

// performs a change of state on the given light
void change_state(light_t *light)
{
    // if running indicator is not indicated, cannot change state for this light, so immediately return
    if(!(1 & (*light >> 3)))
    {
        return;
    }
    // increase the counter
    uint8_t count = (*light >> 4);
    count++;
    // case where light is green
    // if counter == on_cycle, set light to yellow & reset counter
    if((*light & 1) && (count == on_cycle))
    {
        count = 0;              // reset counter
        *light &= ~(1);         // clear indicator for green light
        *light |= (1 << 1);     // set indicator for yellow light
    }
    // case where light is yellow (cannot run at same time as above)
    // same as above but with yellow_cycle instead of on_cycle, and yellow goes to red
    // note that when the light becomes red, the other light becomes green
    // since this is a communicating FSM
    if((*light & (1 << 1)) && (count == yellow_cycle))
    {
        count = 0;              // reset count
        *light &= ~(1 << 1);    // clear indicator for yellow light
        *light |= (1 << 2);     // set indicator for red light
    }
    // update the count in the light_t struct
    *light = *light & (LIGHT_KEEP | RUN_KEEP);   // clear current count
    *light = *light | (count << 4);              // set to current count
}

// changes which light is on depending on state of other light
// this depends on the "Running Indicator" of both lights
// so if both lights are off, we check to see which light has the running indicator
void switch_control(light_t *light1, light_t *light2)
{
    // check that both lights are off
    // if so swap lights
    // this is allowed as when this function runs and condition is satisfied
    // both counts are 0, and both are red
    // so the only difference is that one is running and one is not
    if(*light1 & (1 << 2) && *light2 & (1 << 2))
    {
        // if light1 is running, turn off light1 & turn on light2
        if(*light1 & (1 << 3))
        {
            *light1 &= ~(1 << 3);       // clear running indicator for light1
            *light2 |= (1 | (1 << 3));  // set green & running indicators for light2
            *light2 &= ~(1 << 2);       // clear red indicator for light2
        }
        // else turn off light2 and turn on light1
        else
        {
            *light2 &= ~(1 << 3);       // clear running indicator for light2
            *light1 |= (1 | (1 << 3));  // set green & running indicators for light1
            *light1 &= ~(1 << 2);       // clear red indicator for light1
        }
    }
    // since one light is still on / yellow, means still running, so ignore function
}

// prints light status as GREEN, YELLOW, or RED
void print_status(light_t light)
{
    uint8_t color = light & (LIGHT_KEEP);
    switch(color)
    {
        case GREEN:
            printf("GREEN\n");
            break;
        case YELLOW:
            printf("YELLOW\n");
            break;
        case RED:
            printf("RED\n");
            break;
        default:
            printf("UNKNOWN\n");
            break;
    }
}

// helper function for debugging, prints out all bits of a light
void print_bits(light_t light)
{
    for(int i = 7; i >= 0; i--)
    {
        printf("%d", 1 & (light >> i));
    }
    printf("\n");
}

