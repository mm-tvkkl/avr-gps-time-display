#include <mega16a.h>
#include <delay.h>
#include <string.h>
#include <alcd.h>

char gps_buffer[120];
unsigned char gps_index = 0;
bit gps_data_ready = 0;

unsigned char hour = 0, minute = 0;
bit time_valid = 0;

unsigned int lcd_timer = 0;
unsigned int send_timer = 0;

void parse_gps_time(void)
{
    char *ptr;
    unsigned int total_minutes;

    ptr = strstr(gps_buffer, "$GPRMC");
    if (ptr == 0) ptr = strstr(gps_buffer, "$GPGGA");
    
    if (ptr) {
        ptr = strchr(ptr, ',');
        if (ptr) {
            ptr++;
            if (strlen(ptr) >= 6 && ptr[0] >= '0' && ptr[0] <= '9') {
                hour   = (ptr[0]-'0')*10 + (ptr[1]-'0');
                minute = (ptr[2]-'0')*10 + (ptr[3]-'0');
                
                total_minutes = (unsigned int)hour * 60 + minute + 210;
                if (total_minutes >= 1440) total_minutes -= 1440;
                
                hour = total_minutes / 60;
                minute = total_minutes % 60;
                time_valid = 1;
            }
        }
    }
}

void send_gps_test(void)
{
    const char *s = "$GPRMC,182532.000,A,3545.1234,N,05123.5678,E,0.0,0.0,200726,,,A*68\r\n";
    while(*s) {
        while(!(UCSRA & (1<<UDRE)));
        UDR = *s++;
    }
}

interrupt [USART_RXC] void usart_rx_isr(void)
{
    char c = UDR;

    if (c == '$') gps_index = 0;

    if (gps_index < sizeof(gps_buffer)-1) {
        gps_buffer[gps_index++] = c;
        if (c == '\n' || c == '\r' || gps_index > 110) {
            gps_buffer[gps_index] = '\0';
            gps_data_ready = 1;
            gps_index = 0;
        }
    }
}

void main(void)
{
    DDRB = 0xFF;
    
    // USART for 1MHz crystal
    UCSRA = (1<<U2X);
    UCSRB = (1<<RXEN) | (1<<TXEN) | (1<<RXCIE);
    UCSRC = (1<<URSEL) | (1<<UCSZ1) | (1<<UCSZ0);
    UBRRH = 0;
    UBRRL = 12;
   
    #asm("sei")
    
    lcd_init(16);
    
    lcd_gotoxy(0,0);
    lcd_puts("Waiting for GPS");
    delay_ms(2000);

    while (1)
    {
        if (gps_data_ready)
        {
            parse_gps_time();
            gps_data_ready = 0;
        }
        
        send_timer++;
        if (send_timer >= 1500) {
            send_timer = 0;
            send_gps_test();
        }
     
        lcd_timer++;
        if (lcd_timer >= 350)
        {
            lcd_timer = 0;
            
            lcd_gotoxy(0, 0);
            if (time_valid)
            {
                lcd_puts("Time: ");
                lcd_putchar((hour / 10) + '0');
                lcd_putchar((hour % 10) + '0');
                lcd_putchar(':');
                lcd_putchar((minute / 10) + '0');
                lcd_putchar((minute % 10) + '0');
                lcd_puts("     ");
                
                lcd_gotoxy(0, 1);
                lcd_puts("GPS Synced      ");
            }
            else
            {
                lcd_gotoxy(0, 0);
                lcd_puts("Waiting for GPS");
                lcd_gotoxy(0, 1);
                lcd_puts("                ");
            }
        }
        delay_ms(1);
    }
}