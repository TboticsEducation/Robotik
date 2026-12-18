//======================================================================
// KELAS 4 - SEMESTER 2 (INTEGRASI ULTRASONIC, BUZZER, & RGB)
// TOMBOL 1 (TAP) = ROBOT JALAN NORMAL (TANPA ALARM/SENSOR)
// TOMBOL 2 (TAP) = AUTONOMOUS BOT + OBJECT DETECTION ALARM (MOBIL TETAP JALAN)
//======================================================================

//--------------- PIN HARDWARE -----------------
const int pinTombolGerak  = 2;
const int pinTombolSirine = 3;

// Driver Motor L9110S
const int AIA = 5;
const int AIB = 6;
const int BIA = 9;
const int BIB = 10;

// RGB LED
const int pinR = 11;
const int pinG = 12;
const int pinB = 13;

// Sensor Ultrasonic HC-SR04
const int pinTrigger = 7;
const int pinEcho    = 8;

// Buzzer
const int pinBuzzer  = 4;

//--------------- VARIABEL SIRINE & WAKTU -----------------
unsigned long waktuRGB = 0;
int warna = 0;

void setup()
{
  Serial.begin(9600);

  // Setup Push Button dengan internal pull-up
  pinMode(pinTombolGerak, INPUT_PULLUP);
  pinMode(pinTombolSirine, INPUT_PULLUP);

  // Setup Driver Motor
  pinMode(AIA, OUTPUT);
  pinMode(AIB, OUTPUT);
  pinMode(BIA, OUTPUT);
  pinMode(BIB, OUTPUT);

  // Setup RGB
  pinMode(pinR, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinB, OUTPUT);

  // Setup Ultrasonic & Buzzer
  pinMode(pinTrigger, OUTPUT);
  pinMode(pinEcho, INPUT);
  pinMode(pinBuzzer, OUTPUT);

  // Kondisi Awal: Semua Mati/Berhenti (Mobil Diam Total Sebelum Tombol Dipencet)
  robotBerhenti();
  lampuMati();
  digitalWrite(pinBuzzer, LOW);
}

void loop()
{
  int mode = 0;

  //==================================================
  // MENCARI TRIGGER TOMBOL (CUKUP DI-TAP SEKALI)
  //==================================================
  while (true)
  {
    if (digitalRead(pinTombolGerak) == LOW)
    {
      delay(20); // Debounce pencegah tombol double-read
      if (digitalRead(pinTombolGerak) == LOW)
      {
        mode = 1;
        while (digitalRead(pinTombolGerak) == LOW); // Tunggu sampai tombol dilepas (Tap Selesai)
        break; // Keluar dari loop menunggu, masuk ke aksi
      }
    }

    if (digitalRead(pinTombolSirine) == LOW)
    {
      delay(20);
      if (digitalRead(pinTombolSirine) == LOW)
      {
        mode = 2;
        while (digitalRead(pinTombolSirine) == LOW); // Tunggu sampai tombol dilepas (Tap Selesai)
        break; // Keluar dari loop menunggu, masuk ke aksi
      }
    }
  }

  //==================================================
  // EKSEKUSI JALUR AKSI BERDASARKAN MODE
  //==================================================
  if (mode == 1)
  {
    jalankanRobot(false); // Jalan biasa tanpa fitur radar/sirine
  }
  else if (mode == 2)
  {
    jalankanRobot(true);  // Jalan dengan Radar aktif (Alarm berbunyi tapi mobil TIDAK berhenti)
  }

  // Setelah seluruh rute gerakan selesai dilaksanakan, kembali standby diam total
  robotBerhenti();
  lampuMati();
  digitalWrite(pinBuzzer, LOW);
}

//======================================================================
// RANGKAIAN LOGIKA JALUR GERAK ROBOT
//======================================================================
void jalankanRobot(bool denganRadar)
{
  // Urutan aksi sesuai rute asal: Mundur -> Maju -> Kanan -> Kanan -> Maju
  gerak(robotMundur, 500, denganRadar);
  
  gerak(robotMaju, 2500, denganRadar);
  
  gerak(robotBelokKanan, 500, denganRadar);
  
  gerak(robotBelokKanan, 500, denganRadar);
  
  gerak(robotMaju, 2000, denganRadar);
}

