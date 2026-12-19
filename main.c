#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

// Time variables
unsigned char hours = 0;
unsigned char minutes = 0;
unsigned char seconds = 0;

// State variables
unsigned char running = 1;     // 1 = running, 0 = stopped
unsigned char mode = 0;       // 0 = stopwatch, 1 = countdown

// Button flags
unsigned char flag_hour_inc = 0, flag_hour_dec=0;
unsigned char flag_min_inc = 0, flag_min_dec=0;
unsigned char flag_sec_inc = 0, flag_sec_dec=0;
unsigned char toggle_flag = 0;   // for mode toggle button

// Triggered every 1 second using CTC mode
ISR (TIMER1_COMPA_vect)
{
	if(running == 1)
	{
		if(mode == 0)  //count up
		{
			seconds++;
			if(seconds == 60)
			{
				seconds = 0;
				minutes++;
				if(minutes == 60)
				{
					minutes = 0;
					hours++;
					if(hours == 100)  // Limit hours to 2 digits
					{
						hours = 0;
					}
				}
			}
		}
		else   // count down
		{
			if (hours > 0 || minutes > 0 || seconds > 0)
			{
				if (seconds == 0)
				{
					seconds = 59;
					if (minutes == 0)
					{
						minutes = 59;
						if (hours > 0)
						{
							hours--;
						}
					}
					else
					{
						minutes--;
					}
				}
				else
				{
					seconds--;
				}
			}
			else
			{
				// Count down finished → stop and trigger buzzer
				running = 0;
				PORTD |= (1<<PD0);   //buzzer ON
			}
		}
	}
}

// INT0 → Reset time
ISR (INT0_vect)
{
	hours = 0;
	minutes = 0;
	seconds = 0;
	TCNT1 = 0;
	PORTD &= ~(1<<PD0);  // Turn off buzzer
}

// INT1 → Pause
ISR (INT1_vect)
{
	running = 0;
}

// INT2 → Resume
ISR(INT2_vect)
{
	running = 1;
}

// Timer1 → CTC mode, compare match every 1 second
void Timer1_init()
{
	TCNT1 = 0;
	OCR1A = 15624;              // 1 second at 16 MHz, prescaler 1024
	TIMSK |= (1<<OCIE1A);       // Enable compare match interrupt
	TCCR1A = (1<<FOC1A);        // Non-PWM mode
	TCCR1B = (1<<WGM12) | (1<<CS12) | (1<<CS10);   // CTC (mode 4), prescaler 1024
}

// INT0 → Reset button
void INT0_init()
{
	DDRD &= ~(1<<PD2);       // PD2 input
	PORTD |= (1<<PD2);       // Enable pull-up
	MCUCR |= (1<<ISC01);     // Falling edge
	MCUCR &= ~(1<<ISC00);
	GICR  |= (1<<INT0);
}

// INT1 → Pause button
void INT1_init()
{
	DDRD &= ~(1<<PD3);        // PD3 input
	MCUCR |= (1<<ISC11) | (1<<ISC10);    // Rising edge
	GICR |= (1<<INT1);
}

// INT2 → Resume button
void INT2_init()
{
	DDRB &= ~(1<<PB2);        // PB2 input
	PORTB |= (1<<PB2);        // Enable pull-up
	MCUCSR &= ~(1<<ISC2);     // Falling edge
	GICR |= (1<<INT2);
}

// Toggle stopwatch mode
void toggle_mode(void)
{
	if (!(PINB & (1<<PB7)))    // If button is pressed
	{
		if(toggle_flag == 0)   // Only toggle on first press
		{
			toggle_flag = 1;
			mode ^= 1;    // Flip mode

			if (mode == 0)   // count up
			{
				PORTD |=  (1<<PD4);  // Red LED ON
				PORTD &= ~(1<<PD5);  // Yellow LED OFF
				PORTD &= ~(1<<PD0);  // Buzzer OFF
			}
			else   // Countdown
			{
				PORTD |=  (1<<PD5);   // Yellow LED ON
				PORTD &= ~(1<<PD4);   // Red LED OFF
			}
		}
	}
	else
	{
		toggle_flag = 0;   // Reset flag when button released
	}
}

