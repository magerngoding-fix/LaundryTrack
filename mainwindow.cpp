#include "mainwindow.h"
#include "ui_mainwindow.h"

#include "brand_mark_widget.h"
#include "donut_chart_widget.h"
#include "laundry_logic.h"

#include <QAbstractButton>
#include <QCloseEvent>
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeySequence>
#include <QLabel>
#include <QProgressBar>
#include <QShortcut>
#include <QStyle>
#include <QTabBar>
#include <QTableWidgetItem>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace {

bool muatDataSementara(std::vector<Pelanggan>& daftarPlg, std::vector<PesananLaundry>& daftarPsn) {
    // TODO(fitur-csv): Ganti dengan muatDataLaundry("data/pelanggan.csv", "data/pesanan.csv", ...) setelah branch fitur-csv di-merge.
    daftarPlg = {
        {"PLG001", "Rina Safitri", "081234567890", 3},
        {"PLG002", "Dimas Pratama", "085711223344", 1},
        {"PLG003", "Siti Aminah", "082199887766", 5},
    };
    daftarPsn = {
        {"NT-001", "PLG001", "Ekspres", 3.5, 42000.0, 6, "Dicuci", "Belum Lunas"},
        {"NT-002", "PLG002", "Kilat", 2.5, 22500.0, 24, "Selesai", "Lunas"},
        {"NT-003", "PLG003", "Reguler", 5.0, 30000.0, 48, "Menunggu", "Lunas"},
    };
    return true;
}

void simpanDataSementara(const std::vector<Pelanggan>& daftarPlg, const std::vector<PesananLaundry>& daftarPsn) {
    (void)daftarPlg;
    (void)daftarPsn;
    // TODO(fitur-csv): Panggil simpanSemuaData("data/pelanggan.csv", "data/pesanan.csv", ...) setelah branch fitur-csv di-merge.
}

void repolishWidget(QWidget* widget) {
    if (!widget) {
        return;
    }
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->updateGeometry();
    widget->update();
}

QString inisialNama(const QString& nama) {
    const QStringList parts = nama.simplified().split(' ', Qt::SkipEmptyParts);
    if (parts.isEmpty()) {
        return QStringLiteral("?");
    }
    if (parts.size() == 1) {
        return parts.first().left(2).toUpper();
    }
    return (parts.first().left(1) + parts.at(1).left(1)).toUpper();
}

QString warnaAvatarUntukIndex(int index) {
    static const QStringList palette = {
        QStringLiteral("#0369A1"),
        QStringLiteral("#6D28D9"),
        QStringLiteral("#047857"),
        QStringLiteral("#B45309"),
    };
    return palette.at(index % palette.size());
}

QString rolePaket(const QString& layanan) {
    if (layanan == QStringLiteral("Ekspres")) {
        return QStringLiteral("badgeViolet");
    }
    if (layanan == QStringLiteral("Kilat")) {
        return QStringLiteral("badgeAmber");
    }
    return QStringLiteral("badgeOcean");
}

QString roleStatusCucian(const QString& status) {
    if (status == QStringLiteral("Selesai")) {
        return QStringLiteral("badgeSuccess");
    }
    if (status == QStringLiteral("Dicuci")) {
        return QStringLiteral("badgeOcean");
    }
    return QStringLiteral("badgeNeutral");
}

}

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow) {
    ui->setupUi(this);

    setupCustomWidgets();
    setupTables();
    setupAccessibilityAndShortcuts();
    connectSignals();
    muatDataAwal();

    // Re-polish after setupUi so dynamic QSS properties ([variant], [role], [kpiPrimary]) apply immediately.
    const auto allWidgets = findChildren<QWidget*>();
    for (auto* w : allWidgets) {
        repolishWidget(w);
    }
    ui->badgeIdAuto->setContentsMargins(6, 2, 6, 2);
    ui->badgeJumlahPelanggan->setContentsMargins(6, 2, 6, 2);
    ui->labelSinkronPelanggan->setContentsMargins(6, 2, 6, 2);
    ui->badgeRekapStruct->setContentsMargins(6, 2, 6, 2);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent* event) {
    simpanDataSementara(m_daftarPelanggan, m_daftarPesanan);
    QMainWindow::closeEvent(event);
}

void MainWindow::setupCustomWidgets() {
    auto* logoLayout = new QVBoxLayout(ui->brandLogoHost);
    logoLayout->setContentsMargins(0, 0, 0, 0);
    m_brandMark = new BrandMarkWidget(ui->brandLogoHost);
    logoLayout->addWidget(m_brandMark);

    auto* donutLayout = new QVBoxLayout(ui->donutChartHost);
    donutLayout->setContentsMargins(0, 0, 0, 0);
    m_donutChart = new DonutChartWidget(ui->donutChartHost);
    donutLayout->addWidget(m_donutChart);
}

void MainWindow::setupTables() {
    auto configureTable = [](QTableWidget* table) {
        table->verticalHeader()->setVisible(false);
        table->setShowGrid(false);
        table->horizontalHeader()->setHighlightSections(false);
        table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        table->verticalHeader()->setDefaultSectionSize(56);
    };

    configureTable(ui->tablePelanggan);
    ui->tablePelanggan->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    ui->tablePelanggan->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->tablePelanggan->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->tablePelanggan->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    ui->tablePelanggan->setColumnWidth(0, 96);
    ui->tablePelanggan->setColumnWidth(2, 155);
    ui->tablePelanggan->setColumnWidth(3, 134);

    configureTable(ui->tableAntrean);
    ui->tableAntrean->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    ui->tableAntrean->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui->tableAntrean->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->tableAntrean->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    ui->tableAntrean->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    ui->tableAntrean->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    ui->tableAntrean->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Fixed);
    ui->tableAntrean->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Fixed);
    ui->tableAntrean->setColumnWidth(0, 92);
    ui->tableAntrean->setColumnWidth(2, 102);
    ui->tableAntrean->setColumnWidth(3, 76);
    ui->tableAntrean->setColumnWidth(4, 106);
    ui->tableAntrean->setColumnWidth(5, 92);
    ui->tableAntrean->setColumnWidth(6, 114);
    ui->tableAntrean->setColumnWidth(7, 128);

    configureTable(ui->tableRekapLayanan);
    ui->tableRekapLayanan->verticalHeader()->setDefaultSectionSize(48);
    ui->tableRekapLayanan->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    ui->tableRekapLayanan->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    ui->tableRekapLayanan->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->tableRekapLayanan->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    ui->tableRekapLayanan->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    ui->tableRekapLayanan->setColumnWidth(0, 112);
    ui->tableRekapLayanan->setColumnWidth(1, 64);
    ui->tableRekapLayanan->setColumnWidth(2, 86);
    ui->tableRekapLayanan->setColumnWidth(3, 114);
}

