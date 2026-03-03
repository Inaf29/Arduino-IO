#include <avr/io.h>  // Library untuk mengakses register I/O AVR
 
int main(void) 
{ 
    DDRD |= (1 << PD7);   // Set pin PD7 sebagai OUTPUT (untuk LED)
    DDRD &= ~(1 << PD2);  // Set pin PD2 sebagai INPUT (untuk tombol)
    PORTD |= (1 << PD2);  // Aktifkan pull-up resistor internal pada PD2
 
    uint8_t state = 0;    // Variabel untuk menyimpan status LED (0=OFF, 1=ON)
 
    while (1)             // Loop tak terbatas
    { 
        if (!(PIND & (1 << PD2)))  // Jika tombol ditekan (PD2 = LOW)
        { 
            state ^= 1;            // Toggle state (XOR dengan 1, balik nilai 0↔1)
            
            if (state)             // Jika state = 1
                PORTD |= (1 << PD7);   // Nyalakan LED
            else                   // Jika state = 0
                PORTD &= ~(1 << PD7);  // Matikan LED
 
            for (volatile long i=0; i<200000; i++);  // Delay debouncing (anti bouncing tombol)
        } 
    } 
} 