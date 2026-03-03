# Penjelasan Prinsip Kerja Program AVR Microcontroller

## Ringkasan Umum
Kumpulan program ini merupakan pembelajaran dasar pemrograman mikrokontroler AVR (seperti ATmega328P pada Arduino) menggunakan bahasa C. Program-program ini mendemonstrasikan konsep dasar I/O digital, kontrol LED, pembacaan tombol, dan teknik debouncing.

---

## Percobaan 1: LED Menyala Terus (Basic Output)

### Prinsip Kerja:
- Program paling sederhana untuk menghidupkan LED
- Pin PD7 dikonfigurasi sebagai OUTPUT menggunakan register DDRD
- Pin PD7 di-set HIGH untuk menyalakan LED
- LED akan menyala terus menerus

### Konsep Penting:
- **DDRD (Data Direction Register D)**: Menentukan arah pin (0=INPUT, 1=OUTPUT)
- **PORTD**: Mengatur status output pin (0=LOW, 1=HIGH)
- **Bit manipulation**: `(1 << PD7)` menggeser bit 1 ke posisi bit ke-7
- **OR operation** `|=`: Untuk set bit menjadi 1 tanpa mengubah bit lain

---

## Percobaan 2: LED Dikontrol Tombol (Basic Input-Output)

### Prinsip Kerja:
- PD7 sebagai OUTPUT (LED)
- PD2 sebagai INPUT (tombol) dengan pull-up resistor internal aktif
- LED menyala selama tombol ditekan, mati saat tombol dilepas
- Pembacaan status tombol menggunakan register PIND

### Konsep Penting:
- **Pull-up resistor**: Membuat pin INPUT default HIGH, menjadi LOW saat tombol ditekan
- **PIND (Port Input Pins D)**: Register untuk membaca status pin
- **AND operation** `&=`: Untuk clear bit menjadi 0
- **NOT operation** `~`: Membalik semua bit
- **Logika aktif LOW**: Tombol ditekan = 0, tidak ditekan = 1

---

## Percobaan 3: Toggle LED dengan Tombol (State Management)

### Prinsip Kerja:
- Setiap kali tombol ditekan, LED berubah status (ON↔OFF)
- Menggunakan variabel `state` untuk menyimpan kondisi LED
- Operasi XOR (`^=`) untuk toggle state
- Delay sederhana untuk debouncing (menghindari pembacaan ganda)

### Konsep Penting:
- **State variable**: Menyimpan kondisi sistem
- **XOR toggle**: `state ^= 1` membalik nilai 0↔1
- **Debouncing**: Delay untuk mengatasi bouncing mekanis tombol
- **Volatile**: Mencegah compiler mengoptimasi loop delay

---

## Percobaan 4: LED Berkedip (Blinking)

### Prinsip Kerja:
- Semua pin PORTD dikonfigurasi sebagai OUTPUT
- LED menyala dan mati bergantian dengan delay
- Menggunakan fungsi delay_loop() untuk timing

### Konsep Penting:
- **Fungsi delay**: Membuat jeda waktu dengan loop kosong
- **0xFF dan 0x00**: Notasi hexadecimal (11111111 dan 00000000 binary)
- **Timing control**: Mengatur kecepatan blinking dengan delay

---

## Percobaan 5: Counter Binary dengan Tombol (Simple Counter)

### Prinsip Kerja:
- Tombol pada PC0, LED pada PORTD (8 LED untuk tampilan binary)
- Setiap kali tombol ditekan, counter bertambah 1
- Nilai counter ditampilkan dalam bentuk binary pada LED
- Menggunakan delay untuk debouncing

### Konsep Penting:
- **Binary counter**: Menampilkan angka dalam format binary
- **Increment operator** `++`: Menambah nilai variabel
- **8-bit display**: PORTD menampilkan nilai 0-255 dalam binary
- **Debouncing sederhana**: Delay setelah deteksi tombol

### Kelemahan:
- Jika tombol ditekan lama, counter akan terus bertambah (tidak ada deteksi release)

---

## Percobaan 6: Counter Binary dengan Debouncing Lengkap (Improved Counter)

### Prinsip Kerja:
- Perbaikan dari Percobaan 5
- Implementasi debouncing yang lebih baik dengan 3 tahap:
  1. Deteksi tombol ditekan pertama kali
  2. Delay pendek untuk debouncing
  3. Verifikasi tombol masih ditekan
  4. Tunggu sampai tombol dilepas sebelum menerima input berikutnya

### Konsep Penting:
- **Double-check debouncing**: Cek dua kali untuk memastikan tombol benar-benar ditekan
- **Wait for release**: `while (!(PINC & (1 << PC0)))` menunggu tombol dilepas
- **One press = one count**: Mencegah multiple counting dari satu kali tekan

### Keunggulan:
- Lebih akurat, satu kali tekan = satu kali count
- Mengatasi bouncing mekanis tombol dengan baik
- Tidak akan count berulang jika tombol ditahan

---

## Konsep Teknis Umum

### Register AVR yang Digunakan:
1. **DDRx (Data Direction Register)**: Mengatur pin sebagai INPUT (0) atau OUTPUT (1)
2. **PORTx**: Menulis data ke pin OUTPUT atau mengaktifkan pull-up pada INPUT
3. **PINx**: Membaca status pin INPUT

### Bit Manipulation:
- `(1 << n)`: Membuat mask dengan bit ke-n bernilai 1
- `|=`: Set bit menjadi 1 (OR)
- `&= ~`: Clear bit menjadi 0 (AND NOT)
- `^=`: Toggle bit (XOR)

### Pull-up Resistor:
- Resistor internal yang membuat pin INPUT default HIGH
- Diaktifkan dengan: `PORTx |= (1 << pin)` saat pin adalah INPUT
- Tombol menghubungkan pin ke ground (LOW) saat ditekan

### Debouncing:
- Teknik untuk mengatasi bouncing mekanis pada tombol
- Bouncing: Sinyal tidak stabil saat tombol ditekan/dilepas
- Solusi: Delay atau double-check setelah deteksi perubahan

---

## Progression Pembelajaran:

1. **Percobaan 1**: Output dasar
2. **Percobaan 2**: Input-output sederhana
3. **Percobaan 3**: State management dan toggle
4. **Percobaan 4**: Timing dan delay
5. **Percobaan 5**: Counter dan binary display
6. **Percobaan 6**: Debouncing yang proper

Setiap percobaan membangun konsep dari percobaan sebelumnya, membentuk fondasi pemrograman embedded systems yang solid.
