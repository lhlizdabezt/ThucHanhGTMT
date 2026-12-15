/* Build this file with the course project's original aht20.c on a host PC. */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#include "aht20.h"
#include "sl_sleeptimer.h"

#ifdef NDEBUG
#error "This test requires assertions. Build without NDEBUG."
#endif

static const uint8_t calibrate[] = {0xBE, 0x08, 0x00};
static const uint8_t trigger[] = {0xAC, 0x33, 0x00};
static const uint8_t nominal[] = {0x00, 0x80, 0x00, 0x06, 0x00, 0x00, 0x00};
static const uint8_t mixed[]   = {0x00, 0xAB, 0xCD, 0xF3, 0x45, 0x67, 0x00};
static const uint8_t busy[]    = {0x80, 0x80, 0x00, 0x06, 0x00, 0x00, 0x00};

static sl_i2cspm_t bus;
static const uint8_t *reply;
static unsigned fail_at;
static unsigned delay_ms;

static void reset(const uint8_t *frame, unsigned failed_transfer)
{
    bus.transfers = 0;
    reply = frame;
    fail_at = failed_transfer;
    delay_ms = 0;
}

void sl_sleeptimer_delay_millisecond(uint16_t milliseconds)
{
    assert(bus.transfers == 1 && delay_ms == 0);
    delay_ms = milliseconds;
}

I2C_TransferReturn_TypeDef I2CSPM_Transfer(sl_i2cspm_t *handle, I2C_TransferSeq_TypeDef *seq)
{
    assert(handle == &bus);
    assert(seq->addr == (0x38u << 1));
    ++bus.transfers;
    if (bus.transfers == 1) {
        assert(seq->flags == I2C_FLAG_WRITE);
        assert(seq->buf[0].len == 3);
        assert(memcmp(seq->buf[0].data, reply ? trigger : calibrate, 3) == 0);
    } else {
        assert(bus.transfers == 2 && reply && delay_ms == 80);
        assert(seq->flags == I2C_FLAG_READ);
        assert(seq->buf[0].len == 7);
        if (bus.transfers != fail_at) {
            memcpy(seq->buf[0].data, reply, 7);
        }
    }
    return bus.transfers == fail_at ? i2cTransferNack : i2cTransferDone;
}

static void check_sample(const uint8_t *frame, float expected_temp, float expected_humidity)
{
    float temperature = -999.0f, humidity = -999.0f;
    reset(frame, 0);
    assert(aht20_read(&bus, &temperature, &humidity) == SL_STATUS_OK);
    assert(bus.transfers == 2 && delay_ms == 80);
    assert(fabsf(temperature - expected_temp) < 0.0001f);
    assert(fabsf(humidity - expected_humidity) < 0.0001f);
}

static void check_rejected(const uint8_t *frame, unsigned failure, sl_status_t expected)
{
    float temperature = 12.0f, humidity = 34.0f;
    reset(frame, failure);
    assert(aht20_read(&bus, &temperature, &humidity) == expected);
    assert(bus.transfers == (failure == 1 ? 1u : 2u));
    assert(delay_ms == (failure == 1 ? 0u : 80u));
    assert(temperature == 12.0f && humidity == 34.0f);
}

int main(void)
{
    reset(NULL, 0);
    assert(aht20_init(&bus) == SL_STATUS_OK);
    assert(bus.transfers == 1 && delay_ms == 10);
    reset(NULL, 1);
    assert(aht20_init(&bus) == SL_STATUS_FAIL);
    assert(bus.transfers == 1);

    check_sample(nominal, 25.0f, 50.0f);
    /* Byte 3 combines the last humidity nibble and first temperature nibble. */
    check_sample(mixed, -9.11121368f, 67.11111069f);
    check_rejected(busy, 0, SL_STATUS_BUSY);
    check_rejected(nominal, 1, SL_STATUS_FAIL);
    check_rejected(nominal, 2, SL_STATUS_FAIL);
    puts("PASS: 7 AHT20 driver cases with simulated I2C and timing.");
    return 0;
}
