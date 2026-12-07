# Sistem Rekomendasi Tanaman Berbasis Edge AI dan Sistem Pakar untuk Smart Agriculture

Tugas Besar Kecerdasan Buatan

## Anggota Kelompok

| Nama | Peran | GitHub | Branch | Bagian |
|---|---|---|---|---|
| Sydney | Manager | [@priscillauren](https://github.com/priscillauren) | `main` | README, perangkat ESP32 (Wokwi), integrasi, review dan merge PR |
| Irva | Dev1 | [@irvashellaurbach-png](https://github.com/irvashellaurbach-png) | `dev1` | Studi literatur, dataset, EDA dan preprocessing |
| Zasq | Dev2 | [@zasq-zehan](https://github.com/zasq-zehan) | `dev2` | Eksperimen dan perbandingan algoritma |

## Introduction
Proyek ini membangun alat berbasis **Edge AI** yang merekomendasikan tanaman yang cocok ditanam berdasarkan kondisi lahan: kandungan nitrogen (N), fosfor (P), kalium (K), suhu, kelembapan, pH, dan curah hujan. Model AI berjalan langsung di mikrokontroler ESP32 tanpa server maupun internet, dan hasilnya ditampilkan di LCD. Sistem pakar (aturan berbasis rentang nilai tiap tanaman) tersedia sebagai model pelengkap.

**Problem statement:** Petani sering kesulitan menentukan tanaman yang sesuai dengan kondisi lahannya. Proyek ini menyelesaikan masalah klasifikasi multi-kelas: memprediksi 1 dari 22 jenis tanaman dari 7 parameter lahan dan iklim, dengan model yang cukup ringan dan cepat untuk dijalankan di perangkat dengan memori terbatas.

**Tujuan:**
1. Membandingkan beberapa algoritma AI pada dataset yang relevan berdasarkan beberapa parameter.
2. Memilih algoritma yang paling sesuai untuk perangkat edge.
3. Mengintegrasikan algoritma terpilih ke dalam sistem (ESP32) dan mendemonstrasikannya.

## Struktur Folder
```
tubes-crop-recommendation/
├── data/        dataset dan hasil preprocessing
├── notebooks/   notebook Google Colab (EDA, preprocessing, perbandingan algoritma)
├── models/      model terbaik
├── src/         program ESP32 dan model (ESP32_CropRecommender/)
└── docs/        hasil perbandingan, profil tanaman, ringkasan jurnal, screenshot
```

## Dataset
- **Sumber:** Crop Recommendation Dataset (Kaggle, Atharva Ingle)
- **Isi:** 2.200 data, 22 jenis tanaman (masing-masing 100 data), 7 fitur: N, P, K, temperature, humidity, ph, rainfall
- **Catatan:** menurut deskripsi Kaggle, dataset dibangun dari gabungan data curah hujan, iklim, dan pupuk untuk India, bukan hasil pengukuran sensor oleh kelompok.

**Preprocessing** (notebook `notebooks/01_eda_preprocessing_dev1.ipynb`):
- Pengecekan missing value, duplikat, keseimbangan kelas, dan outlier (aturan IQR 1,5x, hanya dilaporkan)
- Duplikat dibuang, missing value (jika ada) diisi median
- Label di-encode dengan `LabelEncoder`
- Pembagian data latih/uji 80/20 secara stratified, `random_state=42`
- `StandardScaler` hanya di-fit pada data latih untuk menghindari data leakage
- Hasil disimpan di `data/processed/` dan grafik EDA di `docs/eda/`

## Studi Literatur
Lima jurnal yang relevan dengan rekomendasi tanaman berbasis ML dan sistem pakar. Ringkasan lengkap ada di `docs/ringkasan-jurnal.md`.

| No | Jurnal | Algoritma | Hasil |
|---|---|---|---|
| 1 | Dey, Ferdous & Ahmed (2024), Heliyon | SVM, XGBoost, Random Forest, KNN, Decision Tree | XGBoost terbaik, presisi 99,09% (tanaman pertanian), 99,3% (hortikultura), 98,51% (gabungan) |
| 2 | Mancer, Terrissa & Ayad (2025), CEUR-WS Vol-3992 | MLP, SVM, DT, RF, KNN, Naive Bayes, Stacking, Bagging, XGBoost, LightGBM | Bagging terbaik setelah tuning, akurasi 99,77%; Naive Bayes 99,31% |
| 3 | Apat, Mishra, Raju & Padhy (2023), JSIR | Keluarga klasifikasi, regresi, dan boosting + SMOTE | CatBoost akurasi tertinggi 99,51%; Gaussian Naive Bayes unggul di ROC dan MCC |
| 4 | Prity et al. (2024), Human-Centric Intelligent Systems | LR, SVM, KNN, DT, RF, Bagging, AdaBoost, Gradient Boosting, Extra Trees | Random Forest terbaik, akurasi 99,31% |
| 5 | Muhasan (2026), JIMATEK | Sistem pakar rule-based (forward chaining) + IoT ESP32 | Kecocokan aturan 100% pada tiga kondisi tanah uji |

**Kaitan dengan proyek ini:**
- Jurnal 2 dan 4 membandingkan banyak algoritma pada dataset Kaggle yang sama, seperti eksperimen kami. Pada jurnal 2, Naive Bayes mencapai 99,31%, sejalan dengan hasil kami.
- Jurnal 3 mendukung pemilihan Naive Bayes karena unggul di metrik ROC dan MCC.
- Jurnal 5 mendukung pendekatan sistem pakar dan implementasi di ESP32.
- Jurnal 1 menjadi acuan perbandingan model klasik dengan XGBoost.

## Perbandingan Algoritma
Sembilan algoritma diuji pada dataset yang sama dengan pembagian data 80/20 dan validasi silang (CV). Data lengkap ada di [`docs/hasil_perbandingan.csv`](docs/hasil_perbandingan.csv). Diurutkan berdasarkan skor edge.

| Algoritma | Accuracy | Precision | Recall | F1 | CV (mean ± std) | Latensi (ms) | Ukuran Model (KB) | Skor Edge |
|---|---|---|---|---|---|---|---|---|
| **Naive Bayes** | 99,55% | 99,59% | 99,55% | 99,54% | 99,49% ± 0,47 | 1,15 | 3,45 | **0,890** |
| Sistem Pakar | 98,86% | 98,92% | 98,86% | 98,86% | 99,09% ± 0,58 | 0,06 | 5,38 | 0,731 |
| Extra Trees | 99,55% | 99,57% | 99,55% | 99,55% | 99,15% ± 0,64 | 7,32 | 15.315 | 0,625 |
| Random Forest | 99,55% | 99,57% | 99,55% | 99,55% | 99,49% ± 0,47 | 14,26 | 7.095 | 0,618 |
| SVM | 98,86% | 98,97% | 98,86% | 98,86% | 98,24% ± 0,93 | 0,93 | 135,38 | 0,556 |
| Logistic Regression | 98,41% | 98,52% | 98,41% | 98,41% | 98,18% ± 0,80 | 0,83 | 3,03 | 0,479 |
| Gradient Boosting | 98,86% | 98,97% | 98,86% | 98,87% | 99,09% ± 0,38 | 2,04 | 2.790 | 0,460 |
| Decision Tree | 98,18% | 98,30% | 98,18% | 98,17% | 98,64% ± 0,77 | 0,26 | 16,51 | 0,395 |
| k-NN | 97,95% | 98,03% | 97,95% | 97,94% | 96,82% ± 1,30 | 4,68 | 134,72 | 0,152 |

Latensi diukur di Google Colab, bukan di ESP32. Skor edge adalah skor gabungan dari notebook eksperimen yang mempertimbangkan kinerja model dan