void adjust_time(void)
{


	if (running == 0)  // Only allow adjustment when paused
	{
		// Hour increment
		if (!(PINB & (1<<PB1)))
		{
			if(flag_hour_inc == 0)
			{
				flag_hour_inc = 1;
				if (hours == 99)
				{
					hours = 0;
				}
				else
				{
					hours++;
				}
			}
		}
		else
		{
			flag_hour_inc = 0;
		}

		// Hour decrement
		if (!(PINB & (1<<PB0)))
		{
			if(flag_hour_dec == 0)
			{
				flag_hour_dec = 1;
				if (hours == 0)
				{
					hours = 99;
				}
				else
				{
					hours--;
				}
			}
		}
		else
		{
			flag_hour_dec = 0;
		}

		// Minute increment
		if (!(PINB & (1<<PB4)))
		{
			if(flag_min_inc == 0)
			{
				flag_min_inc = 1;
				if (minutes == 59)
				{
					minutes = 0;
				}
				else
				{
					minutes++;
				}
			}
		}
		else
		{
			flag_min_inc = 0;
		}

		// Minute decrement
		if (!(PINB & (1<<PB3)))
		{
			if(flag_min_dec == 0)
			{
				flag_min_dec = 1;
				if (minutes == 0)
				{
					minutes = 59;
				}
				else
				{
					minutes--;
				}
			}
		}
		else
		{
			flag_min_dec = 0;
		}

		// Second increment
		if (!(PINB & (1<<PB6)))
		{
			if(flag_sec_inc == 0)
			{
				flag_sec_inc = 1;
				if (seconds == 59)
				{
					seconds = 0;
				}
				else
				{
					seconds++;
				}
			}
		}
		else
		{
			flag_sec_inc = 0;
		}

		// Second decrement
		if (!(PINB & (1<<PB5)))
		{
			if (flag_sec_dec == 0)
			{
				flag_sec_dec = 1;
				if (seconds == 0)
				{
					seconds = 59;
				}
				else
				{
					seconds--;
				}
			}
		}
		else
		{
			flag_sec_dec = 0;
		}
	}
}

// 6-digit 7-segment display driven by PORTA
void display()
{
	int digits[6];
	digits[0] = hours / 10;
	digits[1] = hours % 10;
	digits[2] = minutes / 10;
	digits[3] = minutes % 10;
	digits[4] = seconds / 10;
	digits[5] = seconds % 10;

	for (int i = 0; i < 6; i++)
	{
		PORTA = (1 << i);           // Enable one digit
		PORTC = digits[i] & 0x0F;   // Output BCD
		_delay_ms(5);               // Small delay for persistence
		PORTA = 0x00;               // Turn off digit
	}
}

int main()
{
	// I/O configuration
	DDRC |= 0x0F;         // PORTC lower 4 bits → BCD output
	DDRA |= 0x3F;         // PORTA lower 6 bits → Digit select
	DDRD |= (1<<PD4) | (1<<PD5) | (1<<PD0);   // LEDs + buzzer as output
	DDRB = 0;             // PORTB inputs (buttons)

	// Enable pull-ups
	PORTB = 0xFF;
	// Initial LED state
	PORTD |= (1<<PD4);   // Stopwatch LED ON
	PORTD &= ~(1<<PD5);
	PORTD &= ~(1<<PD0);

	// Enable global interrupts
	SREG |= (1<<7);

	// Init peripherals
	Timer1_init();
	INT0_init();
	INT1_init();
	INT2_init();


	while(1)
	{
		display();       // Refresh 7-segment display
		toggle_mode();   // Check mode toggle
		adjust_time();   // Check time adjustment buttons
	}
}
