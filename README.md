


# STM32 NUCLEO-F429ZI RTOS RFID, OLED & MAX7219 Display Project

This project demonstrates a professional, modular RTOS application for the STM32 NUCLEO-F429ZI board, integrating MFRC522 RFID (SPI), 128x64 OLED (I2C, u8g2), and MAX7219 8-digit 7-segment display (SPI). The system uses CMSIS-RTOS v2 (FreeRTOS) for multitasking, with robust queue-based inter-task communication and real-time RTC display. All code is documented with Doxygen and designed for maintainability and extensibility.


## Features
- **Hardware**
   - STM32 NUCLEO-F429ZI
   - MFRC522 RFID module (SPI)
   - OLED 128x64 (I2C, PB8/PB9, u8g2)
   - MAX7219 8-digit 7-segment display (SPI)
- **Software**
   - STM32 HAL, FreeRTOS (CMSIS-RTOS v2)
   - u8g2 graphics library
- **Functionality**
   - OLED displays real-time RFID UID and access status
   - Project name shown at the top of the OLED
   - MAX7219 displays RTC time (HH.MM.SS) with decimal points
   - RFID data acquired by dedicated RTOS task, sent via message queue
   - UART3 outputs debug/error messages
   - Professional Doxygen documentation throughout all major modules
   - Modular, macro-configurable task/thread attributes
   - RTC time initialized only on first boot (backup register logic)
   - Error handling: queue/task creation failure triggers Error_Handler


## Directory Structure
```
NUCLEO-F429ZI_OLED_RC522_MAX7219_RTOS/
├── Core/
│   ├── Inc/         # Header files (main.h, FreeRTOSConfig.h, task headers)
│   └── Src/         # Source files (main.c, rtos tasks, peripheral logic)
├── Hardware/
│   ├── rc522/       # MFRC522 RFID low-level driver
│   ├── oled/        # OLED low-level driver
│   ├── max7219/     # MAX7219 low-level driver
│   └── u8g2/        # u8g2 graphics library
├── Drivers/         # STM32 HAL, CMSIS, etc.
├── MDK-ARM/         # Keil project files
├── Middlewares/     # Third-party middleware (FreeRTOS, etc.)
├── README.md        # This documentation
└── LICENSE          # License file
```


## Quick Start
1. **Hardware Connection**
   - **OLED (I2C)**: SCL → PF1, SDA → PF0, VCC → 5V, GND → GND
   - **MFRC522 RFID (SPI)**:
      - SCK  → PD3
      - MISO → PC2
      - MOSI → PC3
      - NSS/CS → PB8
      - RST  → PB9
      - VCC  → 3.3V
      - GND  → GND
   - **MAX7219 (SPI1)**:
      - SCK  → PA5
      - MISO → PA6
      - MOSI → PA7
      - CS   → PF12
   - 4.7kΩ pull-up resistors required on SCL/SDA
2. **Development Environment**
   - Keil uVision
   - Use STM32CubeMX to verify SPI/I2C/FreeRTOS configuration
   - Confirm includePath for standard C headers in IDE (for stdio.h, string.h)
3. **Build & Flash**
   - Import the project, build, and flash to NUCLEO-F429ZI
4. **Display Verification**
   - OLED shows RFID UID/status, MAX7219 shows RTC time (HH.MM.SS)


## Main Code Structure
- `main.c`: System initialization, RTC setup, RTOS task startup
- `rc522_rtos_task.c/h`: MFRC522 acquisition task, message queue, UART debug
- `oled_rtos_task.c/h`: OLED display task, RTC time display, project name, message queue
- `max7219_rtos_task.c/h`: MAX7219 display task, RTC time display, macro config
- `oled_driver.c/h`: OLED initialization, u8g2 interface
- `Hardware/rc522/`: MFRC522 low-level driver
- `Hardware/oled/`: OLED low-level driver
- `Hardware/max7219/`: MAX7219 low-level driver
- `Hardware/u8g2/`: u8g2 graphics library


## Advanced Features
- **Doxygen Documentation**: All core code is documented with professional English Doxygen comments
- **Extensible**: Macro-based config, easy to add new display modes, sensors, animations
- **Error Handling**: UART3 outputs error messages; queue/task creation failure triggers Error_Handler
- **RTC Time Display**: MAX7219 7-segment shows current time (HH.MM.SS) with decimal points
- **Queue-based Inter-task Communication**: RFID data sent to OLED via message queue
- **RTC Initialization**: Time set only on first boot using backup register logic


## License
This project is licensed under the MIT License. See LICENSE for details.
Third-party components:
- u8g2 graphics library: Apache 2.0
- STM32 HAL/LL drivers: STMicroelectronics license
- FreeRTOS: MIT License
Please retain all third-party LICENSE files.


## Acknowledgments
- [u8g2 Library](https://github.com/olikraus/u8g2)
- [STM32CubeMX](https://www.st.com/en/development-tools/stm32cubemx.html)
- [FreeRTOS](https://www.freertos.org)
- [MAX7219 Reference](https://datasheets.maximintegrated.com/en/ds/MAX7219-MAX7221.pdf)