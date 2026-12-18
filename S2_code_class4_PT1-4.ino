//==================================================
// KELAS 4
// SENSOR ULTRASONIC + RGB + BUZZER
//==================================================

//--------------- PIN -----------------
const int trigPin = 2;
const int echoPin = 3;

const int pinR = 11;
const int pinG = 12;
const int pinB = 13;

const int buzzer = 8;

//-------------------------------------

long durasi;
int jarak;

// Menyimpan zona sebelumnya
// 0 = Tidak ada objek
// 1 = 20 cm
// 2 = 15 cm
// 3 = 10 cm
int zonaSebelumnya = 0;

//==================================================

void setup()
{
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(pinR, OUTPUT);
  pinMode(pinG, OUTPUT);
  pinMode(pinB, OUTPUT);

  pinMode(buzzer, OUTPUT);

  Serial.begin(9600);

  lampuMati();
}

//==================================================

void loop()
{
  jarak = bacaJarak();

  Serial.print("Jarak : ");
  Serial.print(jarak);
  Serial.println(" cm");

  //==========================
  // Zona Merah (<=10 cm)
  //==========================

  if (jarak <= 5)
  {
    merah();

    if (zonaSebelumnya != 3)
    {
      bunyi(3);
      zonaSebelumnya = 3;
    }
  }

  //==========================
  // Zona Biru (<=15 cm)
  //==========================

  else if (jarak <= 15)
  {
    biru();

    if (zonaSebelumnya != 2)
    {
      bunyi(2);
      zonaSebelumnya = 2;
    }
  }

  //==========================
  // Zona Hijau (<=20 cm)
  //==========================

  else if (jarak <= 30)
  {
    hijau();

    if (zonaSebelumnya != 1)
    {
      bunyi(1);
      zonaSebelumnya = 1;
    }
  }

  //==========================
  // Tidak ada objek
  //==========================

  else
  {
    lampuMati();
    zonaSebelumnya = 0;
  }

  delay(100);
}

//==================================================
// Membaca Ultrasonic
//==================================================

int bacaJarak()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  durasi = pulseIn(echoPin, HIGH);

  return durasi * 0.034 / 2;
}

//==================================================
// RGB
//==================================================

void merah()
{
  digitalWrite(pinR, HIGH);
  digitalWrite(pinG, LOW);
  digitalWrite(pinB, LOW);
}

void hijau()
{
  digitalWrite(pinR, LOW);
  digitalWrite(pinG, HIGH);
  digitalWrite(pinB, LOW);
}

void biru()
{
  digitalWrite(pinR, LOW);
  digitalWrite(pinG, LOW);
  digitalWrite(pinB, HIGH);
}

void lampuMati()
{
  digitalWrite(pinR, LOW);
  digitalWrite(pinG, LOW);
  digitalWrite(pinB, LOW);
}

//==================================================
// Buzzer
//==================================================

void bunyi(int jumlah)
{
  for (int i = 0; i < jumlah; i++)
  {
    digitalWrite(buzzer, HIGH);
    delay(150);

    digitalWrite(buzzer, LOW);
    delay(150);
  }
}

//==================================================
