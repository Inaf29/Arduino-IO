#include <avr/io.h>  // Library untuk mengakses register I/O AVR
 
void delay_loop()    // Fungsi delay sederhana
{ 
    for (volatile long i=0; i<200000; i++);  // Loop kosong untuk membuat delay
} 
 
int main(void) 
{ 
    DDRD = 0xFF;          // Set semua pin PORTD sebagai OUTPUT (untuk LED)
    DDRC &= ~(1 << PC0);  // Set pin PC0 sebagai INPUT (untuk tombol)
    PORTC |= (1 << PC0);  // Aktifkan pull-up resistor internal pada PC0
 
    uint8_t a = 0;        // Variabel counter, dimulai dari 0
 
    while (1)             // Loop tak terbatas
    { 
        if (!(PINC & (1 << PC0)))  // Jika tombol ditekan (PC0 = LOW)
        { 
            a++;          // Increment counter (tambah 1)
            PORTD = a;    // Tampilkan nilai counter pada LED (binary)
            delay_loop(); // Delay untuk debouncing
        } 
    } 
} 