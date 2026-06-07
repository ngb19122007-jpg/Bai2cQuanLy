#include "cQuanLy.h"
#include <iostream>
#include <iomanip>

int main() {
    cQuanLy quanLy;
    quanLy.nhapDanhSach();

    std::cout << "\n===== Ket qua =====" << std::endl;
    std::cout << "Tong so giao dich Dat: " << quanLy.demGiaoDichDat() << std::endl;
    std::cout << "Tong so giao dich Nha pho: " << quanLy.demGiaoDichNhaPho() << std::endl;
    std::cout << "Tong so giao dich Chung cu: " << quanLy.demGiaoDichChungCu() << std::endl;

    double tbChungCu = quanLy.trungBinhThanhTienChungCu();
    if (quanLy.demGiaoDichChungCu() > 0) {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Trung binh thanh tien giao dich Chung cu: " << tbChungCu << std::endl;
    } else {
        std::cout << "Khong co giao dich Chung cu de tinh trung binh." << std::endl;
    }

    auto topNhaPho = quanLy.nhaPhoCaoNhat();
    if (topNhaPho) {
        std::cout << "\nGiao dich Nha pho co thanh tien cao nhat:" << std::endl;
        std::vector<std::shared_ptr<GiaoDich>> list{topNhaPho};
        quanLy.xuatDanhSach(list);
    } else {
        std::cout << "Khong co giao dich Nha pho." << std::endl;
    }

    std::cout << "\nDanh sach cac giao dich thang 12 nam 2024:" << std::endl;
    auto ds12_2024 = quanLy.danhSachThangNam(12, 2024);
    quanLy.xuatDanhSach(ds12_2024);

    return 0;
}

