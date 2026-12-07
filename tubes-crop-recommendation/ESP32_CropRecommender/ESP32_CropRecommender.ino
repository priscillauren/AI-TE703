/*
 * ESP32 Crop Recommender (Edge AI)
 * Membaca 5 potensiometer (N, P, K, pH, curah hujan) + DHT22/DHT11 (suhu, kelembapan),
 * lalu memprediksi tanaman yang cocok memakai model di model_tanaman.h dan menampilkannya di LCD 16x2 I2C.
 *
 * Library (Arduino IDE: Sketch > Include Library > Manage Libraries):
 *   - DHT sensor library (Adafruit) + Adafruit Unified Sensor
 *   - LiquidCrystal I2C (Frank de Brabander)
 * Board: ESP32 Dev Module. File model_tanaman.h harus berada satu folder dengan sketch ini.
 */
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include "model_tanaman.h"

#if defined(MODEL_NB)
  #define NAMA_MODEL "Naive Bayes"
#elif defined(MODEL_POHON)
  #define NAMA_MODEL "Decision Tree"
#else
  #define NAMA_MODEL "Sistem Pakar"
#endif

#define DHTPIN      4
#define DHTTYPE     DHT22      // ganti ke DHT11 jika memakai DHT11
#define PIN_N       32
#define PIN_P       33
#define PIN_K       34
#define PIN_PH      35
#define PIN_HUJAN   36
#define LCD_ALAMAT  0x27

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(LCD_ALAMAT, 16, 2);

float suhuTerakhir = 27.0f;
float lembapTerakhir = 70.0f;

int bacaAdc(int pin) {
  long total = 0;
  for (int i = 0; i < 16; i++) { total += analogRead(pin); delay(2); }
  return (int)(total / 16);
}

float adcKeNilai(int adc, int idx) {
  return BATAS_MIN[idx] + (adc / 4095.0f) * (BATAS_MAX[idx] - BATAS_MIN[idx]);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0); lcd.print("Rekomendasi");
  lcd.setCursor(0, 1); lcd.print(NAMA_MODEL);
  delay(1500);
  lcd.clear();
}

void loop() {
  float x[JUMLAH_FITUR];
  x[0] = adcKeNilai(bacaAdc(PIN_N), 0);
  x[1] = adcKeNilai(bacaAdc(PIN_P), 1);
  x[2] = adcKeNilai(bacaAdc(PIN_K), 2);

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  if (!isnan(t)) suhuTerakhir = t;
  if (!isnan(h)) lembapTerakhir = h;
  x[3] = suhuTerakhir;
  x[4] = lembapTerakhir;

  x[5] = adcKeNilai(bacaAdc(PIN_PH), 5);
  x[6] = adcKeNilai(bacaAdc(PIN_HUJAN), 6);

  unsigned long mulai = micros();
  int idx = prediksiTanaman(x);
  unsigned long durasi = micros() - mulai;

  char baris1[17];
  char baris2[17];
  snprintf(baris1, sizeof(baris1), "%-16s", NAMA_TANAMAN[idx]);
  snprintf(baris2, sizeof(baris2), "T%.0f H%.0f pH%.1f", x[3], x[4], x[5]);
  lcd.setCursor(0, 0); lcd.print(baris1);
  lcd.setCursor(0, 1); lcd.print("                ");
  lcd.setCursor(0, 1); lcd.print(baris2);

  Serial.printf("N=%.0f P=%.0f K=%.0f T=%.1f H=%.0f pH=%.2f Hujan=%.0f -> %s (%lu us)\n",
                x[0], x[1], x[2], x[3], x[4], x[5], x[6], NAMA_TANAMAN[idx], durasi);
  delay(2000);
}
