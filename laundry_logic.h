#ifndef LAUNDRY_LOGIC_H
#define LAUNDRY_LOGIC_H

#include <string>
#include <vector>
#include "models.h"

void hitungBiayaDanDeadline(std::string jenisLayanan,
                            double beratKg,
                            double& totalHarga,
                            int& sisaJam);

bool tambahPelanggan(std::vector<Pelanggan>& daftarPlg,
                     std::string nama,
                     std::string noHp);

bool tambahPesanan(std::vector<PesananLaundry>& daftarPsn,
                   std::vector<Pelanggan>& daftarPlg,
                   PesananLaundry baru);

void urutkanAntreanDeadline(std::vector<PesananLaundry>& daftarPsn);

std::vector<PesananLaundry> filterPesanan(const std::vector<PesananLaundry>& daftarPsn,
                                          std::string kriteriaStatus,
                                          std::string kataKunci,
                                          const std::vector<Pelanggan>& daftarPlg = {});

bool perbaruiStatusNota(std::vector<PesananLaundry>& daftarPsn,
                        std::string kodeNota,
                        std::string statusBaru,
                        bool isBayar);

void hitungStatistikDanKas(const std::vector<PesananLaundry>& daftarPsn,
                           const std::vector<Pelanggan>& daftarPlg,
                           double& lunas,
                           double& piutang,
                           int& aktif,
                           double& totalBerat,
                           double& rataNota,
                           double& persenLunas,
                           std::string& plgTeraktif);

void hitungRekapLayanan(const std::vector<PesananLaundry>& daftarPsn,
                        std::vector<RekapLayanan>& hasilRekap);

#endif // LAUNDRY_LOGIC_H
