#include <avr/io.h>  // Library untuk mengakses register I/O AVR

int main(void) 
{ 
    DDRD = 0x80;  // set bit 1000 0000 (set output bit ke 7)
    PORTD |= (1 << PD7); // Set pin PD7 ke HIGH (nyalakan LED/output)
    
    while (1);           // Loop tak terbatas (program berjalan terus)
}
