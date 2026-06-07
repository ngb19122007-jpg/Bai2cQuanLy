#include "cQuanLy.h"
#include <iomanip>
#include <limits>
#include <sstream>

GiaoDich::GiaoDich()
    : ma(), ngay(), donGia(0), dienTich(0) {}

GiaoDich::~GiaoDich() {}

void GiaoDich::nhap() {
    std::cout << "Nhap ma giao dich: ";
    std::getline(std::cin, ma);
    std::cout << "Nhap ngay giao dich (dd/mm/yyyy): ";
    std::getline(std::cin, ngay);
    std::cout << "Nhap don gia: ";
    std::cin >> donGia;
    std::cout << "Nhap dien tich: ";
    std::cin >> dienTich;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void GiaoDich::xuat() const {
    std::cout << std::left << std::setw(15) << ma
              << std::setw(15) << ngay
              << std::setw(12) << donGia
              << std::setw(12) << dienTich;
}

bool GiaoDich::isThangNam(int thang, int nam) const {
    std::istringstream ss(ngay);
    int d = 0, m = 0, y = 0;
    char sep1 = '/', sep2 = '/';
    ss >> d >> sep1 >> m >> sep2 >> y;
    return m == thang && y == nam;
}

GiaoDichDat::GiaoDichDat()
    : GiaoDich(), loaiDat() {}

void GiaoDichDat::nhap() {
    std::cout << "--- Nhap giao dich Dat ---\n";
    GiaoDich::nhap();
    std::cout << "Nhap loai dat (A/B/C): ";
    std::getline(std::cin, loaiDat);
}

void GiaoDichDat::xuat() const {
    GiaoDich::xuat();
    std::cout << std::setw(12) << loaiDat
              << std::setw(15) << "-"
              << std::setw(15) << "-"
              << std::setw(12) << thanhTien() << '\n';
}

double GiaoDichDat::thanhTien() const {
    if (loaiDat == "A" || loaiDat == "a") {
        return dienTich * donGia * 1.5;
    }
    return dienTich * donGia;
}

std::string GiaoDichDat::loaiGiaoDich() const {
    return "Dat";
}

GiaoDichNhaPho::GiaoDichNhaPho()
    : GiaoDich(), loaiNha(), diaChi() {}

void GiaoDichNhaPho::nhap() {
    std::cout << "--- Nhap giao dich Nha pho ---\n";
    GiaoDich::nhap();
    std::cout << "Nhap loai nha (cao cap/thuong): ";
    std::getline(std::cin, loaiNha);
    std::cout << "Nhap dia chi: ";
    std::getline(std::cin, diaChi);
}

void GiaoDichNhaPho::xuat() const {
    GiaoDich::xuat();
    std::cout << std::setw(12) << loaiNha
              << std::setw(15) << diaChi
              << std::setw(12) << thanhTien() << '\n';
}

double GiaoDichNhaPho::thanhTien() const {
    if (loaiNha == "cao cap" || loaiNha == "Cao cap" || loaiNha == "CAO CAP") {
        return dienTich * donGia;
    }
    return dienTich * donGia * 0.9;
}

std::string GiaoDichNhaPho::loaiGiaoDich() const {
    return "NhaPho";
}

GiaoDichChungCu::GiaoDichChungCu()
    : GiaoDich(), maCanHo(), viTriTang(0) {}

void GiaoDichChungCu::nhap() {
    std::cout << "--- Nhap giao dich Chung cu ---\n";
    GiaoDich::nhap();
    std::cout << "Nhap ma can ho: ";
    std::getline(std::cin, maCanHo);
    std::cout << "Nhap vi tri tang: ";
    std::cin >> viTriTang;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void GiaoDichChungCu::xuat() const {
    GiaoDich::xuat();
    std::cout << std::setw(12) << maCanHo
              << std::setw(15) << viTriTang
              << std::setw(12) << thanhTien() << '\n';
}

double GiaoDichChungCu::thanhTien() const {
    if (viTriTang == 1) {
        return dienTich * donGia * 2.0;
    }
    if (viTriTang >= 15) {
        return dienTich * donGia * 1.2;
    }
    return dienTich * donGia;
}

std::string GiaoDichChungCu::loaiGiaoDich() const {
    return "ChungCu";
}

void cQuanLy::nhapDanhSach() {
    std::cout << "Nhap so luong giao dich Dat: ";
    int nDat = 0;
    std::cin >> nDat;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    for (int i = 0; i < nDat; ++i) {
        auto gd = std::make_shared<GiaoDichDat>();
        gd->nhap();
        themGiaoDich(gd);
    }

    std::cout << "\nNhap so luong giao dich Nha pho: ";
    int nNha = 0;
    std::cin >> nNha;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    for (int i = 0; i < nNha; ++i) {
        auto gd = std::make_shared<GiaoDichNhaPho>();
        gd->nhap();
        themGiaoDich(gd);
    }

    std::cout << "\nNhap so luong giao dich Chung cu: ";
    int nChungCu = 0;
    std::cin >> nChungCu;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    for (int i = 0; i < nChungCu; ++i) {
        auto gd = std::make_shared<GiaoDichChungCu>();
        gd->nhap();
        themGiaoDich(gd);
    }
}

void cQuanLy::themGiaoDich(const std::shared_ptr<GiaoDich>& gd) {
    ds.push_back(gd);
}

int cQuanLy::demGiaoDichDat() const {
    int dem = 0;
    for (const auto& gd : ds) {
        if (gd->loaiGiaoDich() == "Dat") {
            ++dem;
        }
    }
    return dem;
}

int cQuanLy::demGiaoDichNhaPho() const {
    int dem = 0;
    for (const auto& gd : ds) {
        if (gd->loaiGiaoDich() == "NhaPho") {
            ++dem;
        }
    }
    return dem;
}

int cQuanLy::demGiaoDichChungCu() const {
    int dem = 0;
    for (const auto& gd : ds) {
        if (gd->loaiGiaoDich() == "ChungCu") {
            ++dem;
        }
    }
    return dem;
}

double cQuanLy::trungBinhThanhTienChungCu() const {
    double tong = 0;
    int dem = 0;
    for (const auto& gd : ds) {
        if (gd->loaiGiaoDich() == "ChungCu") {
            tong += gd->thanhTien();
            ++dem;
        }
    }
    return dem == 0 ? 0.0 : tong / dem;
}

std::shared_ptr<GiaoDichNhaPho> cQuanLy::nhaPhoCaoNhat() const {
    std::shared_ptr<GiaoDichNhaPho> top = nullptr;
    double maxTien = 0;
    for (const auto& gd : ds) {
        if (auto nha = std::dynamic_pointer_cast<GiaoDichNhaPho>(gd)) {
            double tien = nha->thanhTien();
            if (top == nullptr || tien > maxTien) {
                top = nha;
                maxTien = tien;
            }
        }
    }
    return top;
}

std::vector<std::shared_ptr<GiaoDich>> cQuanLy::danhSachThangNam(int thang, int nam) const {
    std::vector<std::shared_ptr<GiaoDich>> result;
    for (const auto& gd : ds) {
        if (gd->isThangNam(thang, nam)) {
            result.push_back(gd);
        }
    }
    return result;
}

void cQuanLy::xuatDanhSach(const std::vector<std::shared_ptr<GiaoDich>>& list) const {
    if (list.empty()) {
        std::cout << "Khong co giao dich nao." << std::endl;
        return;
    }

    std::cout << std::left << std::setw(15) << "Ma"
              << std::setw(15) << "Ngay"
              << std::setw(12) << "Don gia"
              << std::setw(12) << "Dien tich"
              << std::setw(12) << "Loai"
              << std::setw(15) << "Dia chi/Can ho"
              << std::setw(12) << "Tang"
              << std::setw(12) << "Thanh tien" << '\n';

    std::cout << std::string(105, '-') << '\n';
    for (const auto& gd : list) {
        if (auto dat = std::dynamic_pointer_cast<GiaoDichDat>(gd)) {
            dat->xuat();
        } else if (auto nha = std::dynamic_pointer_cast<GiaoDichNhaPho>(gd)) {
            nha->xuat();
        } else if (auto chung = std::dynamic_pointer_cast<GiaoDichChungCu>(gd)) {
            chung->xuat();
        }
    }
}

void cQuanLy::xuatTatCa() const {
    xuatDanhSach(ds);
}
