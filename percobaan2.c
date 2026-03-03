#include <avr/io.h>  // Library untuk mengakses register I/O AVR

int main(void) 
{ 
    DDRD |= (1 << PD7);   // Set pin PD7 sebagai OUTPUT (untuk LED)
    DDRD &= ~(1 << PD2);  // Set pin PD2 sebagai INPUT (untuk tombol)
    PORTD |= (1 << PD2);  // Aktifkan pull-up resistor internal pada PD2
    
    while (1)             // Loop tak terbatas
    { 
        if (!(PIND & (1 << PD2)))  // Jika tombol ditekan (PD2 = LOW)
            PORTD |= (1 << PD7);   // Nyalakan LED (PD7 = HIGH)
        else                       // Jika tombol tidak ditekan
            PORTD &= ~(1 << PD7);  // Matikan LED (PD7 = LOW)
    } 
} 