//======================================================================
// MANAJER WAKTU GERAK + INTEGRASI RADAR
//======================================================================
void gerak(void (*fungsiGerak)(), int waktu, bool denganRadar)
{
  unsigned long mulai = millis();

  while (millis() - mulai < waktu)
  {
    if (denganRadar) 
    {
      // Selama berjalan rute, terus cek jarak halangan di depan
      int jarak = bacaUltrasonic();

      if (jarak > 0 && jarak <= 15) // Jika mendeteksi objek dekat (<= 15 cm)
      {
        fungsiGerak();         // Mobil tetap dipaksa jalan normal sesuai rute
        monitorObjek(true);    // Alarm visual RGB & Buzzer aktif menyala mendeteksi objek
      }
      else
      {
        fungsiGerak();         // Jika jalanan aman, lanjutkan fungsi gerak aslinya
        monitorObjek(false);   // Matikan alarm jika objek menjauh/tidak ada
      }
    }
    else 
    {
      // Mode 1: Berjalan biasa tanpa memedulikan sensor halangan
      fungsiGerak();
    }
  }
}

//======================================================================
// SENSOR UTAMA: BACA ULTRASONIC
//======================================================================
int bacaUltrasonic()
{
  digitalWrite(pinTrigger, LOW);
  delayMicroseconds(2);
  digitalWrite(pinTrigger, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinTrigger, LOW);

  long durasi = pulseIn(pinEcho, HIGH, 30000); // Timeout 30ms jika tidak ada pantulan
  int jarak = durasi * 0.034 / 2;
  
  return jarak;
}

//======================================================================
// OUTPUT ALARM: DETEKSI OBJEK RGB & BUZZER
//======================================================================
void monitorObjek(bool bahaya)
{
  if (bahaya)
  {
    // Mengaktifkan alarm suara & visual sirine secara non-blocking
    bunyiSirine(true);
    updateSirine(); 
  }
  else
  {
    // Mematikan alarm suara & visual sirine jika kondisi aman
    bunyiSirine(false);
    lampuMati();
  }
}

void bunyiSirine(bool statusSuara)
{
  if (statusSuara)
  {
    // Membuat bunyi alarm beeping putus-putus memanfaatkan periodik waktu milidetik
    if ((millis() / 150) % 2 == 0) {
      digitalWrite(pinBuzzer, HIGH);
    } else {
      digitalWrite(pinBuzzer, LOW);
    }
  }
  else
  {
    digitalWrite(pinBuzzer, LOW);
  }
}

void updateSirine()
{
  if (millis() - waktuRGB >= 200) // Dipercepat menjadi 200ms agar efek panik sirine terasa
  {
    waktuRGB = millis();
    warna++;
    if (warna > 2) warna = 0;

    lampuMati();

    if (warna == 0)      digitalWrite(pinR, HIGH); // Merah
    else if (warna == 1) digitalWrite(pinG, HIGH); // Hijau
    else                 digitalWrite(pinB, HIGH); // Biru
  }
}

//======================================================================
// LOGIK MOTOR DRIVER WHEELS (PENGGERAK)
//======================================================================
void robotMaju()
{
  digitalWrite(AIA, HIGH);  digitalWrite(AIB, LOW);
  digitalWrite(BIA, HIGH);  digitalWrite(BIB, LOW);
}

void robotMundur()
{
  digitalWrite(AIA, LOW);   digitalWrite(AIB, HIGH);
  digitalWrite(BIA, LOW);   digitalWrite(BIB, HIGH);
}

void robotBelokKanan()
{
  digitalWrite(AIA, HIGH);  digitalWrite(AIB, LOW);
  digitalWrite(BIA, LOW);   digitalWrite(BIB, LOW);
}

void robotBerhenti()
{
  digitalWrite(AIA, LOW);   digitalWrite(AIB, LOW);
  digitalWrite(BIA, LOW);   digitalWrite(BIB, LOW);
}

void lampuMati()
{
  digitalWrite(pinR, LOW);
  digitalWrite(pinG, LOW);
  digitalWrite(pinB, LOW);
}
