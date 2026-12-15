#pragma once

#include "models.h"

#include <QMainWindow>
#include <QString>
#include <vector>

class BrandMarkWidget;
class DonutChartWidget;
class QCloseEvent;
class QFrame;
class QLabel;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

    void setSimulatedErrorState(bool enabled);
    void clearAllDataForStatePreview();
    void reloadSampleData();

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onSimpanPelanggan();
    void onBersihkanFormPelanggan();
    void onHitungTarif();
    void onSimpanPesanan();
    void onTerapkanFilterAntrean();
    void onUrutkanDeadline();
    void onResetFilterAntrean();
    void onBarisAntreanDipilih();
    void onUpdateStatusCucian();
    void onKonfirmasiPelunasan();
    void onRefreshRekap();
    void onTabChanged(int index);

private:
    void setupCustomWidgets();
    void setupTables();
    void setupAccessibilityAndShortcuts();
    void connectSignals();

    void muatDataAwal();
    void renderPelanggan();
    void renderDropdownPelanggan();
    void renderPratinjauNota();
    void renderAntrean();
    void renderStatistik();

    QString namaPelangganUntukId(const std::string& idPelanggan) const;
    QString layananTerpilih() const;
    void pilihLayananDariTombol(int comboIndex);
    void tampilkanBanner(QFrame* banner, QLabel* label, const QString& state, const QString& teks);
    void sembunyikanBanner(QFrame* banner);
    void updateTierCardHighlights();

    static QString formatRupiah(double nominal);
    static QString formatAngkaDesimal(double nilai, int desimal = 1);
    static QWidget* buatBadgeSel(const QString& teks, const QString& roleStyle, Qt::Alignment align = Qt::AlignCenter);
    static QWidget* buatSelPelangganDenganAvatar(const QString& nama, const QString& subteks, const QString& warnaBg);
    static QWidget* buatSelKontribusi(double persen, const QString& warnaBar);

    Ui::MainWindow* ui = nullptr;
    BrandMarkWidget* m_brandMark = nullptr;
    DonutChartWidget* m_donutChart = nullptr;

    std::vector<Pelanggan> m_daftarPelanggan;
    std::vector<PesananLaundry> m_daftarPesanan;
    bool m_antreanSudahDiurutkan = false;
    bool m_simulasiError = false;
};
