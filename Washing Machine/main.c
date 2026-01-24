#include <reg51.h>
#include <string.h>
#define lcd_width 20
#define lcd_height 4

int cursor_pos = 0;
sbit c1 = P1 ^ 0;
sbit c2 = P1 ^ 1;
sbit c3 = P1 ^ 2;
sbit r1 = P1 ^ 3;
sbit r2 = P1 ^ 4;
sbit r3 = P1 ^ 5;
sbit r4 = P1 ^ 6;
sbit in1 = P2 ^ 0;
sbit in2 = P2 ^ 1;
sbit in3 = P2 ^ 6;
sbit in4 = P2 ^ 7;

void start_washing();
void delay_ms(unsigned int ms);
void lcd_send_byte(unsigned char byte_val);
void lcd_command(unsigned char cmd);
void lcd_goto(unsigned char row, unsigned char col);
void send_lcd(unsigned char *s);
int read_keypad();
void clear_screen();
void show_manual();
void display_otp(char *string, unsigned int *string_length, int number);
void verify_otp(char *string, unsigned int *string_length, int *is_verified);
void handle_admin_functions(int number, int *user_choice);


void main()
{
	char string[80] = "Enter otp to continue : ";
	unsigned int string_size = 24;
	int number;
	int is_verified = 0;
	int user_choice = -1;

	// Initialize UART for 9600 baud at 11.0592 MHz crystal
	SCON = 0x50;	  // 8-bit UART, enable receiver
	TMOD = 0x20;	  // Timer 1 in mode 2 (auto-reload)
	TH1 = TL1 = 0xFD; // 9600 baud
	TR1 = 1;		  // Start timer 1
	// Initialize LCD
	clear_screen();
	delay_ms(100);

	// Display text on different rows
	lcd_goto(0, 0);
	send_lcd("Washing Machine");

	lcd_goto(1, 0);
	send_lcd("Status: Ready");

	lcd_goto(2, 0);
	send_lcd("Devesh Sharma");

	while (1)
	{
		delay_ms(100);
		clear_screen();
		if (!is_verified)
		{
			send_lcd(string);
			number = read_keypad();
			if (number == 123)
			{
				verify_otp(string, &string_size, &is_verified);
			}
			else if (number != -1)
			{
				display_otp(string, &string_size, number);
			}
		}
		else
		{
			show_manual();
			number = read_keypad();
			handle_admin_functions(number, &user_choice);
		}
		// show_manual();
		// number = read_keypad();
		// handle_admin_functions(number, &user_choice);
	}
}

void start_washing()
{
	in1 = 1;		// Start washing motor
	in2 = 0;		// Stop drying motor
	delay_ms(1000); // Simulate washing time
	in2 = 1;		// Start drying motor
	delay_ms(500);	// Simulate drying time
	in1 = 0;
	delay_ms(1000);
}

void stop_washing()
{
	in1 = 0;
	in2 = 0;
}

void start_drying()
{
	in4 = 0;
}

void stop_drying()
{
	in4 = 1;
}

void handle_admin_functions(int number, int *user_choice)
{
	if (*user_choice != -1 && number == -1)
	{
		number = *user_choice;
		switch (number)
		{
		case 1:
			start_washing();
			break;
		case 2:
			stop_washing();
			break;
		case 3:
			start_drying();
			break;

		case 4:
			stop_drying();
			break;
		default:
			break;
		}
		return;
	}
	else if (*user_choice == -1 && number != -1)
	{
		*user_choice = number;
	}

	if (*user_choice == -1)
	{
		*user_choice = number;
	}
	if (*user_choice != -1 && number == 0)
	{
		number = *user_choice;
		*user_choice = -1;
	}
	switch (number)
	{
	case 1:
		clear_screen();
		send_lcd("Washing Started");
		start_washing();
		break;
	case 2:
		clear_screen();
		send_lcd("Washing Stopped");
		stop_washing();
		break;
	case 3:
		clear_screen();
		send_lcd("Drying Started");
		start_drying();
		break;

	case 4:
		clear_screen();
		send_lcd("Drying Stopped");
		stop_drying();
		break;
	default:
		break;
	}
}

void delay_ms(unsigned int ms)
{
	unsigned int i, j;
	for (i = 0; i < ms; i++)
		for (j = 0; j < 123; j++)
			;
}

