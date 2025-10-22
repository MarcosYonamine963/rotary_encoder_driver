#ifndef DRIVERS_ROTARY_ENCODER_ROTARY_ENCODER_H_
#define DRIVERS_ROTARY_ENCODER_ROTARY_ENCODER_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

typedef enum
{
    ENCODER_CLK = 0,
    ENCODER_DT
}encoder_pin_t;

/**
 * @brief if the pin is HIGH, return 1. If LOW, return 0.
 *
 */
typedef uint8_t (*pin_digital_read_t)(encoder_pin_t ENCODER_x);

/**
 * @brief when detect clockwise or couter-clockwise rotations,
 * the driver will call this type of function
 */
typedef void (*encoder_event_callback_t)(void);

typedef struct
{
    // Function pointers. User must implement and provide the functions
    pin_digital_read_t pin_digital_read;
    encoder_event_callback_t clockwise_callback;
    encoder_event_callback_t counter_clockwise_callback;

    // private variables. Do not modify them. The driver use them to make the logic
    int __pos;
    int __pos_before;
    int __diff;
}encoder_t;

void encoder_init(encoder_t *encoder);
void encoder_clk_pin_change_interrupt_handler(encoder_t *encoder);
void encoder_dt_pin_change_interrupt_handler(encoder_t *encoder);

#ifdef __cplusplus
}
#endif

#endif /* DRIVERS_ROTARY_ENCODER_ROTARY_ENCODER_H_ */
