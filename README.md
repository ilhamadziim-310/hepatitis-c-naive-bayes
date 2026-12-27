# hepatitis-c-naive-bayes
Implementasi Algoritma Gaussian Naive Bayes untuk Klasifikasi Hepatitis C dengan C++
# Implementasi Algoritma Gaussian Naive Bayes untuk Klasifikasi Hepatitis C

Proyek tugas kelompok **Kelompok 5** — Universitas Pembangunan Nasional "Veteran" Jawa Timur.

## Anggota Kelompok
- Shafa Brahmana Tungga Dewa (25081010341)
- Achmad Hasanuddin Ubbaidilah (25081010098)
- Achmad Gerald Raysa Raffi (25081010331)
- Galeh Khabib Pramana (25081010044)
- Mochamad Ilham Nur Adzim (25081010310)

## Deskripsi Proyek
Program ini mengimplementasikan algoritma **Gaussian Naive Bayes** menggunakan bahasa **C++** untuk mengklasifikasikan penyakit Hepatitis C ke dalam 5 kategori:
1. `0=Blood Donor`
2. `0s=suspect Blood Donor`
3. `1=Hepatitis`
4. `2=Fibrosis`
5. `3=Cirrhosis`

## Pembagian Dataset
Total dataset: **615 data** (rasio 80:20)
- **Data Training (`train.csv`):** 492 data
- **Data Testing (`test.csv`):** 123 data

## Metodologi
- Atribut kosong (*missing value*) ditandai `NAN` dan dilewati saat perhitungan *mean* dan *variance* tanpa menghapus baris data.
- Menggunakan variansi sampel ($n - 1$) agar sesuai dengan perhitungan di Microsoft Excel.
- Menggunakan **log-probabilitas** untuk menghindari *numerical underflow*.

## Cara Menjalankan Program
Pastikan file `train.csv` dan `test.csv` berada di folder yang sama dengan file kode C++ (`main.cpp`), lalu jalankan:

```bash
g++ main.cpp -o naive_bayes
./naive_bayes