void lcd_send_byte(unsigned char byte_val)
{
	SBUF = byte_val;
	while (TI == 0)
		;
	TI = 0;
	delay_ms(1);
}

void lcd_command(unsigned char cmd)
{
	lcd_send_byte(0xFE); // Command prefix
	lcd_send_byte(cmd);
	delay_ms(2);
}

void lcd_goto(unsigned char row, unsigned char col)
{
	unsigned char pos;
	if (row == 0)
		pos = 0x00 + col;
	else if (row == 1)
		pos = 0x40 + col;
	else if (row == 2)
		pos = 0x14 + col;
	else
		pos = 0x54 + col;

	lcd_command(0x80 | pos);
	cursor_pos = row * lcd_width + col;
}

// Send string to LCD
void send_lcd(unsigned char *s)
{
	int i = 0;
	int j = 1;
	while (*s != '\0')
	{
		lcd_send_byte(*s);
		i++;
		s++;
		cursor_pos++;
		if (i >= lcd_width - 1)
		{
			lcd_goto(j, 0);
			j++;
			i = 0;
		}
	}
}

// Clear entire LCD screen
void clear_screen()
{
	lcd_command(0x01); // Clear display command
	delay_ms(2);
	cursor_pos = 0;
}

void show_manual()
{
	clear_screen();
	lcd_goto(0, 0);
	send_lcd("Press 1 to wash");
	lcd_goto(1, 0);
	send_lcd("Press 2 to stop");
	lcd_goto(2, 0);
	send_lcd("Press 3 for drying");
	delay_ms(2000);
}

int read_keypad()
{

	c1 = c2 = c3 = 1;
	r1 = r2 = r3 = r4 = 0;
	if (c1 == 0)
	{
		r1 = r2 = r3 = r4 = 1;
		c1 = c2 = c3 = 0;
		if (r1 == 0)
		{
			return 1;
		}
		else if (r2 == 0)
		{
			return 4;
		}
		else if (r3 == 0)
		{
			return 7;
		}
		else if (r4 == 0)
		{
		}
	}
	else if (c2 == 0)
	{
		r1 = r2 = r3 = r4 = 1;
		c1 = c2 = c3 = 0;
		if (r1 == 0)
		{
			return 2;
		}
		else if (r2 == 0)
		{
			return 5;
		}
		else if (r3 == 0)
		{
			return 8;
		}
		else if (r4 == 0)
		{
			return 0;
		}
	}
	else if (c3 == 0)
	{
		r1 = r2 = r3 = r4 = 1;
		c1 = c2 = c3 = 0;
		if (r1 == 0)
		{
			return 3;
		}
		else if (r2 == 0)
		{
			return 6;
		}
		else if (r3 == 0)
		{
			return 9;
		}
		else if (r4 == 0)
		{
			return 123;
		}
	}
	return -1;
}


void display_otp(char *string, unsigned int *string_length, int number)
{
	// Append the digit to the string
	string[*string_length] = (number % 10) + '0';
	(*string_length)++;
	string[*string_length] = '\0'; // Null terminate the string

	// Display the updated string
	clear_screen();
	send_lcd(string);
}
void verify_otp(char *string, unsigned int *string_length, int *is_verified)
{
	int start = *string_length - 1;
	int number = 0;
	int i;
	// Walk back to the first digit of the OTP (after any prompt text)
	while (start >= 0 && string[start] >= '0' && string[start] <= '9')
	{
		start--;
	}
	start++;

	// If no digits were found, show an error
	if (start >= *string_length)
	{
		clear_screen();
		strcpy(string, "No OTP entered.");
		*string_length = strlen(string);
		send_lcd(string);
		delay_ms(2000);
		// Reset the string for new input
		strcpy(string, "Enter otp to continue : ");
		*string_length = strlen(string);
		return;
	}

	for (i = start; i < *string_length; i++)
	{
		number *= 10;
		number += string[i] - '0';
	}

	clear_screen();
	if (number == 1234)
	{
		strcpy(string, "Verified");
		*string_length = strlen(string);
		*is_verified = 1;
		send_lcd(string);
	}
	else
	{
		strcpy(string, "Verification failed.");
		*string_length = strlen(string);
		send_lcd(string);
	}

	delay_ms(2000);
	// Reset the string for new input
	strcpy(string, "Enter otp to continue : ");
	*string_length = strlen(string);
}