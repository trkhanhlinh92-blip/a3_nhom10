#ifndef QUYTACGIAMGIA_H
#define QUYTACGIAMGIA_H

#include <memory>
#include <string>

// Mau thiet ke Strategy
class QuyTacGiamGia {
public:
    virtual ~QuyTacGiamGia() = default;
    virtual std::string tenQuyTac() const = 0;
    virtual double tinhTienGiam(double giaGoc) const = 0;

    // maKhuyenMai: 0=Khong giam, 1=Gia han som, 2=Gioi thieu ban, 3=Sinh vien
    static std::unique_ptr<QuyTacGiamGia> taoQuyTac(int maKhuyenMai);
};

class KhongGiamGia : public QuyTacGiamGia {
public:
    std::string tenQuyTac() const override { return "Khong giam gia"; }
    double tinhTienGiam(double giaGoc) const override;
};

class GiamGiaHanSom : public QuyTacGiamGia {
public:
    std::string tenQuyTac() const override { return "Gia han som (giam 10%)"; }
    double tinhTienGiam(double giaGoc) const override;
};

class GiamGioiThieuBan : public QuyTacGiamGia {
public:
    std::string tenQuyTac() const override { return "Gioi thieu ban (giam 150.000 VND)"; }
    double tinhTienGiam(double giaGoc) const override;
};

class GiamSinhVien : public QuyTacGiamGia {
public:
    std::string tenQuyTac() const override { return "Uu dai sinh vien (giam 15%)"; }
    double tinhTienGiam(double giaGoc) const override;
};

#endif