void MainWindow::setupAccessibilityAndShortcuts() {
    ui->labelNamaPelanggan->setBuddy(ui->inputNamaPelanggan);
    ui->labelNoHp->setBuddy(ui->inputNoHp);
    ui->labelPilihPelanggan->setBuddy(ui->comboPilihPelanggan);
    ui->labelJenisLayanan->setBuddy(ui->comboJenisLayanan);
    ui->labelBeratKg->setBuddy(ui->spinBeratKg);
    ui->labelPembayaranAwal->setBuddy(ui->checkBayarLunas);

    ui->inputCariNota->setAccessibleName(QStringLiteral("Kolom pencarian kode nota atau nama pelanggan"));
    ui->inputKodeNotaAksi->setAccessibleName(QStringLiteral("Kode nota terpilih untuk pembaruan status"));
    ui->comboFilterStatus->setAccessibleName(QStringLiteral("Filter status cucian"));
    ui->comboUbahStatus->setAccessibleName(QStringLiteral("Pilihan status cucian baru"));
    ui->progressRasioLunas->setAccessibleName(QStringLiteral("Persentase nota yang sudah lunas"));

    const auto buttons = findChildren<QPushButton*>();
    for (auto* btn : buttons) {
        btn->setCursor(btn->isEnabled() ? Qt::PointingHandCursor : Qt::ForbiddenCursor);
    }
    const auto combos = findChildren<QComboBox*>();
    for (auto* combo : combos) {
        combo->setCursor(Qt::PointingHandCursor);
    }
    const auto checks = findChildren<QCheckBox*>();
    for (auto* chk : checks) {
        chk->setCursor(Qt::PointingHandCursor);
    }
    if (ui->tabWidgetUtama->tabBar()) {
        ui->tabWidgetUtama->tabBar()->setCursor(Qt::PointingHandCursor);
    }

    QWidget::setTabOrder(ui->inputNamaPelanggan, ui->inputNoHp);
    QWidget::setTabOrder(ui->inputNoHp, ui->btnSimpanPelanggan);
    QWidget::setTabOrder(ui->btnSimpanPelanggan, ui->btnBersihkanForm);
    QWidget::setTabOrder(ui->btnBersihkanForm, ui->tablePelanggan);

    QWidget::setTabOrder(ui->comboPilihPelanggan, ui->comboJenisLayanan);
    QWidget::setTabOrder(ui->comboJenisLayanan, ui->spinBeratKg);
    QWidget::setTabOrder(ui->spinBeratKg, ui->checkBayarLunas);
    QWidget::setTabOrder(ui->checkBayarLunas, ui->btnHitungTarif);
    QWidget::setTabOrder(ui->btnHitungTarif, ui->btnSimpanPesanan);

    QWidget::setTabOrder(ui->inputCariNota, ui->btnCariNota);
    QWidget::setTabOrder(ui->btnCariNota, ui->comboFilterStatus);
    QWidget::setTabOrder(ui->comboFilterStatus, ui->checkBelumLunas);
    QWidget::setTabOrder(ui->checkBelumLunas, ui->btnUrutkanDeadline);
    QWidget::setTabOrder(ui->btnUrutkanDeadline, ui->tableAntrean);
    QWidget::setTabOrder(ui->tableAntrean, ui->inputKodeNotaAksi);
    QWidget::setTabOrder(ui->inputKodeNotaAksi, ui->comboUbahStatus);
    QWidget::setTabOrder(ui->comboUbahStatus, ui->btnUpdateStatus);
    QWidget::setTabOrder(ui->btnUpdateStatus, ui->btnKonfirmasiLunas);

    for (int i = 0; i < 4; ++i) {
        auto* shortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+%1").arg(i + 1)), this);
        connect(shortcut, &QShortcut::activated, this, [this, i]() {
            ui->tabWidgetUtama->setCurrentIndex(i);
        });
    }

    auto* escShortcut = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    connect(escShortcut, &QShortcut::activated, this, [this]() {
        sembunyikanBanner(ui->bannerPelanggan);
        sembunyikanBanner(ui->bannerPesanan);
        sembunyikanBanner(ui->bannerAntrean);
        if (ui->tabWidgetUtama->currentWidget() == ui->tabAntrean && !ui->inputCariNota->text().isEmpty()) {
            ui->inputCariNota->clear();
            onTerapkanFilterAntrean();
        }
    });
}

