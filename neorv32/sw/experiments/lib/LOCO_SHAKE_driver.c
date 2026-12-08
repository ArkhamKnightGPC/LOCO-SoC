#include "LOCO_SHAKE_driver.h"

void init_LOCO_SHAKE(
    uint8_t sha3_mode,
    unsigned int totalSqueezeByteLen
){
    //force clear on REG[0] to reset FSM and internal registers
    NEORV32_CFS->REG[0] = 1;

    /* REG[2] := output_length
    => exact output size needs to be configured from the start for incremental squeezes */
    NEORV32_CFS->REG[2] = totalSqueezeByteLen*8;

    //set sha3_mode on REG[1]
    NEORV32_CFS->REG[1] = sha3_mode;

    NEORV32_CFS->REG[0] = 0;
}

void absorb_LOCO_SHAKE_inc(
    const unsigned char *input,
    unsigned int inputByteLen,
    bool last_inc
){
    for (size_t i = 0; i < inputByteLen; i++) {
        while (neorv32_slink_tx_full());
        if (i == (inputByteLen - 1) && last_inc) {
            neorv32_slink_put_last(input[i]);
        } else {
            neorv32_slink_put(input[i]);
        }
    }
}

void squeeze_LOCO_SHAKE_inc(
    unsigned char *output,
    unsigned int outputByteLen
){
    for (size_t i = 0; i < outputByteLen; i++) {
        while (neorv32_slink_rx_empty());

        uint32_t rx_word = neorv32_slink_get();
        uint8_t *raw_byte = (uint8_t *)&rx_word;

        output[i] = *raw_byte;
    }
}