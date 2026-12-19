# Dual-Mode Digital Stopwatch (ATmega32)

A digital stopwatch with increment and countdown modes, built with ATmega32 and six multiplexed seven-segment displays. Mini Project 2 of the Standard Embedded Diploma (Edges Training).

## Features
- Increment mode (default): counts up from zero, starting at power-on
- Countdown mode: user sets the start time, buzzer alarm at zero
- Reset, pause, and resume using external interrupts
- Mode toggle with LED indicators (red: counting up, yellow: counting down)
- Hours, minutes, and seconds adjustment buttons

## Hardware
- ATmega32 microcontroller at 16 MHz
- 6 common-anode seven-segment displays, multiplexed
- 7447 BCD to seven-segment decoder (PORTC, first 4 pins)
- NPN transistors to enable each display (PORTA, first 6 pins)
- Push buttons, buzzer, and 2 LEDs

## Concepts Used
- Timer1 in CTC mode for time counting
- External interrupts INT0 (falling edge), INT1 (rising edge), INT2 (falling edge)
- Display multiplexing
- GPIO with internal pull-up and external pull-down resistors

## Pin Mapping
| Function | Pin |
|---|---|
| Reset | PD2 (INT0) |
| Pause | PD3 (INT1) |
| Resume | PB2 (INT2) |
| Mode toggle | PB7 |
| Hours +/- | PB1 / PB0 |
| Minutes +/- | PB4 / PB3 |
| Seconds +/- | PB6 / PB5 |
| Buzzer | PD0 |
| Red LED (count up) | PD4 |
| Yellow LED (count down) | PD5 |

## Language
Embedded C
