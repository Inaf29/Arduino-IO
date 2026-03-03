#include <avr/io.h>  // Library untuk mengakses register I/O AVR

void delay_loop()    // Fungsi delay sederhana
{ 
    for (volatile long i=0; i<300000; i++);  // Loop kosong untuk membuat delay
} 
 
int main(void) 
{ 
    DDRD = 0xFF;     // Set semua pin PORTD sebagai OUTPUT (0xFF = 11111111 binary)
 
    while (1)        // Loop tak terbatas
    { 
        PORTD = 0xFF;    // Set semua pin PORTD ke HIGH (nyalakan semua LED)
        delay_loop();    // Tunggu/delay
        PORTD = 0x00;    // Set semua pin PORTD ke LOW (matikan semua LED)
        delay_loop();    // Tunggu/delay
    } 
} 