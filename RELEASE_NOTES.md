# v1.3.0 - Offline AHT20 driver tests

Run the original AHT20 driver with simulated I2C transfers on a PC. Seven cases check initialization, conversion of both 20-bit fields, busy status, and transfer failures. The illustrated example decodes a seven-byte reply into 25 degrees Celsius and 50% relative humidity. A second diagram explains why several BLE advertisements can carry the same reading.

The driver and logger sources remain unchanged. The tests cover software behavior. Sensor calibration, physical timing, radio reception, and Android positioning still require hardware.

## v1.2.5 - Build and evidence guide

- Linked the firmware, Win32 logger, Kotlin excerpts, and coursework from the README.
- Documented the exact radio board and SDK, serial settings, SQLite columns, and host/firmware command differences.
- Mapped the nine source screenshots to the published evidence gallery. Rebuilt the Windows logger with MinGW-w64 GCC.

The release includes the data-flow animation and a tagged repository snapshot. Hardware behavior is represented by the original lab evidence.
