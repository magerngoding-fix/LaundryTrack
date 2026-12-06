#include "laundry_logic.h"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <iterator>
#include <numeric>
#include <sstream>

namespace {
std::string sanitasiKoma(std::string teks) {
    std::replace(teks.begin(), teks.end(), ',', ' ');
    return teks;
}

std::string keHurufKecil(std::string teks) {
    std::transform(teks.begin(), teks.end(), teks.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return teks;
}

std::string formatKodeOtomatis(const std::string& awalan, int nomorUrut) {
    std::ostringstream oss;
    oss << awalan << std::setw(3) << std::setfill('0') << nomorUrut;
    return oss.str();
}
} // namespace

void hitungBiayaDanDeadline(std::string jenisLayanan,
                            double beratKg,
                            double& totalHarga,
                            int& sisaJam) {
    if (jenisLayanan == "Ekspres") {
        totalHarga = beratKg * 12000.0;
        sisaJam = 6;
    } else if (jenisLayanan == "Kilat") {
        totalHarga = beratKg * 9000.0;
        sisaJam = 24;
    } else {
        totalHarga = beratKg * 6000.0;
        sisaJam = 48;
    }
}

bool tambahPelanggan(std::vector<Pelanggan>& daftarPlg,
                     std::string nama,
                     std::string noHp) {
    if (nama.empty() || noHp.empty()) {
        return false;
    }

    Pelanggan baru;
    baru.id_pelanggan = formatKodeOtomatis("PLG", static_cast<int>(daftarPlg.size()) + 1);
    baru.nama = sanitasiKoma(nama);
    baru.no_hp = sanitasiKoma(noHp);
    baru.total_transaksi = 0;

    daftarPlg.push_back(baru);
    return true;
}

bool tambahPesanan(std::vector<PesananLaundry>& daftarPsn,
                   std::vector<Pelanggan>& daftarPlg,
                   PesananLaundry baru) {
    if (baru.id_pelanggan.empty() || baru.berat_kg <= 0.0) {
        return false;
    }

    auto itPlg = std::find_if(daftarPlg.begin(), daftarPlg.end(), [&](const Pelanggan& p) {
        return p.id_pelanggan == baru.id_pelanggan;
    });
    if (itPlg == daftarPlg.end()) {
        return false;
    }

    baru.kode_nota = formatKodeOtomatis("NT-", static_cast<int>(daftarPsn.size()) + 1);
    hitungBiayaDanDeadline(baru.jenis_layanan, baru.berat_kg, baru.total_harga, baru.sisa_jam_deadline);

    if (baru.status_cucian.empty()) {
        baru.status_cucian = "Menunggu";
    }
    if (baru.status_bayar.empty()) {
        baru.status_bayar = "Belum Lunas";
    }

    daftarPsn.push_back(baru);
    itPlg->total_transaksi += 1;
    return true;
}

void urutkanAntreanDeadline(std::vector<PesananLaundry>& daftarPsn) {
    std::sort(daftarPsn.begin(), daftarPsn.end(), [](const PesananLaundry& a, const PesananLaundry& b) {
        return a.sisa_jam_deadline < b.sisa_jam_deadline;
    });
}

std::vector<PesananLaundry> filterPesanan(const std::vector<PesananLaundry>& daftarPsn,
                                          std::string kriteriaStatus,
                                          std::string kataKunci,
                                          const std::vector<Pelanggan>& daftarPlg) {
    std::vector<PesananLaundry> hasil;
    std::string kunciKecil = keHurufKecil(kataKunci);

    auto cariNamaPelanggan = [&](const std::string& idPlg) -> std::string {
        auto it = std::find_if(daftarPlg.begin(), daftarPlg.end(), [&](const Pelanggan& p) {
            return p.id_pelanggan == idPlg;
        });
        return (it != daftarPlg.end()) ? it->nama : "";
    };

    std::copy_if(daftarPsn.begin(), daftarPsn.end(), std::back_inserter(hasil), [&](const PesananLaundry& psn) {
        bool cocokStatus = true;
        if (kriteriaStatus == "Belum Lunas" || kriteriaStatus == "Lunas") {
            cocokStatus = (psn.status_bayar == kriteriaStatus);
        } else if (!kriteriaStatus.empty() && kriteriaStatus != "Semua") {
            cocokStatus = (psn.status_cucian == kriteriaStatus);
        }

        bool cocokKataKunci = true;
        if (!kunciKecil.empty()) {
            std::string notaKecil = keHurufKecil(psn.kode_nota);
            std::string namaKecil = keHurufKecil(cariNamaPelanggan(psn.id_pelanggan));
            cocokKataKunci = (notaKecil.find(kunciKecil) != std::string::npos) ||
                             (namaKecil.find(kunciKecil) != std::string::npos);
        }

        return cocokStatus && cocokKataKunci;
    });

    return hasil;
}

bool perbaruiStatusNota(std::vector<PesananLaundry>& daftarPsn,
                        std::string kodeNota,
                        std::string statusBaru,
                        bool isBayar) {
    auto it = std::find_if(daftarPsn.begin(), daftarPsn.end(), [&](const PesananLaundry& psn) {
        return psn.kode_nota == kodeNota;
    });

    if (it == daftarPsn.end()) {
        return false;
    }

    if (isBayar) {
        it->status_bayar = "Lunas";
    } else if (!statusBaru.empty()) {
        it->status_cucian = statusBaru;
    }

    return true;
}

void hitungStatistikDanKas(const std::vector<PesananLaundry>& daftarPsn,
                           const std::vector<Pelanggan>& daftarPlg,
                           double& lunas,
                           double& piutang,
                           int& aktif,
                           double& totalBerat,
                           double& rataNota,
                           double& persenLunas,
                           std::string& plgTeraktif) {
    lunas = 0.0;
    piutang = 0.0;
    aktif = 0;
    totalBerat = 0.0;
    rataNota = 0.0;
    persenLunas = 0.0;
    plgTeraktif = "-";

    if (!daftarPsn.empty()) {
        lunas = std::accumulate(daftarPsn.begin(), daftarPsn.end(), 0.0, [](double acc, const PesananLaundry& p) {
            return acc + (p.status_bayar == "Lunas" ? p.total_harga : 0.0);
        });

        piutang = std::accumulate(daftarPsn.begin(), daftarPsn.end(), 0.0, [](double acc, const PesananLaundry& p) {
            return acc + (p.status_bayar == "Belum Lunas" ? p.total_harga : 0.0);
        });

        totalBerat = std::accumulate(daftarPsn.begin(), daftarPsn.end(), 0.0, [](double acc, const PesananLaundry& p) {
            return acc + p.berat_kg;
        });

        aktif = static_cast<int>(std::count_if(daftarPsn.begin(), daftarPsn.end(), [](const PesananLaundry& p) {
            return p.status_cucian != "Diambil";
        }));

        int jumlahLunas = static_cast<int>(std::count_if(daftarPsn.begin(), daftarPsn.end(), [](const PesananLaundry& p) {
            return p.status_bayar == "Lunas";
        }));

        rataNota = (lunas + piutang) / static_cast<double>(daftarPsn.size());
        persenLunas = (static_cast<double>(jumlahLunas) / static_cast<double>(daftarPsn.size())) * 100.0;
    }

    if (!daftarPlg.empty()) {
        auto itMax = std::max_element(daftarPlg.begin(), daftarPlg.end(), [](const Pelanggan& a, const Pelanggan& b) {
            return a.total_transaksi < b.total_transaksi;
        });
        if (itMax != daftarPlg.end()) {
            plgTeraktif = itMax->nama + " (" + std::to_string(itMax->total_transaksi) + "x)";
        }
    }
}

void hitungRekapLayanan(const std::vector<PesananLaundry>& daftarPsn,
                        std::vector<RekapLayanan>& hasilRekap) {
    hasilRekap.clear();
    const std::vector<std::string> daftarJenis = {"Ekspres", "Kilat", "Reguler"};

    double totalOmzet = std::accumulate(daftarPsn.begin(), daftarPsn.end(), 0.0,
        [](double acc, const PesananLaundry& p) { return acc + p.total_harga; });

    for (const auto& jenis : daftarJenis) {
        RekapLayanan rekap;
        rekap.jenis_layanan = jenis;

        rekap.jumlah_pesanan = static_cast<int>(std::count_if(daftarPsn.begin(), daftarPsn.end(),
            [&](const PesananLaundry& p) { return p.jenis_layanan == jenis; }));

        rekap.total_berat_kg = std::accumulate(daftarPsn.begin(), daftarPsn.end(), 0.0,
            [&](double acc, const PesananLaundry& p) {
                return acc + (p.jenis_layanan == jenis ? p.berat_kg : 0.0);
            });

        rekap.total_pendapatan = std::accumulate(daftarPsn.begin(), daftarPsn.end(), 0.0,
            [&](double acc, const PesananLaundry& p) {
                return acc + (p.jenis_layanan == jenis ? p.total_harga : 0.0);
            });

        rekap.persentase_omzet = (totalOmzet > 0.0)
            ? (rekap.total_pendapatan / totalOmzet) * 100.0
            : 0.0;

        hasilRekap.push_back(rekap);
    }
}
