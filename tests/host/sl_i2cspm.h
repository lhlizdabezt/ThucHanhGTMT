#ifndef HOST_SL_I2CSPM_H
#define HOST_SL_I2CSPM_H

#include <stdint.h>

/* Only the members that aht20.c reads or writes are modeled here. */
typedef struct { unsigned transfers; } sl_i2cspm_t;
typedef enum { i2cTransferDone, i2cTransferNack } I2C_TransferReturn_TypeDef;
typedef struct {
    uint16_t addr;
    enum { I2C_FLAG_WRITE, I2C_FLAG_READ } flags;
    struct {
        uint8_t *data;
        uint16_t len;
    } buf[1];
} I2C_TransferSeq_TypeDef;

I2C_TransferReturn_TypeDef I2CSPM_Transfer(sl_i2cspm_t *bus, I2C_TransferSeq_TypeDef *seq);

#endif
