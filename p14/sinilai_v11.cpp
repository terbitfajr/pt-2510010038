#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

const int MAKS = 50;
const string BERKAS = "sinilai.txt";

const double BOBOT_KEHADIRAN = 0.10;
const double BOBOT_MINGGUAN = 0.45;
const double BOBOT_UTS = 0.25;
const double BOBOT_UAS = 0.20;

// Struktur data mahasiswa
struct Mahasiswa {
    string nama;
    string npm;
    double nilai_akhir;
    string huruf;
};

// Prototipe fungsi
int bacaJumlah(int sisa);
string bacaNama();
double bacaKomponen(string label);

void bacaData(
    string& nama, string& npm,
    double& kehadiran, double& mingguan,
    double& uts, double& uas
);

double hitungNilaiAkhir(
    double kehadiran, double mingguan,
    double uts, double uas
);

string hurufMutu(double nilai_akhir);

void perbaruiPenghitung(
    char awal, int& a, int& b, int& c, int& d, int& e
);

void cetakSebaran(int a, int b, int c, int d, int e);

Mahasiswa bacaMahasiswa();
void cetakBaris(Mahasiswa m);

double rerataKelas(const Mahasiswa daftar[], int jumlah);
int hitungLulus(const Mahasiswa daftar[], int jumlah);

int indeksTertinggi(
    const Mahasiswa daftar[], int mulai, int jumlah
);

void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b);
void urutkanMenurun(Mahasiswa daftar[], int jumlah);

void cetakPeringkat(const Mahasiswa daftar[], int jumlah);

void hitungSebaran(
    const Mahasiswa daftar[], int jumlah,
    int& a, int& b, int& c, int& d, int& e
);

// Fungsi untuk berkas
int muatDaftar(Mahasiswa daftar[], string nama_berkas);

bool simpanDaftar(
    const Mahasiswa daftar[], int jumlah, string nama_berkas
);

// Fungsi utama
int main() {
    cout << "=== SiNilai v1.1 ===\n";

    Mahasiswa daftar[MAKS];

    int jumlah_mahasiswa = muatDaftar(daftar, BERKAS);

    if (jumlah_mahasiswa > 0) {
        cout << "Dimuat " << jumlah_mahasiswa
             << " mahasiswa dari " << BERKAS << ".\n";
    } else {
        cout << BERKAS
             << " belum ada; mulai dari daftar kosong.\n";
    }

    int tambahan = bacaJumlah(MAKS - jumlah_mahasiswa);

    cout << fixed << setprecision(2);

    for (int i = 0; i < tambahan; i++) {
        cout << "\n--- Mahasiswa ke-" << i + 1
             << " dari " << tambahan << " ---\n";

        daftar[jumlah_mahasiswa] = bacaMahasiswa();

        cetakBaris(daftar[jumlah_mahasiswa]);

        jumlah_mahasiswa++;
    }

    if (jumlah_mahasiswa == 0) {
        cout << "Belum ada data mahasiswa.\n";
        return 0;
    }

    // Mengurutkan nilai dari tertinggi ke terendah
    urutkanMenurun(daftar, jumlah_mahasiswa);

    // Menampilkan peringkat
    cetakPeringkat(daftar, jumlah_mahasiswa);

    // Menghitung jumlah mahasiswa yang lulus
    int jumlah_lulus = hitungLulus(daftar, jumlah_mahasiswa);

    // Penghitung huruf mutu
    int jumlah_a = 0;
    int jumlah_b = 0;
    int jumlah_c = 0;
    int jumlah_d = 0;
    int jumlah_e = 0;

    hitungSebaran(
        daftar, jumlah_mahasiswa,
        jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e
    );

    // Laporan kelas
    cout << "\n=== Laporan Kelas ===\n";

    cout << "Jumlah mahasiswa : " << jumlah_mahasiswa << "\n";
    cout << "Lulus            : " << jumlah_lulus << "\n";
    cout << "Belum lulus      : "
         << jumlah_mahasiswa - jumlah_lulus << "\n";

    cout << "Rata-rata kelas  : "
         << rerataKelas(daftar, jumlah_mahasiswa) << "\n";

    cout << "Tertinggi        : " << daftar[0].nama
         << " (" << daftar[0].nilai_akhir << ")\n";

    cetakSebaran(
        jumlah_a, jumlah_b, jumlah_c, jumlah_d, jumlah_e
    );

    // Menyimpan data ke berkas
    if (simpanDaftar(daftar, jumlah_mahasiswa, BERKAS)) {
        cout << "\nTersimpan " << jumlah_mahasiswa
             << " mahasiswa ke " << BERKAS << ".\n";
    } else {
        cout << "\nGagal menyimpan ke " << BERKAS << ".\n";
    }

    return 0;
}

// ==================================================
// FUNGSI BACA JUMLAH MAHASISWA
// TODO 3
// ==================================================

