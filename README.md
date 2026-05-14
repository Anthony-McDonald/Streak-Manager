# Arduino Counter with 7-Segment Display and Sensor Input

This Arduino sketch implements a **digital counter with 7-segment display**, **sensor-based input control**, and **audio feedback** using a buzzer. It supports incrementing, decrementing, and resetting the counter via analog sensor inputs, and provides visual feedback through a 4-digit 7-segment display. The counter value is saved to EEPROM so it persists after power loss.

## Components Used

- **Arduino Uno** (or compatible)
- **7-Segment Display (common cathode)** with shift register (e.g., 74HC595)
- **Analog Sensor** (e.g., potentiometer, touch sensor, or button)
- **Buzzer** for audio feedback
- **EEPROM** for non-volatile storage of counter state

## Pin Connections

| Component         | Arduino Pin |
|------------------|-------------|
| Shift Register Latch | 9         |
| Shift Register Clock | 10        |
| Shift Register Data  | 8         |
| 7-Segment Digit Pins | 2, 3, 4, 5 |
| Sensor Input       | A0          |
| Buzzer             | 11          |

## Features

### 1. Counter Functionality
- **Increment**: Triggered by sensor value `119`
- **Decrement**: Triggered by sensor value `32`
- **Reset**: Triggered by sensor value `0`

### 2. 7-Segment Display
- Displays 4-digit numbers (0000 to 9999)
- Uses shift register for efficient pin usage
- Refreshes display continuously in loop

### 3. Audio Feedback
- **Add**: Plays a higher tone (523 Hz)
- **Subtract**: Plays a lower tone (392 Hz)
- **Reset**: Plays a reset tone (262 Hz)
- **Error**: Plays an error tone (132 Hz) when trying to subtract from 0

### 4. Sequence Detection
- Triggers a **buzzer sequence** (ascending tones) every **10 increments** (e.g., 10, 20, 30, etc.)
- Prevents re-triggering on same value

### 5. Non-blocking Debounce
- Implements **non-blocking debounce** for stable sensor input handling

### 6. EEPROM Persistence
- Saves the counter value and last triggered sequence to EEPROM
- Restores value on power-up

## Sensor Input Mapping

| Sensor Value | Action         |
|--------------|----------------|
| `119`        | Add 1          |
| `32`         | Subtract 1     |
| `0`          | Reset Counter  |

> *Note: You can adjust these values to match your sensor's output range.*

## Serial Monitor Output

The sketch outputs the raw sensor value to the Serial Monitor for debugging purposes.

## How It Works

1. **Setup**
   - Initializes pins and serial communication.
   - Reads counter value and last sequence trigger from EEPROM.

2. **Loop**
   - Reads sensor input.
   - Debounces input and triggers actions.
   - Updates buzzer sequence.
   - Updates 7-segment display.
   - Saves current counter and sequence state to EEPROM.

## Example Usage

1. Connect sensor to analog pin A0.
2. Connect 7-segment display with shift register to digital pins 8–10 and 2–5.
3. Connect buzzer to digital pin 11.
4. Upload code.
5. Use sensor to control the counter:
   - `119`: Add
   - `32`: Subtract
   - `0`: Reset

## Implementation

![an image showing a physical implementation of the counter](./images/counter.png)

## Future Enhancements

- Implement **customizable sensor thresholds**.
