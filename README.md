# BLE Sensing and Indoor Positioning Lab

This computer interfacing lab has two prototypes. In the first, a Silicon Labs EFR32MG21 reads an AHT20 over I2C, displays temperature and relative humidity on an LCD, and sends the readings over Bluetooth Low Energy (BLE) and UART. A Windows C program logs the serial samples in SQLite. In the second, an Android app estimates position from the received signal strength (RSSI) of three BLE beacons.

You can [test the AHT20 driver](#test-the-aht20-driver) with a C compiler and no board. The [lab images](#lab-images) show the original hardware and app results.

## Project files

| Component | Files |
| --- | --- |
| Silicon Labs board project | [Simplicity Studio project](LONG1_2-20260513T142225Z-3-001/LONG1_2/LONG1_2.slcp), [application and BLE payload](LONG1_2-20260513T142225Z-3-001/LONG1_2/app.c), [AHT20 driver](LONG1_2-20260513T142225Z-3-001/LONG1_2/aht20.c), [LCD formatting](LONG1_2-20260513T142225Z-3-001/LONG1_2/lcd_display.c) |
| Windows logger | [C logger with Win32 serial I/O and SQLite](TH%20GTMT-20260513T142230Z-3-001/TH%20GTMT/TEST.c) |
| Android positioning | [Kotlin source excerpt](LONG1_2-20260513T142225Z-3-001/LONG1_2/a.kt), [calculation excerpt](LONG1_2-20260513T142225Z-3-001/LONG1_2/k.kotlin.calculateP) |
| Coursework | [Project report](22207056_report_DoAn.pdf), [presentation](22207056_report_DoAn%20%282%29.pptx), [Lab 6 report](22207056_report_lab6.pdf) |

## Test the AHT20 driver

From the repository root, run these commands in PowerShell with MinGW-w64 GCC. The [test program](tests/host/test_aht20.c) compiles the original driver with simulated I2C transfers and delays. Keep the headers in `tests/host` out of the firmware build.

~~~powershell
$driver = "LONG1_2-20260513T142225Z-3-001/LONG1_2"
gcc -std=c11 -Wall -Wextra -Werror -pedantic -Itests/host "-I$driver" tests/host/test_aht20.c "$driver/aht20.c" -o test_aht20.exe
if ($LASTEXITCODE -eq 0) { .\test_aht20.exe }
~~~

The expected output is `PASS: 7 AHT20 driver cases with simulated I2C and timing.` The cases cover successful and failed initialization, two numeric conversions, a busy sensor, a failed trigger, and a failed read. The last three cases also verify that the caller's previous readings stay intact.

![Seven-byte test reply. The two halves of byte 3 belong to the humidity and temperature codes.](assets/gtmt-motion.svg)

In the illustrated test, the driver separates two 20-bit values. The upper four bits of byte 3 complete the humidity code. The lower four bits start the temperature code.

| Reading | Raw value | Conversion in the driver | Result |
| --- | --- | --- | --- |
| Relative humidity | `0x80000` | $100 \times 524288 / 2^{20}$ | 50% RH |
| Temperature | `0x60000` | $200 \times 393216 / 2^{20} - 50$ | 25 °C |

The driver checks the busy flag but does not verify the cyclic redundancy check (CRC) byte. The test uses a placeholder there. The simulated cases check code behavior only. They cannot establish sensor accuracy or physical bus timing.

## Build and inspect

### EFR32 sensor node

1. Open the `LONG1_2.slcp` project in Simplicity Studio with Simplicity SDK 2024.6.2. The project specifies the BRD4180B radio board. Check the mainboard and sensor connections against the [board guide](https://www.silabs.com/documents/public/user-guides/ug427-brd4180b-user-guide.pdf) and the project's [pin configuration](LONG1_2-20260513T142225Z-3-001/LONG1_2/LONG1_2.pintool.xml).
2. Build and flash with the compatible mainboard and debugger. The firmware starts with placeholder readings in the advertising payload. Wait for the first successful sensor read before interpreting the data.
3. Connect over the board's virtual COM port at 115200 baud, 8N1. Look for lines beginning with `D:`. The fields after the prefix are temperature in degrees Celsius and relative humidity in percent.

![The sensor timer runs every 1,000 ms. The nominal advertising interval is 50 ms.](assets/portfolio-motion.svg)

### Windows SQLite logger

From the repository root, use PowerShell with MinGW-w64 GCC on `PATH`.

```powershell
Set-Location "TH GTMT-20260513T142230Z-3-001\TH GTMT"
gcc TEST.c sqlite3.c -o App.exe
.\App.exe
```

Before compiling, set `COM_PORT_NAME` in `TEST.c` to the port shown in Windows Device Manager. The C literal for COM10 is `"\\\\.\\COM10"`. Close other serial applications before starting the logger. Press **R** to begin saving rows, **S** to return to the menu, or **Esc** at the menu to exit. The executable writes `sensor_data.db` in its working directory.

The host menu sends period and start/stop commands. The checked-in firmware snapshot transmits samples on its timer and has no matching command parser. The period columns in the database reflect the host menu values. The checked-in database schema records timestamp, temperature, humidity, sensor period, and BLE period, while the archive includes an earlier screenshot with an RSSI column.

### Android positioning

Review the [beacon placement](assets/evidence/beacon-placement-room-diagram.png) and [trilateration diagram](assets/evidence/rssi-trilateration-diagram.png) next to the Kotlin excerpts. The archived captures show the estimated position on an 8 x 8 map and the readings from beacons F1, F2, and F3. The source excerpts support review of the calculation and map updates. A separate Android project would be needed to rebuild that application.

## Lab images

| Sensor conversion | Serial logger | SQLite recording |
| --- | --- | --- |
| ![AHT20 temperature and relative humidity conversion](assets/evidence/aht20-i2c-read.png) | ![UART frames and logger save messages](assets/evidence/uart-vcom-sqlite-terminal.png) | ![Archived SQLite sensor records](assets/evidence/sqlite-sensor-table.png) |

| Position calculation | Android map | Beacon readings |
| --- | --- | --- |
| ![Kotlin trilateration excerpt](assets/evidence/kotlin-trilateration-snippet.png) | ![Indoor position on the room map](assets/evidence/android-room-map.png) | ![BLE beacon RSSI and estimated distance](assets/evidence/android-beacon-readings.jpg) |

The [full Android screen](assets/evidence/android-ble-position-screen.jpg) and [data-flow animation](assets/gtmt-data-flow.gif) are also available.

## Troubleshooting

- If Windows reports that the COM port cannot open, check the port number and close any Simplicity Studio or serial terminal session that holds the port.
- If the logger opens but saves no rows, use a serial terminal first to confirm that complete `D:<temperature>,<humidity>` lines arrive. Close the terminal before starting the logger.
- If the BLE map position moves while a receiver is stationary, compare the beacon RSSI readings and placement geometry. The archive provides prototype screenshots without a position-accuracy measurement.

The Windows logger built with MinGW-w64 GCC from the repository files. Live sensor readings and localization accuracy require the original lab hardware and setup. Download the tagged files from the [latest release](https://github.com/lhlizdabezt/ThucHanhGTMT/releases/latest).
