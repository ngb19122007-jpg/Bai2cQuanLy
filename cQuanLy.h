#ifndef CQUANLY_H
#define CQUANLY_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>

class GiaoDich {
protected:
    std::string ma;
    std::string ngay;
    double donGia;
    double dienTich;

public:
    GiaoDich();
    virtual ~GiaoDich();

    virtual void nhap();
    virtual void xuat() const;
    virtual double thanhTien() const = 0;
    virtual std::string loaiGiaoDich() const = 0;
    bool isThangNam(int thang, int nam) const;
};

class GiaoDichDat : public GiaoDich {
private:
    std::string loaiDat;

public:
    GiaoDichDat();
    void nhap() override;
    void xuat() const override;
    double thanhTien() const override;
    std::string loaiGiaoDich() const override;
};

class GiaoDichNhaPho : public GiaoDich {
private:
    std::string loaiNha;
    std::string diaChi;

public:
    GiaoDichNhaPho();
    void nhap() override;
    void xuat() const override;
    double thanhTien() const override;
    std::string loaiGiaoDich() const override;
};

class GiaoDichChungCu : public GiaoDich {
private:
    std::string maCanHo;
    int viTriTang;

public:
    GiaoDichChungCu();
    void nhap() override;
    void xuat() const override;
    double thanhTien() const override;
    std::string loaiGiaoDich() const override;
};

class cQuanLy {
private:
    std::vector<std::shared_ptr<GiaoDich>> ds;

public:
    void nhapDanhSach();
    void themGiaoDich(const std::shared_ptr<GiaoDich>& gd);
    int demGiaoDichDat() const;
    int demGiaoDichNhaPho() const;
    int demGiaoDichChungCu() const;
    double trungBinhThanhTienChungCu() const;
    std::shared_ptr<GiaoDichNhaPho> nhaPhoCaoNhat() const;
    std::vector<std::shared_ptr<GiaoDich>> danhSachThangNam(int thang, int nam) const;
    void xuatDanhSach(const std::vector<std::shared_ptr<GiaoDich>>& list) const;
    void xuatTatCa() const;
};

#endif // CQUANLY_H
