#include <avr/io.h>  // Library untuk mengakses register I/O AVR

int main(void) 
{ 
    DDRD |= (1 << PD7);  // Set pin PD7 sebagai OUTPUT (Data Direction Register D)
    PORTD |= (1 << PD7); // Set pin PD7 ke HIGH (nyalakan LED/output)
    
    while (1);           // Loop tak terbatas (program berjalan terus)
}