int bacaJumlah(int sisa) {
    int jumlah = 0;

    cout << "Tambah mahasiswa (0 sampai " << sisa << "): ";
    cin >> jumlah;

    while (cin.fail() || jumlah < 0 || jumlah > sisa) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus bilangan bulat 0 sampai " << sisa
             << ". Coba lagi: ";

        cin >> jumlah;
    }

    cin.ignore(1000, '\n');

    return jumlah;
}

// ==================================================
// FUNGSI BACA NAMA
// ==================================================

string bacaNama() {
    string nama;
    bool sah = false;

    do {
        cout << "Nama      : ";
        getline(cin, nama);

        int panjang = nama.length();
        bool ada_huruf = false;
        bool ada_angka = false;

        for (int k = 0; k < panjang; k++) {
            if (nama[k] != ' ') {
                ada_huruf = true;
            }

            if (isdigit(static_cast<unsigned char>(nama[k]))) {
                ada_angka = true;
            }
        }

        if (!ada_huruf) {
            cout << "Nama tidak boleh kosong.\n";
        } else if (ada_angka) {
            cout << "Nama tidak boleh mengandung angka.\n";
        } else {
            sah = true;
        }

    } while (!sah);

    int panjang = nama.length();
    bool awal_kata = true;

    for (int k = 0; k < panjang; k++) {
        if (nama[k] == ' ') {
            awal_kata = true;
        } else if (awal_kata) {
            nama[k] = static_cast<char>(
                toupper(static_cast<unsigned char>(nama[k]))
            );
            awal_kata = false;
        } else {
            nama[k] = static_cast<char>(
                tolower(static_cast<unsigned char>(nama[k]))
            );
        }
    }

    return nama;
}

// ==================================================
// FUNGSI BACA KOMPONEN NILAI
// ==================================================

double bacaKomponen(string label) {
    double nilai = 0;

    cout << label << ": ";
    cin >> nilai;

    while (cin.fail() || nilai < 0 || nilai > 100) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Harus angka 0 sampai 100. "
             << label << ": ";

        cin >> nilai;
    }

    return nilai;
}

// ==================================================
// FUNGSI BACA DATA MAHASISWA
// ==================================================

void bacaData(
    string& nama, string& npm,
    double& kehadiran, double& mingguan,
    double& uts, double& uas
) {
    nama = bacaNama();

    cout << "NPM       : ";
    getline(cin, npm);

    kehadiran = bacaKomponen("Kehadiran ");
    mingguan = bacaKomponen("Mingguan  ");
    uts = bacaKomponen("UTS       ");
    uas = bacaKomponen("UAS       ");

    cin.ignore(1000, '\n');
}

// ==================================================
// FUNGSI HITUNG NILAI AKHIR
// ==================================================

double hitungNilaiAkhir(
    double kehadiran, double mingguan,
    double uts, double uas
) {
    return kehadiran * BOBOT_KEHADIRAN
         + mingguan * BOBOT_MINGGUAN
         + uts * BOBOT_UTS
         + uas * BOBOT_UAS;
}

// ==================================================
// FUNGSI MENENTUKAN HURUF MUTU
// ==================================================

string hurufMutu(double nilai_akhir) {
    if (nilai_akhir >= 80) {
        return "A";
    } else if (nilai_akhir >= 75) {
        return "B+";
    } else if (nilai_akhir >= 70) {
        return "B";
    } else if (nilai_akhir >= 65) {
        return "C+";
    } else if (nilai_akhir >= 60) {
        return "C";
    } else if (nilai_akhir >= 40) {
        return "D";
    }

    return "E";
}

// ==================================================
// FUNGSI MEMPERBARUI PENGHITUNG HURUF MUTU
// ==================================================

void perbaruiPenghitung(
    char awal, int& a, int& b, int& c, int& d, int& e
) {
    switch (awal) {
        case 'A':
            a++;
            break;

        case 'B':
            b++;
            break;

        case 'C':
            c++;
            break;

        case 'D':
            d++;
            break;

        default:
            e++;
    }
}

// ==================================================
// FUNGSI MENAMPILKAN SEBARAN HURUF MUTU
// ==================================================

void cetakSebaran(int a, int b, int c, int d, int e) {
    cout << "\nSebaran huruf mutu:\n";

    for (char huruf = 'A'; huruf <= 'E'; huruf++) {
        int banyak = 0;

        if (huruf == 'A') {
            banyak = a;
        } else if (huruf == 'B') {
            banyak = b;
        } else if (huruf == 'C') {
            banyak = c;
        } else if (huruf == 'D') {
            banyak = d;
        } else {
            banyak = e;
        }

        cout << huruf << " | ";

        for (int j = 1; j <= banyak; j++) {
            cout << "#";
        }

        cout << " " << banyak << "\n";
    }
}

// ==================================================
// FUNGSI MEMBACA SATU MAHASISWA
// ==================================================

