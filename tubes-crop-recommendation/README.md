# Sistem Rekomendasi Tanaman Berbasis AI dan Sistem Pakar untuk Smart Agriculture

Tugas Besar Kecerdasan Buatan.

## Anggota Kelompok
| Nama | Peran | Branch |
|---|---|---|
| Sydney | Manager | main |
| Irva | Dev1 | dev1 |
| Zasq | Dev2 | dev2 |

## Introduction
Proyek ini membangun alat berbasis Edge AI yang merekomendasikan tanaman yang sesuai berdasarkan kondisi lahan (N, P, K, suhu, kelembapan, pH, dan curah hujan). Model AI memprediksi jenis tanaman, lalu sistem pakar (aturan if-then) memberikan saran perawatan. Seluruh proses berjalan di perangkat (ESP32) tanpa server.

**Problem statement:** [isi rumusan masalah]

## Struktur Folder
```
tubes-crop-recommendation/
├── data/        dataset Crop Recommendation
├── notebooks/   eksperimen perbandingan algoritma (Google Colab)
├── models/      model terbaik
├── src/         program ESP32 dan sistem pakar
└── docs/        ringkasan jurnal, laporan, screenshot
```

## Dataset
- Sumber: Crop Recommendation Dataset (Kaggle)
- 2200 data, 7 fitur (N, P, K, temperature, humidity, ph, rainfall), 22 kelas tanaman

## Studi Literatur
Ringkasan minimal 5 jurnal ada di `docs/`.

| No | Jurnal | Algoritma | Hasil |
|---|---|---|---|
| 1 | [...] | [...] | [...] |

## Perbandingan Algoritma
| Algoritma | Accuracy | Precision | Recall | F1 | Waktu Inferensi | Ukuran Model |
|---|---|---|---|---|---|---|
| [...] | | | | | | |

**Algoritma terpilih:** [nama algoritma]
**Alasan:** [berdasarkan tabel: akurasi, kecepatan, ukuran model, kelayakan di ESP32]

## Sistem Pakar
Contoh aturan:
- Jika pH < 5,5, maka sarankan pengapuran.
- [aturan lain]

## Requirements
- Python 3, scikit-learn, pandas, numpy
- Google Colab
- ESP32 (atau simulator Wokwi), DHT22, LCD I2C

## How to Use
1. Buka notebook di `notebooks/` menggunakan Google Colab.
2. Upload dataset dari `data/`.
3. Jalankan semua sel (Runtime, Run all).

## Running (Edge AI)
Link simulasi Wokwi: [link]
Program ESP32 ada di `src/`.

## Hasil dan Demo
[screenshot dan link video demo]

## Kebijakan Penggunaan AI
Penggunaan Generative AI dalam proyek ini: [jelaskan sesuai ketentuan dosen, Level 4: AI-Generated Content with Human Review & Citation].

## Referensi
1. [jurnal 1]