void MainWindow::connectSignals() {
    connect(ui->btnMuatUlangData, &QPushButton::clicked, this, &MainWindow::reloadSampleData);

    connect(ui->btnSimpanPelanggan, &QPushButton::clicked, this, &MainWindow::onSimpanPelanggan);
    connect(ui->btnBersihkanForm, &QPushButton::clicked, this, &MainWindow::onBersihkanFormPelanggan);
    connect(ui->inputNoHp, &QLineEdit::returnPressed, this, &MainWindow::onSimpanPelanggan);
    connect(ui->btnFokusFormPelanggan, &QPushButton::clicked, this, [this]() {
        ui->inputNamaPelanggan->setFocus();
    });

    connect(ui->comboPilihPelanggan, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
        renderPratinjauNota();
    });
    connect(ui->comboJenisLayanan, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
        renderPratinjauNota();
    });
    connect(ui->spinBeratKg, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this]() {
        renderPratinjauNota();
    });
    connect(ui->checkBayarLunas, &QCheckBox::toggled, this, [this]() {
        renderPratinjauNota();
    });
    connect(ui->btnHitungTarif, &QPushButton::clicked, this, &MainWindow::onHitungTarif);
    connect(ui->btnSimpanPesanan, &QPushButton::clicked, this, &MainWindow::onSimpanPesanan);

    connect(ui->btnPilihEkspres, &QPushButton::clicked, this, [this]() { pilihLayananDariTombol(0); });
    connect(ui->btnPilihKilat, &QPushButton::clicked, this, [this]() { pilihLayananDariTombol(1); });
    connect(ui->btnPilihReguler, &QPushButton::clicked, this, [this]() { pilihLayananDariTombol(2); });

    connect(ui->btnCariNota, &QPushButton::clicked, this, &MainWindow::onTerapkanFilterAntrean);
    connect(ui->inputCariNota, &QLineEdit::returnPressed, this, &MainWindow::onTerapkanFilterAntrean);
    connect(ui->comboFilterStatus, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
        onTerapkanFilterAntrean();
    });
    connect(ui->checkBelumLunas, &QCheckBox::toggled, this, [this]() {
        onTerapkanFilterAntrean();
    });
    connect(ui->btnUrutkanDeadline, &QPushButton::clicked, this, &MainWindow::onUrutkanDeadline);
    connect(ui->btnResetFilterAntrean, &QPushButton::clicked, this, &MainWindow::onResetFilterAntrean);
    connect(ui->tableAntrean, &QTableWidget::itemSelectionChanged, this, &MainWindow::onBarisAntreanDipilih);
    connect(ui->btnUpdateStatus, &QPushButton::clicked, this, &MainWindow::onUpdateStatusCucian);
    connect(ui->btnKonfirmasiLunas, &QPushButton::clicked, this, &MainWindow::onKonfirmasiPelunasan);

    connect(ui->btnRefreshRekap, &QPushButton::clicked, this, &MainWindow::onRefreshRekap);
    connect(ui->btnBukaTabPesananDariStat, &QPushButton::clicked, this, [this]() {
        ui->tabWidgetUtama->setCurrentWidget(ui->tabPesananBaru);
        ui->comboPilihPelanggan->setFocus();
    });
    connect(ui->btnCobaUlangStatistik, &QPushButton::clicked, this, [this]() {
        m_simulasiError = false;
        onRefreshRekap();
    });

    connect(ui->tabWidgetUtama, &QTabWidget::currentChanged, this, &MainWindow::onTabChanged);
}

void MainWindow::muatDataAwal() {
    m_simulasiError = false;
    m_antreanSudahDiurutkan = false;

    const bool loaded = muatDataSementara(m_daftarPelanggan, m_daftarPesanan);
    if (!loaded) {
        m_simulasiError = true;
    }

    renderPelanggan();
    renderDropdownPelanggan();
    renderPratinjauNota();
    renderAntrean();
    renderStatistik();
}

void MainWindow::reloadSampleData() {
    ui->stackPelanggan->setCurrentWidget(ui->pagePelangganLoading);
    ui->stackAntrean->setCurrentWidget(ui->pageAntreanLoading);
    ui->stackStatistik->setCurrentWidget(ui->pageStatistikLoading);

    QTimer::singleShot(180, this, [this]() {
        muatDataAwal();
        ui->inputCariNota->clear();
        ui->comboFilterStatus->setCurrentIndex(0);
        ui->checkBelumLunas->setChecked(false);
        tampilkanBanner(
            ui->bannerPelanggan,
            ui->labelBannerPelanggan,
            QStringLiteral("info"),
            QStringLiteral("[Info] Data awal berhasil dimuat ulang."));
    });
}

void MainWindow::setSimulatedErrorState(bool enabled) {
    m_simulasiError = enabled;
    renderStatistik();
}

void MainWindow::clearAllDataForStatePreview() {
    m_daftarPelanggan.clear();
    m_daftarPesanan.clear();
    renderPelanggan();
    renderDropdownPelanggan();
    renderPratinjauNota();
    renderAntrean();
    renderStatistik();
}

