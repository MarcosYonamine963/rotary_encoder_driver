#include "rotary_encoder.h"

//==============  PRIVATE FUNCTIONS  ===============//

/*
 * @brief Uses the clk and dt status as gray code, and convert them to a normal binary sequence
 *
 * As the encoder rotates, the clk and dt pins will act as a gray code sequence.
 * Converting the gray code sequence to normal binary code sequence allow us to
 * make math operations to determine if the rotation was clockwise or counter-clockwise.
 *
 * @retval: 0, 1, 2 or 3. Represents the normal binary sequence.
 * */
static int __convert_gray_to_binary(encoder_t *encoder)
{
    int clk_status = encoder->pin_digital_read(ENCODER_CLK);
    int dt_status = encoder->pin_digital_read(ENCODER_DT);

    if(clk_status == 0 && dt_status == 0)
    {
        return 0;
    }
    else if(clk_status == 0 && dt_status == 1)
    {
        return 1;
    }
    else if(clk_status == 1 && dt_status == 1)
    {
        return 2;
    }
    else if(clk_status == 1 && dt_status == 0)
    {
        return 3;
    }
    else // physically impossible state
        return 10;
}// end __convert_gray_to_binary


/*
 * @brief update clk and dt pins.
 *          diff var is used to determine if encoder rotation was
 *          clockwise or counter-clockwise
 * */
static void __update_enc_status(encoder_t *encoder)
{
    encoder->__pos = __convert_gray_to_binary(encoder);

    encoder->__diff = encoder->__pos_before - encoder->__pos;
    encoder->__pos_before = encoder->__pos;
}



//==============  PUBLIC FUNCTIONS  ===============//

/**
 * @brief Init the encoder variables.
 *
 */
void encoder_init(encoder_t *encoder)
{
    if(encoder->pin_digital_read == 0 || \
       encoder->clockwise_callback == 0 || \
       encoder->counter_clockwise_callback == 0)
        return;

    encoder->__pos_before = 0;
    encoder->__pos = 0;
    encoder->__diff = 0;

    __update_enc_status(encoder);
}


/*
 * @brief Call this when exti on clk pin is triggered (rise and fall trigger).
 *
 *          Verify if encoder turned clock or counter-clockwise, and
 *          call the proper callback function
 *
 * */
void encoder_clk_pin_change_interrupt_handler(encoder_t *encoder)
{
    __update_enc_status(encoder);

    // Counter-clockwise
    if( (encoder->__diff == -1) || (encoder->__diff == 3) )
    {
        (encoder->counter_clockwise_callback)();
    }
    // Clockwise
    else if((encoder->__diff == 1) || (encoder->__diff == -3))
    {
        (encoder->clockwise_callback)();
    }
    else
    {
        // ignore
        return;
    }
}

/*
 * @brief Call this when exti on dt pin is triggered (rise and fall trigger).
 *
 *          Just update the status, and leave to clk pin to determine the events
 * */
void encoder_dt_pin_change_interrupt_handler(encoder_t *encoder)
{
    __update_enc_status(encoder);
}

