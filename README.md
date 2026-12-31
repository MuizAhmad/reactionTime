# Reaction Time Game

A solo or two-player reaction game built on an Arduino Uno. It measures how fast you press a button after a light turns on, and shows the time in milliseconds.

<!-- Add a GIF or video link of one full round here -->

## How to Play

1. Press either button to start.
2. Watch the red, yellow and green countdown.
3. Wait for the white LEDs. The delay is random.
4. Press your button as fast as you can.
5. The winner's white LED stays on and the display shows their time.
6. Press again to play another round.

Pressing early is a false start and restarts the countdown.

## Features

- Five-state finite-state machine
- False-start detection
- Multiplexed 4-digit 7-segment display driven through a 74HC595
- Estimated timing error of 1 to 2 ms

## Parts

| Component | Qty |
|---|---|
| Arduino Uno R3 (ELEGOO) | 1 |
| 74HC595 shift register | 1 |
| 4-digit 7-segment display, common cathode (5641AS) | 1 |
| Push button | 2 |
| LED (1 red, 1 yellow, 1 green, 2 white) | 5 |
| Active buzzer | 1 |
| 1 kΩ resistor (display segments) | 7 |
| 220 Ω resistor (LEDs) | 5 |
| 830-point breadboard and jumper wires | 1 set |

## Wiring

| Arduino pin | Connects to |
|---|---|
| D2 | 74HC595 data (DS, pin 14) |
| D3 | 74HC595 latch (ST_CP, pin 12) |
| D4 | 74HC595 clock (SH_CP, pin 11) |
| D5 | Left button |
| D6 | Right button |
| D7 | Left white LED |
| D8, D9, D10 | Red, yellow, green LEDs |
| D11 | Active buzzer |
| D12 | Right white LED |
| A5, A4, A3, A2 | Display digits 1 to 4 |

- 74HC595 outputs Q1 to Q7 drive segments A to G, each through 1 kΩ.
- 74HC595 VCC and MR go to 5V. GND and OE go to ground.
- Buttons connect to ground and use the internal pull-up resistors.

## Running It

1. Build the circuit using the wiring table.
2. Open `reaction_game/reaction_game.ino` in the Arduino IDE.
3. Select **Arduino Uno** and your port.
4. Click **Upload**.

No external libraries are needed.

## Design Decisions

- **Shift register:** reduces the pins needed from 19 to 15.
- **1 kΩ segment resistors:** all lit segments of a digit share one Arduino pin. With 220 Ω, showing an 8 would draw about 95 mA, well over the pin's 40 mA maximum. 1 kΩ brings it to about 21 mA.

## Known Limitations and Future Work

- Uses blocking delays. A non-blocking version would be more flexible.
- If both players press at practically the same instant, the right button is checked first.
- Possible additions: button interrupts, score keeping and a soldered PCB.
