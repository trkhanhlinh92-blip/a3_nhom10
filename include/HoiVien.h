#ifndef HOIVIEN_H
#define HOIVIEN_H

#include "GoiTap.h"
#include "NgayThang.h"
#include <memory>
#include <string>

// Muc 1: HoiVien (truu tuong)
class HoiVien {
protected:
    std::string maHV;
    std::string hoTen;
    std::string sdt;
    bool laSinhVien;
    int soThangTichLuy;
    std::unique_ptr<GoiTap> goiHienTai;
    NgayThang ngayHetHan;

public:
    HoiVien(std::string ma, std::string ten, std::string soDT, bool isSV,
            int thangTichLuy, std::unique_ptr<GoiTap> goi, NgayThang hetHan);
    virtual ~HoiVien() = default;

    std::string getMaHV() const { return maHV; }
    std::string getHoTen() const { return hoTen; }
    std::string getSDT() const { return sdt; }
    bool isSinhVien() const { return laSinhVien; }
    int getSoThangTichLuy() const { return soThangTichLuy; }
    const GoiTap* getGoiHienTai() const { return goiHienTai.get(); }
    NgayThang getNgayHetHan() const { return ngayHetHan; }

    void capNhatGoi(std::unique_ptr<GoiTap> goiMoi, const NgayThang& hetHanMoi);
    std::unique_ptr<GoiTap> layQuyenSoHuuGoi();

    bool conHanVaoNgay(const NgayThang& ngay) const;
    long long soNgayConLai(const NgayThang& ngay) const;
    bool conBuoiTap() const;
    bool truMotBuoiTap();

    virtual std::string loaiHoiVien() const = 0;
    virtual double tiLeGiamThanThiet() const = 0;
    virtual std::string quyenLoi() const = 0;
    virtual bool choPhepDungDichVu(const std::string& dichVu) const;
};

// Muc 2: HoiVienThuong -> HoiVien
class HoiVienThuong : public HoiVien {
public:
    HoiVienThuong(std::string ma, std::string ten, std::string soDT, bool isSV,
                  int thangTichLuy, std::unique_ptr<GoiTap> goi, NgayThang hetHan);

    std::string loaiHoiVien() const override { return "Hoi vien thuong"; }
    double tiLeGiamThanThiet() const override { return 0.0; }
    std::string quyenLoi() const override;
};

// Muc 3: HoiVienThanThiet -> HoiVienThuong (tu 12 thang tich luy tro len)
class HoiVienThanThiet : public HoiVienThuong {
public:
    HoiVienThanThiet(std::string ma, std::string ten, std::string soDT, bool isSV,
                     int thangTichLuy, std::unique_ptr<GoiTap> goi, NgayThang hetHan);

    std::string loaiHoiVien() const override { return "Hoi vien than thiet"; }
    double tiLeGiamThanThiet() const override { return 0.05; }
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;
};

#endif
