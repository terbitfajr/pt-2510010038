
#include <iostream>
#include <string>
#include <limits>
using namespace std;

const int MAKS_SISWA = 5;

// Deklarasi fungsi
int bacaBulat(string pesan, int min, int max);

void tampilkanSiswa(
    const string nama[],
    const int kas[],
    const int dibayar[],
    int jumlah
);

void catatKas(
    const string nama[],
    const int kas[],
    int dibayar[],
    int jumlah
);

void cetakRekap(
    const string nama[],
    const int kas[],
    const int dibayar[],
    int jumlah
);

int main() {

    string nama[MAKS_SISWA] = {
        "Andi",
        "Budi",
        "Citra",
        "Dina",
        "Eko"
    };

    int kas[MAKS_SISWA] = {
        5000, 5000, 5000, 5000, 5000
    };

    int dibayar[MAKS_SISWA] = {};

    int jumlah_siswa = 5;
    int pilihan = 0;

    do {
        cout << "\n=== Sistem Kas Kelas ===\n";
        cout << "1. Lihat daftar siswa\n";
        cout << "2. Catat pembayaran kas\n";
        cout << "3. Rekap kas kelas\n";
        cout << "0. Selesai\n";

        pilihan = bacaBulat("Pilihan", 0, 3);

        switch (pilihan) {

            case 1:
                tampilkanSiswa(nama, kas, dibayar, jumlah_siswa);
                break;

            case 2:
                catatKas(nama, kas, dibayar, jumlah_siswa);
                break;

            case 3:
                cetakRekap(nama, kas, dibayar, jumlah_siswa);
                break;

            default:
                cout << "Kas kelas ditutup. Terima kasih.\n";
        }

    } while (pilihan != 0);

    return 0;
}

// Fungsi validasi input
int bacaBulat(string pesan, int min, int max) {

    int angka;

    while (true) {

        cout << pesan << ": ";

        if (cin >> angka) {

            if (angka >= min && angka <= max) {
                return angka;
            }

        } else {
            cin.clear();
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Harus bilangan bulat "
             << min << " sampai " << max << ".\n";
    }
}

// Fungsi menampilkan daftar siswa
void tampilkanSiswa(
    const string nama[],
    const int kas[],
    const int dibayar[],
    int jumlah
) {

    cout << "\n--- Daftar Kas Kelas ---\n";

    cout << "No\tNama\t\tTarget\tDibayar\n";

    for (int i = 0; i < jumlah; i++) {

        cout << i + 1 << "\t"
             << nama[i] << "\t\t"
             << kas[i] << "\t"
             << dibayar[i] << endl;
    }
}

// Fungsi mencatat pembayaran
void catatKas(
    const string nama[],
    const int kas[],
    int dibayar[],
    int jumlah
) {

    int pembayaran[MAKS_SISWA] = {};

    tampilkanSiswa(nama, kas, dibayar, jumlah);

    int nomor = bacaBulat(
        "Nomor siswa (0 selesai)", 0, jumlah
    );

    while (nomor != 0) {

        int i = nomor - 1;

        int sisa = kas[i] - dibayar[i] - pembayaran[i];

        if (sisa <= 0) {

            cout << nama[i] << " sudah membayar lunas.\n";

        } else {

            cout << "Nama: " << nama[i] << endl;
            cout << "Sisa pembayaran: Rp" << sisa << endl;

            int banyak = bacaBulat(
                "Jumlah pembayaran", 1, sisa
            );

            pembayaran[i] += banyak;

            cout << "Pembayaran berhasil dicatat.\n";
        }

        nomor = bacaBulat(
            "Nomor siswa (0 selesai)", 0, jumlah
        );
    }

    // Mencetak bukti pembayaran
    int total = 0;

    cout << "\n--- Bukti Pembayaran Kas ---\n";

    for (int i = 0; i < jumlah; i++) {

        if (pembayaran[i] > 0) {

            cout << nama[i] << " "
                 << "Rp" << pembayaran[i] << endl;

            total += pembayaran[i];
        }
    }

    cout << "Total pembayaran: Rp" << total << endl;

    // Memperbarui data pembayaran
    if (total > 0) {

        for (int i = 0; i < jumlah; i++) {

            dibayar[i] += pembayaran[i];
        }
    }
}

// Fungsi rekap pembayaran
void cetakRekap(
    const string nama[],
    const int kas[],
    const int dibayar[],
    int jumlah
) {

    int total_target = 0;
    int total_masuk = 0;
    int sudah_lunas = 0;
    int belum_lunas = 0;

    cout << "\n--- Rekap Kas Kelas ---\n";

    for (int i = 0; i < jumlah; i++) {

        int sisa = kas[i] - dibayar[i];

        cout << nama[i]
             << " | Target: Rp" << kas[i]
             << " | Dibayar: Rp" << dibayar[i]
             << " | Sisa: Rp" << sisa;

        if (sisa == 0) {

            cout << " | Lunas\n";
            sudah_lunas++;

        } else {

            cout << " | Belum lunas\n";
            belum_lunas++;
        }

        total_target += kas[i];
        total_masuk += dibayar[i];
    }

    cout << "\nTotal target kas : Rp" << total_target << endl;
    cout << "Total terkumpul  : Rp" << total_masuk << endl;
    cout << "Sisa pembayaran  : Rp"
         << total_target - total_masuk << endl;

    cout << "Sudah lunas      : " << sudah_lunas << " siswa\n";
    cout << "Belum lunas      : " << belum_lunas << " siswa\n";
}
