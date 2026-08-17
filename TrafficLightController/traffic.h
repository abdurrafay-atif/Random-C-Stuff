#ifndef TRAFFIC_H
#define TRAFFIC_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <unistd.h>

#define LIGHT_KEEP 7    // clears the count of a traffic light, while keeping light configuration
#define RUN_KEEP   8    // clears count of traffic light while keeping running setting

// enum for green, yellow, red states
typedef enum
{
    GREEN = 1,      // 001
    YELLOW = 2,     // 010
    RED = 4         // 100
}
LightState;

// custom variable representating a traffic light
// 8-bits
// B7 (MSB) - B4 => Counter
// B3 => Running Indicator
// B2 - B0 (LSB) => Red, Yellow, Green Indicators Respectively 
typedef uint8_t light_t;   

extern uint8_t on_cycle;        // external variable set by user to indicate how long red / green lasts
extern uint8_t yellow_cycle;    // same as above but for the yellow cycle

void set_light(light_t *light, bool on);        // sets initial condition for light
void change_state(light_t *light);              // performs a change of state on the given light
void switch_control(light_t *light1, light_t *light2);  // changes which light is on depending on state of other light
void print_status(light_t light);               // prints light status as GREEN, YELLOW, or RED
void print_bits(light_t light);                 // for debugging

#endif