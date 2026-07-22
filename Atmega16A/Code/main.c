#include <mega16a.h>
#include <delay.h>
#include <string.h>
#include <alcd.h>

// GPS buffer
char gps_buffer[120];
unsigned char gps_index = 0;
bit gps_data_ready = 0;

// Time variables
unsigned char hour = 0, minute = 0;
bit time_valid = 0;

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
                hour = (ptr[0]-'0')*10 + (ptr[1]-'0');
                minute = (ptr[2]-'0')*10 + (ptr[3]-'0');
             
                // UTC to Iran Time (+3:30)
                total_minutes = (unsigned int)hour * 60 + minute + 210;
                if (total_minutes >= 1440)
                    total_minutes -= 1440;
             
                hour = total_minutes / 60;
                minute = total_minutes % 60;
             
                time_valid = 1;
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
  
    DDRB = 0xFF;
  
    // USART initialization (for 1MHz crystal)
    UCSRA = (1<<U2X); 
    UCSRB = (1<<RXEN) | (1<<RXCIE); 
    UCSRC = (1<<URSEL) | (1<<UCSZ1) | (1<<UCSZ0); 
    UBRRH = 0;
    UBRRL = 12; 
   
    #asm("sei")
    
    // LCD initialization
    lcd_init(16);
    
    lcd_gotoxy(0, 0);
    lcd_puts("GPS Clock");
  
    while (1)
    {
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
                lcd_putchar((hour / 10) + '0');
                lcd_putchar((hour % 10) + '0');
                lcd_putchar(':');
                lcd_putchar((minute / 10) + '0');
                lcd_putchar((minute % 10) + '0');
                lcd_puts("      ");
              
                lcd_gotoxy(0, 1);
                lcd_putsf("GPS Synced      ");
            }
            else
            {
                lcd_gotoxy(0, 0);
                lcd_puts("Waiting GPS ...");
                lcd_gotoxy(0, 1);
                lcd_putsf(" ");
            }
        }
     
        delay_ms(1);
    }
}