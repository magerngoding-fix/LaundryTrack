#include "csv_manager.h"
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// Fungsi internal untuk memangkas spasi/karakter newline di ujung string hasil parsing CSV
static string rapikanSpasi(const string& str) {
    size_t awal = str.find_first_not_of(" \t\r\n");
    if (awal == string::npos) return "";
    size_t akhir = str.find_last_not_of(" \t\r\n");
    return str.substr(awal, akhir - awal + 1);
}

string bersihkanTeksCSV(string teks) {
    replace(teks.begin(), teks.end(), ',', ' ');
    replace(teks.begin(), teks.end(), '\n', ' ');
    replace(teks.begin(), teks.end(), '\r', ' ');
    return rapikanSpasi(teks);
}

bool muatDataLaundry(const string& filePlg,
                     const string& filePsn,
                     vector<Pelanggan>& daftarPlg,
                     vector<PesananLaundry>& daftarPsn) {
    daftarPlg.clear();
    daftarPsn.clear();

    // 1. Muat data dari pelanggan.csv
    ifstream inPlg(filePlg);
    if (!inPlg.is_open()) {
        // Jika file belum ada, buat file kosong baru
        ofstream buatPlg(filePlg);
        buatPlg.close();
    } else {
        string baris;
        while (getline(inPlg, baris)) {
            if (rapikanSpasi(baris).empty()) continue;

            stringstream ss(baris);
            Pelanggan p;
            string totalTrxStr;

            getline(ss, p.id_pelanggan, ',');
            getline(ss, p.nama, ',');
            getline(ss, p.no_hp, ',');
            getline(ss, totalTrxStr, ',');

            p.id_pelanggan = rapikanSpasi(p.id_pelanggan);
            p.nama = rapikanSpasi(p.nama);
            p.no_hp = rapikanSpasi(p.no_hp);
            totalTrxStr = rapikanSpasi(totalTrxStr);

            p.total_transaksi = totalTrxStr.empty() ? 0 : stoi(totalTrxStr);
            daftarPlg.push_back(p);
        }
        inPlg.close();
    }

    // 2. Muat data dari pesanan.csv
    ifstream inPsn(filePsn);
    if (!inPsn.is_open()) {
        ofstream buatPsn(filePsn);
        buatPsn.close();
    } else {
        string baris;
        while (getline(inPsn, baris)) {
            if (rapikanSpasi(baris).empty()) continue;

            stringstream ss(baris);
            PesananLaundry psn;
            string beratStr, hargaStr, deadlineStr;

            getline(ss, psn.kode_nota, ',');
            getline(ss, psn.id_pelanggan, ',');
            getline(ss, psn.jenis_layanan, ',');
            getline(ss, beratStr, ',');
            getline(ss, hargaStr, ',');
            getline(ss, deadlineStr, ',');
            getline(ss, psn.status_cucian, ',');
            getline(ss, psn.status_bayar, ',');

            psn.kode_nota = rapikanSpasi(psn.kode_nota);
            psn.id_pelanggan = rapikanSpasi(psn.id_pelanggan);
            psn.jenis_layanan = rapikanSpasi(psn.jenis_layanan);
            beratStr = rapikanSpasi(beratStr);
            hargaStr = rapikanSpasi(hargaStr);
            deadlineStr = rapikanSpasi(deadlineStr);
            psn.status_cucian = rapikanSpasi(psn.status_cucian);
            psn.status_bayar = rapikanSpasi(psn.status_bayar);

            psn.berat_kg = beratStr.empty() ? 0.0 : stod(beratStr);
            psn.total_harga = hargaStr.empty() ? 0.0 : stod(hargaStr);
            psn.sisa_jam_deadline = deadlineStr.empty() ? 0 : stoi(deadlineStr);

            daftarPsn.push_back(psn);
        }
        inPsn.close();
    }

    return true;
}

void simpanSemuaData(const string& filePlg,
                     const string& filePsn,
                     const vector<Pelanggan>& daftarPlg,
                     const vector<PesananLaundry>& daftarPsn) {
    // 1. Simpan seluruh daftar pelanggan ke pelanggan.csv
    ofstream outPlg(filePlg);
    if (outPlg.is_open()) {
        for (const auto& p : daftarPlg) {
            outPlg << bersihkanTeksCSV(p.id_pelanggan) << ","
                   << bersihkanTeksCSV(p.nama) << ","
                   << bersihkanTeksCSV(p.no_hp) << ","
                   << p.total_transaksi << "\n";
        }
        outPlg.close();
    }

    // 2. Simpan seluruh daftar pesanan ke pesanan.csv
    ofstream outPsn(filePsn);
    if (outPsn.is_open()) {
        for (const auto& psn : daftarPsn) {
            outPsn << bersihkanTeksCSV(psn.kode_nota) << ","
                   << bersihkanTeksCSV(psn.id_pelanggan) << ","
                   << bersihkanTeksCSV(psn.jenis_layanan) << ","
                   << psn.berat_kg << ","
                   << psn.total_harga << ","
                   << psn.sisa_jam_deadline << ","
                   << bersihkanTeksCSV(psn.status_cucian) << ","
                   << bersihkanTeksCSV(psn.status_bayar) << "\n";
        }
        outPsn.close();
    }
}