Mahasiswa bacaMahasiswa() {
    Mahasiswa m = {};

    double kehadiran = 0;
    double mingguan = 0;
    double uts = 0;
    double uas = 0;

    bacaData(
        m.nama, m.npm,
        kehadiran, mingguan, uts, uas
    );

    m.nilai_akhir = hitungNilaiAkhir(
        kehadiran, mingguan, uts, uas
    );

    m.huruf = hurufMutu(m.nilai_akhir);

    return m;
}

// ==================================================
// FUNGSI MENAMPILKAN SATU BARIS DATA
// ==================================================

void cetakBaris(Mahasiswa m) {
    cout << "  " << left << setw(20) << m.nama
         << right << setw(7) << m.nilai_akhir
         << "  " << left << setw(3) << m.huruf;

    if (m.nilai_akhir >= 60) {
        cout << "Lulus\n";
    } else {
        cout << "Belum lulus\n";
    }
}

// ==================================================
// FUNGSI MENGHITUNG RATA-RATA KELAS
// ==================================================

double rerataKelas(const Mahasiswa daftar[], int jumlah) {
    double total = 0;

    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].nilai_akhir;
    }

    return total / jumlah;
}

// ==================================================
// FUNGSI MENGHITUNG JUMLAH MAHASISWA LULUS
// ==================================================

int hitungLulus(const Mahasiswa daftar[], int jumlah) {
    int lulus = 0;

    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >= 60) {
            lulus++;
        }
    }

    return lulus;
}

// ==================================================
// FUNGSI MENCARI NILAI TERTINGGI
// ==================================================

int indeksTertinggi(
    const Mahasiswa daftar[], int mulai, int jumlah
) {
    int tertinggi = mulai;

    for (int i = mulai + 1; i < jumlah; i++) {
        if (daftar[i].nilai_akhir >
            daftar[tertinggi].nilai_akhir) {
            tertinggi = i;
        }
    }

    return tertinggi;
}

// ==================================================
// FUNGSI MENUKAR DATA MAHASISWA
// ==================================================

void tukarMahasiswa(Mahasiswa& a, Mahasiswa& b) {
    Mahasiswa sementara = a;
    a = b;
    b = sementara;
}

// ==================================================
// FUNGSI MENGURUTKAN NILAI MENURUN
// ==================================================

void urutkanMenurun(Mahasiswa daftar[], int jumlah) {
    for (int i = 0; i < jumlah - 1; i++) {
        int t = indeksTertinggi(daftar, i, jumlah);

        if (t != i) {
            tukarMahasiswa(daftar[i], daftar[t]);
        }
    }
}

// ==================================================
// FUNGSI MENAMPILKAN PERINGKAT KELAS
// ==================================================

void cetakPeringkat(const Mahasiswa daftar[], int jumlah) {
    cout << "\n=== Peringkat Kelas ===\n";

    for (int i = 0; i < jumlah; i++) {
        cout << right << setw(2) << i + 1
             << ". " << daftar[i].npm
             << "  " << left << setw(20) << daftar[i].nama
             << right << setw(7) << daftar[i].nilai_akhir
             << "  " << daftar[i].huruf << "\n";
    }
}

// ==================================================
// FUNGSI MENGHITUNG SEBARAN NILAI
// ==================================================

void hitungSebaran(
    const Mahasiswa daftar[], int jumlah,
    int& a, int& b, int& c, int& d, int& e
) {
    for (int i = 0; i < jumlah; i++) {
        perbaruiPenghitung(
            daftar[i].huruf[0], a, b, c, d, e
        );
    }
}

// ==================================================
// TODO 1: FUNGSI MEMUAT DAFTAR DARI BERKAS
// ==================================================

int muatDaftar(Mahasiswa daftar[], string nama_berkas) {
    ifstream berkas(nama_berkas);

    if (!berkas.is_open()) {
        return 0;
    }

    int jumlah = 0;

    while (
        jumlah < MAKS &&
        berkas >> daftar[jumlah].npm
               >> daftar[jumlah].nilai_akhir
               >> daftar[jumlah].huruf
    ) {
        berkas.ignore(1, ' ');
        getline(berkas, daftar[jumlah].nama);

        jumlah++;
    }

    berkas.close();

    return jumlah;
}

// ==================================================
// TODO 2: FUNGSI MENYIMPAN DAFTAR KE BERKAS
// ==================================================

bool simpanDaftar(
    const Mahasiswa daftar[], int jumlah, string nama_berkas
) {
    ofstream berkas(nama_berkas);

    if (!berkas.is_open()) {
        return false;
    }

    berkas << fixed << setprecision(2);

    for (int i = 0; i < jumlah; i++) {
        berkas << daftar[i].npm << " "
               << daftar[i].nilai_akhir << " "
               << daftar[i].huruf << " "
               << daftar[i].nama << "\n";
    }

    berkas.close();

    return true;
}