void MainWindow::onSimpanPelanggan() {
    const QString nama = ui->inputNamaPelanggan->text().trimmed();
    const QString noHp = ui->inputNoHp->text().trimmed();

    if (nama.isEmpty() || noHp.isEmpty()) {
        tampilkanBanner(
            ui->bannerPelanggan,
            ui->labelBannerPelanggan,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Nama pelanggan dan nomor HP wajib diisi sebelum menyimpan."));
        if (nama.isEmpty()) {
            ui->inputNamaPelanggan->setFocus();
        } else {
            ui->inputNoHp->setFocus();
        }
        return;
    }

    const bool ok = tambahPelanggan(m_daftarPelanggan, nama.toStdString(), noHp.toStdString());
    if (!ok) {
        tampilkanBanner(
            ui->bannerPelanggan,
            ui->labelBannerPelanggan,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Gagal menyimpan pelanggan. Periksa kembali isian formulir."));
        return;
    }

    simpanDataSementara(m_daftarPelanggan, m_daftarPesanan);

    const QString idBaru = QString::fromStdString(m_daftarPelanggan.back().id_pelanggan);
    const QString namaBersih = QString::fromStdString(m_daftarPelanggan.back().nama);

    ui->inputNamaPelanggan->clear();
    ui->inputNoHp->clear();
    renderPelanggan();
    renderDropdownPelanggan();
    renderPratinjauNota();
    renderStatistik();

    tampilkanBanner(
        ui->bannerPelanggan,
        ui->labelBannerPelanggan,
        QStringLiteral("success"),
        QStringLiteral("[Berhasil] Pelanggan %1 (%2) ditambahkan dan langsung tersedia di Tab Pesanan Baru.")
            .arg(namaBersih, idBaru));
}

void MainWindow::onBersihkanFormPelanggan() {
    ui->inputNamaPelanggan->clear();
    ui->inputNoHp->clear();
    sembunyikanBanner(ui->bannerPelanggan);
    ui->inputNamaPelanggan->setFocus();
}

void MainWindow::onHitungTarif() {
    const double berat = ui->spinBeratKg->value();
    if (berat <= 0.0) {
        tampilkanBanner(
            ui->bannerPesanan,
            ui->labelBannerPesanan,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Berat cucian harus lebih dari 0 kg untuk menghitung tarif."));
        ui->spinBeratKg->setFocus();
        return;
    }

    renderPratinjauNota();
    tampilkanBanner(
        ui->bannerPesanan,
        ui->labelBannerPesanan,
        QStringLiteral("info"),
        QStringLiteral("[Info] Tarif dan estimasi deadline diperbarui untuk paket %1 (%2 kg).")
            .arg(layananTerpilih(), formatAngkaDesimal(berat, 2)));
}

void MainWindow::onSimpanPesanan() {
    if (ui->comboPilihPelanggan->count() == 0 || ui->comboPilihPelanggan->currentData().toString().isEmpty()) {
        tampilkanBanner(
            ui->bannerPesanan,
            ui->labelBannerPesanan,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Belum ada pelanggan dipilih. Tambahkan pelanggan di Tab Pelanggan terlebih dahulu."));
        return;
    }

    const double berat = ui->spinBeratKg->value();
    if (berat <= 0.0) {
        tampilkanBanner(
            ui->bannerPesanan,
            ui->labelBannerPesanan,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Berat timbangan harus lebih dari 0 kg sebelum menyimpan nota."));
        ui->spinBeratKg->setFocus();
        return;
    }

    PesananLaundry pesananBaru;
    pesananBaru.id_pelanggan = ui->comboPilihPelanggan->currentData().toString().toStdString();
    pesananBaru.jenis_layanan = layananTerpilih().toStdString();
    pesananBaru.berat_kg = berat;
    pesananBaru.status_bayar = ui->checkBayarLunas->isChecked() ? "Lunas" : "Belum Lunas";

    const bool ok = tambahPesanan(m_daftarPesanan, m_daftarPelanggan, pesananBaru);
    if (!ok) {
        tampilkanBanner(
            ui->bannerPesanan,
            ui->labelBannerPesanan,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Pesanan gagal disimpan. Pastikan data pelanggan valid."));
        return;
    }

    simpanDataSementara(m_daftarPelanggan, m_daftarPesanan);

    const PesananLaundry& tersimpan = m_daftarPesanan.back();
    renderPelanggan();
    renderPratinjauNota();
    renderAntrean();
    renderStatistik();

    tampilkanBanner(
        ui->bannerPesanan,
        ui->labelBannerPesanan,
        QStringLiteral("success"),
        QStringLiteral("[Berhasil] Nota %1 (%2) tersimpan dengan total %3 dan masuk ke Tab Antrean & Nota.")
            .arg(
                QString::fromStdString(tersimpan.kode_nota),
                QString::fromStdString(tersimpan.jenis_layanan),
                formatRupiah(tersimpan.total_harga)));
}

void MainWindow::onTerapkanFilterAntrean() {
    sembunyikanBanner(ui->bannerAntrean);
    renderAntrean();
}

void MainWindow::onUrutkanDeadline() {
    if (m_daftarPesanan.empty()) {
        tampilkanBanner(
            ui->bannerAntrean,
            ui->labelBannerAntrean,
            QStringLiteral("info"),
            QStringLiteral("[Info] Antrean masih kosong, belum ada nota untuk diurutkan."));
        return;
    }

    urutkanAntreanDeadline(m_daftarPesanan);
    m_antreanSudahDiurutkan = true;
    ui->badgeUrutanAntrean->setText(QStringLiteral("Diurutkan: Deadline Terdekat (std::sort)"));
    renderAntrean();

    tampilkanBanner(
        ui->bannerAntrean,
        ui->labelBannerAntrean,
        QStringLiteral("success"),
        QStringLiteral("[Berhasil] Antrean diurutkan dari sisa jam deadline paling dekat."));
}

void MainWindow::onResetFilterAntrean() {
    if (m_daftarPesanan.empty()) {
        ui->tabWidgetUtama->setCurrentWidget(ui->tabPesananBaru);
        return;
    }

    ui->inputCariNota->clear();
    ui->comboFilterStatus->setCurrentIndex(0);
    ui->checkBelumLunas->setChecked(false);
    sembunyikanBanner(ui->bannerAntrean);
    renderAntrean();
}

void MainWindow::onBarisAntreanDipilih() {
    const int row = ui->tableAntrean->currentRow();
    if (row < 0) {
        return;
    }
    const QTableWidgetItem* kodeItem = ui->tableAntrean->item(row, 0);
    if (!kodeItem) {
        return;
    }

    // Read kode_nota from Qt::UserRole so row filtering/sorting never mismatches vector indices (Proposal 11.2).
    const QString kodeNota = kodeItem->data(Qt::UserRole).toString();
    const auto it = std::find_if(m_daftarPesanan.begin(), m_daftarPesanan.end(), [&](const PesananLaundry& p) {
        return QString::fromStdString(p.kode_nota) == kodeNota;
    });
    if (it == m_daftarPesanan.end()) {
        return;
    }

    const QString namaPlg = namaPelangganUntukId(it->id_pelanggan);
    ui->labelNotaTerpilih->setText(QStringLiteral("%1 · %2").arg(kodeNota, namaPlg));
    ui->inputKodeNotaAksi->setText(kodeNota);

    const int statusIdx = ui->comboUbahStatus->findText(QString::fromStdString(it->status_cucian));
    if (statusIdx >= 0) {
        ui->comboUbahStatus->setCurrentIndex(statusIdx);
    }

    const bool sudahLunas = it->status_bayar == "Lunas";
    ui->btnKonfirmasiLunas->setEnabled(!sudahLunas);
    ui->btnKonfirmasiLunas->setCursor(sudahLunas ? Qt::ForbiddenCursor : Qt::PointingHandCursor);
    ui->btnKonfirmasiLunas->setText(sudahLunas ? QStringLiteral("Sudah Lunas") : QStringLiteral("Konfirmasi Lunas"));
}

void MainWindow::onUpdateStatusCucian() {
    const QString kodeNota = ui->inputKodeNotaAksi->text().trimmed().toUpper();
    if (kodeNota.isEmpty()) {
        tampilkanBanner(
            ui->bannerAntrean,
            ui->labelBannerAntrean,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Pilih satu baris nota pada tabel atau ketik kode nota (misal NT-001) terlebih dahulu."));
        ui->inputKodeNotaAksi->setFocus();
        return;
    }

    const QString statusBaru = ui->comboUbahStatus->currentText();
    const bool ok = perbaruiStatusNota(
        m_daftarPesanan, kodeNota.toStdString(), statusBaru.toStdString(), false);

    if (!ok) {
        tampilkanBanner(
            ui->bannerAntrean,
            ui->labelBannerAntrean,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Kode nota %1 tidak ditemukan di daftar pesanan.").arg(kodeNota));
        return;
    }

    simpanDataSementara(m_daftarPelanggan, m_daftarPesanan);
    renderAntrean();
    renderStatistik();

    tampilkanBanner(
        ui->bannerAntrean,
        ui->labelBannerAntrean,
        QStringLiteral("success"),
        QStringLiteral("[Berhasil] Status cucian nota %1 diperbarui menjadi %2.").arg(kodeNota, statusBaru));
}

void MainWindow::onKonfirmasiPelunasan() {
    const QString kodeNota = ui->inputKodeNotaAksi->text().trimmed().toUpper();
    if (kodeNota.isEmpty()) {
        tampilkanBanner(
            ui->bannerAntrean,
            ui->labelBannerAntrean,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Pilih satu baris nota pada tabel atau ketik kode nota sebelum konfirmasi lunas."));
        ui->inputKodeNotaAksi->setFocus();
        return;
    }

    const bool ok = perbaruiStatusNota(m_daftarPesanan, kodeNota.toStdString(), "", true);
    if (!ok) {
        tampilkanBanner(
            ui->bannerAntrean,
            ui->labelBannerAntrean,
            QStringLiteral("error"),
            QStringLiteral("[Perhatian] Kode nota %1 tidak ditemukan untuk konfirmasi pelunasan.").arg(kodeNota));
        return;
    }

    simpanDataSementara(m_daftarPelanggan, m_daftarPesanan);
    renderAntrean();
    renderStatistik();

    tampilkanBanner(
        ui->bannerAntrean,
        ui->labelBannerAntrean,
        QStringLiteral("success"),
        QStringLiteral("[Berhasil] Pembayaran nota %1 dikonfirmasi Lunas dan kas diperbarui.").arg(kodeNota));
}

void MainWindow::onRefreshRekap() {
    ui->stackStatistik->setCurrentWidget(ui->pageStatistikLoading);
    QTimer::singleShot(180, this, [this]() {
        renderStatistik();
    });
}

void MainWindow::onTabChanged(int index) {
    if (ui->tabWidgetUtama->widget(index) == ui->tabStatistik) {
        renderStatistik();
    } else if (ui->tabWidgetUtama->widget(index) == ui->tabPesananBaru) {
        renderPratinjauNota();
    }
}

void MainWindow::renderPelanggan() {
    const int nextNum = static_cast<int>(m_daftarPelanggan.size()) + 1;
    ui->labelIdOtomatis->setText(QStringLiteral("PLG%1").arg(nextNum, 3, 10, QLatin1Char('0')));
    ui->badgeJumlahPelanggan->setText(QStringLiteral("%1 Pelanggan").arg(m_daftarPelanggan.size()));

    if (m_daftarPelanggan.empty()) {
        ui->stackPelanggan->setCurrentWidget(ui->pagePelangganEmpty);
        return;
    }

    ui->stackPelanggan->setCurrentWidget(ui->pagePelangganTable);
    ui->tablePelanggan->setRowCount(static_cast<int>(m_daftarPelanggan.size()));

    for (int i = 0; i < static_cast<int>(m_daftarPelanggan.size()); ++i) {
        const Pelanggan& p = m_daftarPelanggan[i];

        auto* idItem = new QTableWidgetItem(QString::fromStdString(p.id_pelanggan));
        QFont idFont = idItem->font();
        idFont.setBold(true);
        idItem->setFont(idFont);
        idItem->setForeground(QColor(QStringLiteral("#0369A1")));
        ui->tablePelanggan->setItem(i, 0, idItem);

        ui->tablePelanggan->setCellWidget(
            i, 1, buatSelPelangganDenganAvatar(QString::fromStdString(p.nama), QString(), warnaAvatarUntukIndex(i)));

        auto* hpItem = new QTableWidgetItem(QString::fromStdString(p.no_hp));
        hpItem->setForeground(QColor(QStringLiteral("#334155")));
        ui->tablePelanggan->setItem(i, 2, hpItem);

        const QString roleTrx = p.total_transaksi >= 4
            ? QStringLiteral("badgeSuccess")
            : (p.total_transaksi >= 2 ? QStringLiteral("badgeOcean") : QStringLiteral("badgeNeutral"));
        ui->tablePelanggan->setCellWidget(
            i, 3, buatBadgeSel(QStringLiteral("%1 pesanan").arg(p.total_transaksi), roleTrx));
    }
}

void MainWindow::renderDropdownPelanggan() {
    const QString prevId = ui->comboPilihPelanggan->currentData().toString();
    ui->comboPilihPelanggan->blockSignals(true);
    ui->comboPilihPelanggan->clear();

    if (m_daftarPelanggan.empty()) {
        ui->comboPilihPelanggan->addItem(QStringLiteral("Belum ada pelanggan terdaftar"), QString());
        ui->comboPilihPelanggan->setEnabled(false);
    } else {
        ui->comboPilihPelanggan->setEnabled(true);
        for (const auto& p : m_daftarPelanggan) {
            const QString idStr = QString::fromStdString(p.id_pelanggan);
            const QString label = QStringLiteral("%1 · %2").arg(idStr, QString::fromStdString(p.nama));
            ui->comboPilihPelanggan->addItem(label, idStr);
        }
        const int prevIdx = ui->comboPilihPelanggan->findData(prevId);
        if (prevIdx >= 0) {
            ui->comboPilihPelanggan->setCurrentIndex(prevIdx);
        }
    }

    ui->comboPilihPelanggan->blockSignals(false);
}

void MainWindow::renderPratinjauNota() {
    const int nextNota = static_cast<int>(m_daftarPesanan.size()) + 1;
    ui->labelKodeNotaPreview->setText(QStringLiteral("NT-%1").arg(nextNota, 3, 10, QLatin1Char('0')));

    const QString idPlg = ui->comboPilihPelanggan->currentData().toString();
    if (idPlg.isEmpty()) {
        ui->labelPreviewPelanggan->setText(QStringLiteral("Belum dipilih"));
    } else {
        ui->labelPreviewPelanggan->setText(
            QStringLiteral("%1 (%2)").arg(namaPelangganUntukId(idPlg.toStdString()), idPlg));
    }

    const QString layanan = layananTerpilih();
    const double berat = ui->spinBeratKg->value();
    double totalHarga = 0.0;
    int sisaJam = 48;
    hitungBiayaDanDeadline(layanan.toStdString(), berat, totalHarga, sisaJam);

    double tarifPerKg = 6000.0;
    if (layanan == QStringLiteral("Kilat")) {
        tarifPerKg = 9000.0;
    } else if (layanan == QStringLiteral("Ekspres")) {
        tarifPerKg = 12000.0;
    }

    ui->labelPreviewPaket->setText(layanan);
    ui->labelPreviewPaket->setProperty("role", rolePaket(layanan));
    repolishWidget(ui->labelPreviewPaket);

    ui->labelPreviewKalkulasi->setText(
        QStringLiteral("%1 kg x %2").arg(formatAngkaDesimal(berat, 2), formatRupiah(tarifPerKg)));

    ui->labelPreviewDeadline->setText(QStringLiteral("%1 jam deadline").arg(sisaJam));
    ui->labelPreviewDeadline->setProperty(
        "role", sisaJam <= 6 ? QStringLiteral("badgeAmber") : QStringLiteral("badgeNeutral"));
    repolishWidget(ui->labelPreviewDeadline);

    ui->labelTotalHargaPreview->setText(formatRupiah(totalHarga));
    ui->labelStatusBayarPreview->setText(
        ui->checkBayarLunas->isChecked() ? QStringLiteral("Lunas") : QStringLiteral("Belum Lunas"));

    updateTierCardHighlights();
}

void MainWindow::renderAntrean() {
    if (m_daftarPesanan.empty()) {
        ui->labelAntreanEmptyTitle->setText(QStringLiteral("Belum ada pesanan laundry"));
        ui->labelAntreanEmptyDesc->setText(
            QStringLiteral("Antrean masih kosong. Catat pesanan pertama melalui Tab Pesanan Baru."));
        ui->btnResetFilterAntrean->setText(QStringLiteral("Buat Pesanan Baru"));
        ui->stackAntrean->setCurrentWidget(ui->pageAntreanEmpty);
        ui->labelNotaTerpilih->setText(QStringLiteral("Belum ada nota dipilih"));
        ui->inputKodeNotaAksi->clear();
        return;
    }

    const QString rawStatus = ui->comboFilterStatus->currentText();
    const std::string statusFilter = rawStatus.startsWith(QStringLiteral("Status:"))
        ? "Semua"
        : rawStatus.toStdString();
    const std::string kataKunci = ui->inputCariNota->text().trimmed().toStdString();

    std::vector<PesananLaundry> hasil = filterPesanan(
        m_daftarPesanan, statusFilter, kataKunci, m_daftarPelanggan);
    if (ui->checkBelumLunas->isChecked()) {
        hasil = filterPesanan(hasil, "Belum Lunas", "", m_daftarPelanggan);
    }

    if (hasil.empty()) {
        ui->labelAntreanEmptyTitle->setText(QStringLiteral("Tidak ada nota yang cocok"));
        ui->labelAntreanEmptyDesc->setText(
            QStringLiteral("Tidak ditemukan pesanan sesuai kata kunci atau filter aktif. Reset filter untuk melihat semua antrean."));
        ui->btnResetFilterAntrean->setText(QStringLiteral("Reset Filter && Pencarian"));
        ui->stackAntrean->setCurrentWidget(ui->pageAntreanEmpty);
        return;
    }

    const QString prevSelectedKode = ui->inputKodeNotaAksi->text().trimmed().toUpper();

    ui->stackAntrean->setCurrentWidget(ui->pageAntreanTable);
    ui->tableAntrean->blockSignals(true);
    ui->tableAntrean->setRowCount(static_cast<int>(hasil.size()));

    int rowToSelect = 0;
    for (int i = 0; i < static_cast<int>(hasil.size()); ++i) {
        const PesananLaundry& item = hasil[i];
        const QString kodeNota = QString::fromStdString(item.kode_nota);
        if (kodeNota == prevSelectedKode) {
            rowToSelect = i;
        }

        auto* kodeItem = new QTableWidgetItem(kodeNota);
        kodeItem->setData(Qt::UserRole, kodeNota);
        QFont boldFont = kodeItem->font();
        boldFont.setBold(true);
        kodeItem->setFont(boldFont);
        kodeItem->setForeground(QColor(QStringLiteral("#0369A1")));
        ui->tableAntrean->setItem(i, 0, kodeItem);

        ui->tableAntrean->setCellWidget(
            i,
            1,
            buatSelPelangganDenganAvatar(
                namaPelangganUntukId(item.id_pelanggan),
                QString::fromStdString(item.id_pelanggan),
                warnaAvatarUntukIndex(i)));

        const QString layananStr = QString::fromStdString(item.jenis_layanan);
        ui->tableAntrean->setCellWidget(i, 2, buatBadgeSel(layananStr, rolePaket(layananStr)));

        auto* beratItem = new QTableWidgetItem(QStringLiteral("%1 kg").arg(formatAngkaDesimal(item.berat_kg, 1)));
        beratItem->setForeground(QColor(QStringLiteral("#334155")));
        ui->tableAntrean->setItem(i, 3, beratItem);

        auto* totalItem = new QTableWidgetItem(formatRupiah(item.total_harga));
        totalItem->setFont(boldFont);
        totalItem->setForeground(QColor(QStringLiteral("#0F172A")));
        ui->tableAntrean->setItem(i, 4, totalItem);

        const QString dlRole = item.sisa_jam_deadline <= 6 ? QStringLiteral("badgeAmber") : QStringLiteral("badgeNeutral");
        ui->tableAntrean->setCellWidget(
            i, 5, buatBadgeSel(QStringLiteral("%1 jam").arg(item.sisa_jam_deadline), dlRole));

        const QString statusStr = QString::fromStdString(item.status_cucian);
        ui->tableAntrean->setCellWidget(i, 6, buatBadgeSel(statusStr, roleStatusCucian(statusStr)));

        const QString bayarStr = QString::fromStdString(item.status_bayar);
        const QString bayarRole = bayarStr == QStringLiteral("Lunas")
            ? QStringLiteral("badgeSuccess")
            : QStringLiteral("badgeDanger");
        ui->tableAntrean->setCellWidget(i, 7, buatBadgeSel(bayarStr, bayarRole));
    }

    ui->tableAntrean->blockSignals(false);
    ui->tableAntrean->selectRow(rowToSelect);
    onBarisAntreanDipilih();
}

void MainWindow::renderStatistik() {
    if (m_simulasiError) {
        ui->stackStatistik->setCurrentWidget(ui->pageStatistikError);
        return;
    }

    if (m_daftarPesanan.empty()) {
        ui->stackStatistik->setCurrentWidget(ui->pageStatistikEmpty);
        return;
    }

    ui->stackStatistik->setCurrentWidget(ui->pageStatistikContent);

    double lunas = 0.0;
    double piutang = 0.0;
    int aktif = 0;
    double totalBerat = 0.0;
    double rataNota = 0.0;
    double persenLunas = 0.0;
    std::string plgTeraktif;

    hitungStatistikDanKas(
        m_daftarPesanan,
        m_daftarPelanggan,
        lunas,
        piutang,
        aktif,
        totalBerat,
        rataNota,
        persenLunas,
        plgTeraktif);

    const int jumlahLunas = static_cast<int>(std::count_if(
        m_daftarPesanan.begin(), m_daftarPesanan.end(), [](const PesananLaundry& p) {
            return p.status_bayar == "Lunas";
        }));
    const int jumlahBelumLunas = static_cast<int>(m_daftarPesanan.size()) - jumlahLunas;

    ui->labelPendapatanLunas->setText(formatRupiah(lunas));
    ui->labelSubLunas->setText(QStringLiteral("%1 nota sudah dibayar").arg(jumlahLunas));

    ui->labelTotalPiutang->setText(formatRupiah(piutang));
    ui->labelSubPiutang->setText(QStringLiteral("%1 nota belum lunas").arg(jumlahBelumLunas));

    ui->labelAntreanAktif->setText(QStringLiteral("%1 nota").arg(aktif));
    ui->labelTotalBerat->setText(QStringLiteral("%1 kg").arg(formatAngkaDesimal(totalBerat, 1)));
    ui->labelSubBerat->setText(QStringLiteral("Rata-rata nota: %1").arg(formatRupiah(rataNota)));

    ui->labelJumlahPelanggan->setText(QStringLiteral("%1 orang").arg(m_daftarPelanggan.size()));
    ui->labelPelangganTeraktif->setText(QStringLiteral("Teraktif: %1").arg(QString::fromStdString(plgTeraktif)));

    ui->labelRasioPelunasan->setText(QStringLiteral("%1%").arg(formatAngkaDesimal(persenLunas, 1)));
    ui->progressRasioLunas->setValue(qRound(persenLunas));

    std::vector<RekapLayanan> hasilRekap;
    hitungRekapLayanan(m_daftarPesanan, hasilRekap);

    ui->tableRekapLayanan->setRowCount(static_cast<int>(hasilRekap.size()) + 1);
    QVector<DonutSlice> slices;

    const double totalOmzet = lunas + piutang;
    for (int i = 0; i < static_cast<int>(hasilRekap.size()); ++i) {
        const RekapLayanan& r = hasilRekap[i];
        const QString layananStr = QString::fromStdString(r.jenis_layanan);

        ui->tableRekapLayanan->setCellWidget(i, 0, buatBadgeSel(layananStr, rolePaket(layananStr), Qt::AlignLeft | Qt::AlignVCenter));

        auto* notaItem = new QTableWidgetItem(QString::number(r.jumlah_pesanan));
        notaItem->setTextAlignment(Qt::AlignCenter);
        ui->tableRekapLayanan->setItem(i, 1, notaItem);

        auto* beratItem = new QTableWidgetItem(QStringLiteral("%1 kg").arg(formatAngkaDesimal(r.total_berat_kg, 1)));
        ui->tableRekapLayanan->setItem(i, 2, beratItem);

        auto* pendItem = new QTableWidgetItem(formatRupiah(r.total_pendapatan));
        QFont boldFont = pendItem->font();
        boldFont.setBold(true);
        pendItem->setFont(boldFont);
        ui->tableRekapLayanan->setItem(i, 3, pendItem);

        QString warnaBar = QStringLiteral("#0369A1");
        if (layananStr == QStringLiteral("Ekspres")) {
            warnaBar = QStringLiteral("#6D28D9");
        } else if (layananStr == QStringLiteral("Kilat")) {
            warnaBar = QStringLiteral("#B45309");
        }
        ui->tableRekapLayanan->setCellWidget(i, 4, buatSelKontribusi(r.persentase_omzet, warnaBar));

        slices.push_back(DonutSlice{layananStr, r.total_pendapatan, r.persentase_omzet, QColor(warnaBar)});
    }

    const int totalRow = static_cast<int>(hasilRekap.size());
    QFont totalFont = font();
    totalFont.setBold(true);

    auto makeTotalItem = [&](const QString& text, const QString& colorHex = QStringLiteral("#0F172A")) {
        auto* item = new QTableWidgetItem(text);
        item->setFont(totalFont);
        item->setForeground(QColor(colorHex));
        item->setBackground(QColor(QStringLiteral("#F8FAFC")));
        return item;
    };

    ui->tableRekapLayanan->setItem(totalRow, 0, makeTotalItem(QStringLiteral("TOTAL")));
    auto* totalNotaItem = makeTotalItem(QString::number(m_daftarPesanan.size()));
    totalNotaItem->setTextAlignment(Qt::AlignCenter);
    ui->tableRekapLayanan->setItem(totalRow, 1, totalNotaItem);
    ui->tableRekapLayanan->setItem(totalRow, 2, makeTotalItem(QStringLiteral("%1 kg").arg(formatAngkaDesimal(totalBerat, 1))));
    ui->tableRekapLayanan->setItem(totalRow, 3, makeTotalItem(formatRupiah(totalOmzet), QStringLiteral("#0369A1")));
    ui->tableRekapLayanan->setItem(totalRow, 4, makeTotalItem(QStringLiteral("100%")));

    m_donutChart->setSlices(slices, formatRupiah(totalOmzet));
}

QString MainWindow::namaPelangganUntukId(const std::string& idPelanggan) const {
    const auto it = std::find_if(m_daftarPelanggan.begin(), m_daftarPelanggan.end(), [&](const Pelanggan& p) {
        return p.id_pelanggan == idPelanggan;
    });
    if (it == m_daftarPelanggan.end()) {
        return QString::fromStdString(idPelanggan);
    }
    return QString::fromStdString(it->nama);
}

QString MainWindow::layananTerpilih() const {
    const int idx = ui->comboJenisLayanan->currentIndex();
    if (idx == 0) {
        return QStringLiteral("Ekspres");
    }
    if (idx == 1) {
        return QStringLiteral("Kilat");
    }
    return QStringLiteral("Reguler");
}

void MainWindow::pilihLayananDariTombol(int comboIndex) {
    ui->comboJenisLayanan->setCurrentIndex(comboIndex);
    renderPratinjauNota();
}

void MainWindow::tampilkanBanner(QFrame* banner, QLabel* label, const QString& state, const QString& teks) {
    banner->setProperty("feedbackState", state);
    label->setText(teks);
    banner->setVisible(true);
    repolishWidget(banner);
    repolishWidget(label);
}

void MainWindow::sembunyikanBanner(QFrame* banner) {
    banner->setVisible(false);
}

void MainWindow::updateTierCardHighlights() {
    const QString layanan = layananTerpilih();
    ui->btnPilihEkspres->setProperty("activeTier", layanan == QStringLiteral("Ekspres"));
    ui->btnPilihReguler->setProperty("activeTierOcean", layanan == QStringLiteral("Reguler"));
    ui->btnPilihKilat->setProperty("activeTierAmber", layanan == QStringLiteral("Kilat"));
    repolishWidget(ui->btnPilihEkspres);
    repolishWidget(ui->btnPilihReguler);
    repolishWidget(ui->btnPilihKilat);
}

QString MainWindow::formatRupiah(double nominal) {
    const long long bulat = llround(nominal);
    const QString digits = QString::number(qAbs(bulat));
    QString grouped;
    int count = 0;
    for (int i = digits.size() - 1; i >= 0; --i) {
        if (count > 0 && count % 3 == 0) {
            grouped.prepend('.');
        }
        grouped.prepend(digits.at(i));
        ++count;
    }
    return bulat < 0 ? QStringLiteral("-Rp%1").arg(grouped) : QStringLiteral("Rp%1").arg(grouped);
}

QString MainWindow::formatAngkaDesimal(double nilai, int desimal) {
    return QString::number(nilai, 'f', desimal).replace('.', ',');
}

QWidget* MainWindow::buatBadgeSel(const QString& teks, const QString& roleStyle, Qt::Alignment align) {
    auto* container = new QWidget();
    container->setAttribute(Qt::WA_TranslucentBackground);
    auto* layout = new QHBoxLayout(container);
    layout->setContentsMargins(6, 4, 6, 4);
    layout->setAlignment(align);

    auto* badge = new QLabel(teks, container);
    badge->setProperty("role", roleStyle);
    badge->setAlignment(Qt::AlignCenter);
    badge->setSizePolicy(QSizePolicy::Minimum, QSizePolicy::Fixed);
    layout->addWidget(badge);
    return container;
}

QWidget* MainWindow::buatSelPelangganDenganAvatar(const QString& nama, const QString& subteks, const QString& warnaBg) {
    auto* container = new QWidget();
    container->setAttribute(Qt::WA_TranslucentBackground);
    auto* row = new QHBoxLayout(container);
    row->setContentsMargins(6, 4, 6, 4);
    row->setSpacing(10);

    auto* avatar = new QLabel(inisialNama(nama), container);
    avatar->setFixedSize(32, 32);
    avatar->setAlignment(Qt::AlignCenter);
    avatar->setStyleSheet(QStringLiteral(
        "background-color: %1; color: #FFFFFF; border-radius: 16px; font-size: 11px; font-weight: 700;")
        .arg(warnaBg));
    row->addWidget(avatar);

    auto* textCol = new QVBoxLayout();
    textCol->setContentsMargins(0, 0, 0, 0);
    textCol->setSpacing(1);

    auto* nameLbl = new QLabel(nama, container);
    nameLbl->setStyleSheet(QStringLiteral("color: #0F172A; font-size: 13px; font-weight: 600;"));
    textCol->addWidget(nameLbl);

    if (!subteks.isEmpty()) {
        auto* subLbl = new QLabel(subteks, container);
        subLbl->setStyleSheet(QStringLiteral("color: #475569; font-size: 11px; font-weight: 500;"));
        textCol->addWidget(subLbl);
    }

    row->addLayout(textCol);
    row->addStretch();
    return container;
}

QWidget* MainWindow::buatSelKontribusi(double persen, const QString& warnaBar) {
    auto* container = new QWidget();
    container->setAttribute(Qt::WA_TranslucentBackground);
    auto* row = new QHBoxLayout(container);
    row->setContentsMargins(6, 6, 6, 6);
    row->setSpacing(10);

    auto* bar = new QProgressBar(container);
    bar->setRange(0, 100);
    bar->setValue(qBound(0, qRound(persen), 100));
    bar->setTextVisible(false);
    bar->setFixedHeight(8);
    bar->setStyleSheet(QStringLiteral(
        "QProgressBar { background-color: #E2E8F0; border: none; border-radius: 4px; }"
        "QProgressBar::chunk { background-color: %1; border-radius: 4px; }")
        .arg(warnaBar));
    row->addWidget(bar, 1);

    auto* pctLabel = new QLabel(QStringLiteral("%1%").arg(formatAngkaDesimal(persen, 1)), container);
    pctLabel->setMinimumWidth(46);
    pctLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    pctLabel->setStyleSheet(QStringLiteral("color: #0F172A; font-size: 12px; font-weight: 700;"));
    row->addWidget(pctLabel);
    return container;
}
