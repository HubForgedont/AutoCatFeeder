# AutoCatFeeder

An automated cat feeding system built with Arduino to ensure your feline friend is fed on time, every time.

## Features

- 🕒 Scheduled feeding times (up to 4 times daily)
- 🥣 Portion control with servo-controlled dispensing mechanism
- 📱 LCD display showing next feeding time and status
- 👆 Manual feed button for immediate dispensing
- ⚠️ Low food level detection and notification
- 🔋 Battery backup in case of power outage

## Hardware Requirements

- Arduino Uno or compatible board
- Servo motor (high torque recommended)
- 16x2 LCD display with I2C interface
- DS3231 RTC module
- IR sensor for food level detection
- 3 Push buttons
- Food container and dispensing mechanism
- 9V battery for backup power

## Quick Start

1. **Connect the hardware** according to the circuit diagram in `/docs/circuit_diagram.png`
2. **Install required libraries** through Arduino Library Manager:
   - LiquidCrystal_I2C
   - Servo
   - RTClib
   - Wire
3. **Upload the code** to your Arduino
4. **Power on** and follow the LCD prompts to set the time and feeding schedule

## Default Feeding Schedule

The system comes pre-configured with four daily feeding times:
- 7:00 AM
- 12:00 PM
- 5:00 PM
- 10:00 PM

## Button Controls

- **FEED Button**: Immediately dispense food
- **MENU Button**: Enter settings menu / navigate options
- **SELECT Button**: Select current option

## Adjusting Portion Size

1. Press the MENU button to enter settings
2. Select "Portion Size" using the SELECT button
3. Use MENU button to increase portion size (1-5)
4. Confirm with SELECT button

## Troubleshooting

| Problem | Solution |
|---------|----------|
| LCD not displaying | Check I2C address and connections |
| Food not dispensing | Verify servo connections and mechanism |
| Wrong time | Reset RTC module using the settings menu |
| Low food warning | Refill the food container |

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Acknowledgments

- Thanks to all pet owners who inspired this project
- Special thanks to the Arduino community for their libraries and support

---

*Keep your cat happy and well-fed, even when you're away!*
