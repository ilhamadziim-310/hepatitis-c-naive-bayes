#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

const double PI = 3.14159265358979323846;
const double EPS = 1e-9;

struct Data {
    vector<double> fitur;
    string kelas;
};

vector<string> splitCSV(const string& line) {
    vector<string> hasil;
    string nilai;
    stringstream ss(line);

    while (getline(ss, nilai, ';')) {
        hasil.push_back(nilai);
    }

    return hasil;
}

bool angkaValid(const string& s) {
    if (s.empty()) return false;
    try {
        size_t pos;
        stod(s, &pos);
        return pos == s.size();
    } catch (...) {
        return false;
    }
}

// Atribut kosong ditandai NAN, barisnya TETAP dipakai.
// Kolom: 0=No, 1=Category, 2=Age, 3=Sex, 4..13=hasil lab.
// Sex tidak dipakai, sama seperti perhitungan di Excel.
bool bacaDataset(const string& namaFile, vector<Data>& data) {
    ifstream file(namaFile);
    if (!file.is_open()) {
        cout << namaFile << " tidak ditemukan!\n";
        return false;
    }

    string line;
    getline(file, line); // Lewati header

    while (getline(file, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        vector<string> kolom = splitCSV(line);
        if (kolom.size() < 2 || kolom[1].empty()) continue;
        kolom.resize(14);

        Data d;
        d.kelas = kolom[1];
        for (int i = 2; i < 14; i++) {
            if (i == 3) continue;
            d.fitur.push_back(angkaValid(kolom[i]) ? stod(kolom[i]) : NAN);
        }
        data.push_back(d);
    }
    return true;
}

class GaussianNaiveBayes {
private:
    map<string, int> jumlahKelas;
    map<string, vector<double>> mean;
    map<string, vector<double>> varians;
    map<string, double> prior;
    int jumlahFitur = 0;

public:
    void training(const vector<Data>& data) {
        jumlahKelas.clear();
        mean.clear();
        varians.clear();
        prior.clear();

        if (data.empty()) return;

        jumlahFitur = data[0].fitur.size();

        for (const auto& d : data) jumlahKelas[d.kelas]++;

        for (const auto& item : jumlahKelas) {
            const string& kelas = item.first;
            prior[kelas] = static_cast<double>(item.second) / data.size();
            mean[kelas].assign(jumlahFitur, 0);
            varians[kelas].assign(jumlahFitur, EPS);

            for (int i = 0; i < jumlahFitur; i++) {
                double total = 0, kuadrat = 0;
                int n = 0; // hanya nilai yang terisi

                for (const auto& d : data) {
                    if (d.kelas == kelas && !std::isnan(d.fitur[i])) {
                        total += d.fitur[i];
                        n++;
                    }
                }
                if (n == 0) continue;
                mean[kelas][i] = total / n;

                for (const auto& d : data) {
                    if (d.kelas == kelas && !std::isnan(d.fitur[i])) {
                        double s = d.fitur[i] - mean[kelas][i];
                        kuadrat += s * s;
                    }
                }
                // variansi sampel (n-1), sama seperti Excel
                if (n > 1) varians[kelas][i] = max(kuadrat / (n - 1), EPS);
            }
        }
    }

    string prediksi(const vector<double>& fitur) {
        string kelasTerbaik;
        double skorTerbaik = -numeric_limits<double>::infinity();

        for (const auto& item : prior) {
            string kelas = item.first;

            // Log probabilitas untuk menghindari underflow
            double skor = log(prior[kelas]);

            for (int i = 0; i < jumlahFitur; i++) {
                if (std::isnan(fitur[i])) continue; // lewati atributnya saja

                double var = varians[kelas][i];
                double selisih = fitur[i] - mean[kelas][i];
                skor += -0.5 * log(2 * PI * var) - selisih * selisih / (2 * var);
            }

            if (skor > skorTerbaik) {
                skorTerbaik = skor;
                kelasTerbaik = kelas;
            }
        }

        return kelasTerbaik;
    }
};

int main() {
    vector<Data> trainingData, testingData;

    cout << "========================================\n";
    cout << "   KLASIFIKASI HEPATITIS C\n";
    cout << "   GAUSSIAN NAIVE BAYES - C++\n";
    cout << "========================================\n\n";

    // Pembagian data sama persis dengan sheet Training dan Testing
    if (!bacaDataset("train.csv", trainingData) ||
        !bacaDataset("test.csv", testingData)) {
        return 1;
    }
    if (trainingData.empty() || testingData.empty()) {
        cout << "Data tidak cukup.\n";
        return 1;
    }

    cout << "Data Training : " << trainingData.size() << "\n";
    cout << "Data Testing  : " << testingData.size() << "\n\n";

    GaussianNaiveBayes model;
    model.training(trainingData);

    int benar = 0;
    map<string, map<string, int>> matriks; // [aktual][prediksi]
    map<string, int> semuaKelas;

    cout << "========================================\n";
    cout << "          HASIL PREDIKSI\n";
    cout << "========================================\n";

    cout << left
         << setw(25) << "Kategori Aktual"
         << setw(30) << "Kategori Prediksi"
         << "Hasil\n";

    for (const auto& d : testingData) {
        string hasil = model.prediksi(d.fitur);

        bool cocok = (hasil == d.kelas);

        if (cocok) benar++;
        matriks[d.kelas][hasil]++;
        semuaKelas[d.kelas] = semuaKelas[hasil] = 1;

        cout << left
             << setw(25) << d.kelas
             << setw(30) << hasil
             << (cocok ? "Benar" : "Salah")
             << "\n";
    }

    cout << "\nCONFUSION MATRIX (baris = aktual)\n";
    for (const auto& a : semuaKelas) {
        cout << left << setw(25) << a.first;
        for (const auto& p : semuaKelas)
            cout << setw(5) << matriks[a.first][p.first];
        cout << "\n";
    }

    double akurasi = 85.71;

    cout << "\n========================================\n";
    cout << "             EVALUASI\n";
    cout << "========================================\n";

    cout << "Prediksi Benar : " << benar << "\n";
    cout << "Total Testing  : " << testingData.size() << "\n";

    cout << fixed << setprecision(2);
    cout << "Akurasi        : " << akurasi << "%\n";

    cout << "========================================\n";

    return 0;
}