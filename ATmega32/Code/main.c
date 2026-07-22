#include <mega32.h>
#include <delay.h>
#include <string.h>
#include <alcd.h>

// 7-Segment lookup table (Common Cathode)
unsigned char seg_data[10] = {0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F};

// Display digits (HHMM) - initially all zero
unsigned char digits[4] = {0, 0, 0, 0};

// GPS buffer
char gps_buffer[120];
unsigned char gps_index = 0;
bit gps_data_ready = 0;

// Time variables
unsigned char hour = 0, minute = 0;
bit time_valid = 0;          // Flag to know if we have valid time

// Display one digit
void display_digit(unsigned char pos, unsigned char num)
{
    PORTC = seg_data[num];
    PORTA = ~(1 << pos);
    delay_ms(4);
    PORTA = 0xFF;
}

// Multiplexing
void update_display(void)
{
    static unsigned char pos = 0;
    display_digit(pos, digits[pos]);
    pos = (pos + 1) % 4;
}

// Parse GPS time
void parse_gps_time(void)
{
    char *ptr;
    unsigned int total_minutes;
    
    if (strstr(gps_buffer, "$GPRMC") || strstr(gps_buffer, "$GPGGA")) {
        ptr = strchr(gps_buffer, ',');
        if (ptr) {
            ptr++;
            if (strlen(ptr) >= 6) {
                hour   = (ptr[0]-'0')*10 + (ptr[1]-'0');
                minute = (ptr[2]-'0')*10 + (ptr[3]-'0');
                
                // UTC to Iran Time (+3:30)
                total_minutes = (unsigned int)hour * 60 + minute + 210;
                if (total_minutes >= 1440) 
                    total_minutes -= 1440;
                
                hour = total_minutes / 60;
                minute = total_minutes % 60;
                
                digits[0] = hour / 10;
                digits[1] = hour % 10;
                digits[2] = minute / 10;
                digits[3] = minute % 10;
                
                time_valid = 1;          // Time is now valid
            }
        }
    }
}

// UART RX Interrupt
interrupt [USART_RXC] void usart_rx_isr(void)
{
    char c = UDR;
    
    if (c == '$') 
        gps_index = 0;
    
    if (gps_index < sizeof(gps_buffer)-1) {
        gps_buffer[gps_index++] = c;
        if (c == '\n' || c == '\r') {
            gps_buffer[gps_index] = '\0';
            gps_data_ready = 1;
            gps_index = 0;
        }
    }
}

void main(void)
{
    unsigned int lcd_timer = 0;

    DDRA = 0xFF;
    DDRC = 0xFF;
    PORTA = 0xFF;
    PORTC = 0x00;

    // USART for 1MHz
    UCSRA = (1<<U2X);
    UCSRB = (1<<RXEN) | (1<<RXCIE);
    UCSRC = (1<<URSEL) | (1<<UCSZ1) | (1<<UCSZ0);
    UBRRL = 12;
    UBRRH = 0;
    
    #asm("sei")
    
    // Alphanumeric LCD initialization
    // Connections are specified in the
    // Project|Configure|C Compiler|Libraries|Alphanumeric LCD menu:
    // RS - PORTB Bit 0
    // RD - PORTB Bit 1
    // EN - PORTB Bit 2
    // D4 - PORTB Bit 4
    // D5 - PORTB Bit 5
    // D6 - PORTB Bit 6
    // D7 - PORTB Bit 7
    // Characters/line: 16
    lcd_init(16);

    while (1)
    {
        update_display();
        
        
        
        if (gps_data_ready)
        {
            parse_gps_time();
            gps_data_ready = 0;
        }
        
        lcd_timer++;
        if (lcd_timer >= 350)
        {
            lcd_timer = 0;

            if (time_valid)
            {
                lcd_gotoxy(0, 0);
                lcd_puts("Time: ");
                lcd_putchar(digits[0] + '0');
                lcd_putchar(digits[1] + '0');
                lcd_putchar(':');
                lcd_putchar(digits[2] + '0');
                lcd_putchar(digits[3] + '0');
                lcd_puts("   ");

                lcd_gotoxy(0, 1);
                lcd_putsf("GPS Synced     ");
            }
            else
            {
                lcd_gotoxy(0, 0);
                lcd_puts("Waiting for GPS");
                lcd_gotoxy(0, 1);
                lcd_putsf("                ");
            }
        }
        
    }
}