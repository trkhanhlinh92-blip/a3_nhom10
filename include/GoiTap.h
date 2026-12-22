#ifndef GOITAP_H
#define GOITAP_H

#include "NgayThang.h"
#include <string>

// Lop truu tuong goc (Muc 1)
class GoiTap {
protected:
    std::string tenGoi;
    double giaCoBan;

public:
    GoiTap(std::string ten, double giaCB);
    virtual ~GoiTap() = default;

    std::string getTenGoi() const { return tenGoi; }

    virtual double giaGoi() const = 0;
    virtual std::string quyenLoi() const = 0;
    virtual bool choPhepDungDichVu(const std::string& dichVu) const = 0;
    virtual NgayThang tinhNgayHetHan(const NgayThang& ngayBatDau) const = 0;
    virtual int soThangTichLuy() const = 0;
    // Cap goi: 0=Theo buoi, 1=Thang, 2=Nam, 3=Nam VIP (dung khi gia han)
    virtual int capDo() const = 0;

    // Goi theo thoi han mac dinh khong gioi han buoi
    virtual bool conBuoi() const { return true; }
    virtual bool truMotBuoi() { return true; }
    virtual int getSoBuoiConLai() const { return -1; }
    virtual void datSoBuoiConLai(int /*soBuoi*/) {}
};

// Muc 2: GoiThang -> GoiTap
class GoiThang : public GoiTap {
protected:
    int soThang;

public:
    explicit GoiThang(int soThang);

    int getSoThang() const { return soThang; }

    double giaGoi() const override;
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;
    NgayThang tinhNgayHetHan(const NgayThang& ngayBatDau) const override;
    int soThangTichLuy() const override { return soThang; }    
    int capDo() const override { return 1; }

protected:
    GoiThang(std::string ten, double giaCB, int soThang);
};

// Muc 3: GoiNam -> GoiThang
class GoiNam : public GoiThang {
protected:
    int soNam;

public:
    explicit GoiNam(int soNam = 1);
    int capDo() const override { return 2; }

    double giaGoi() const override;
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;

protected:
    GoiNam(std::string ten, double giaCB, int soNam);
};

// Muc 4: GoiNamVIP -> GoiNam
class GoiNamVIP : public GoiNam {
private:
    std::string maTuRieng;

public:
    GoiNamVIP(int soNam, std::string maTu);    
    int capDo() const override { return 3; }

    std::string getMaTuRieng() const { return maTuRieng; }

    double giaGoi() const override;
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;
};

// Nhanh rieng: GoiTheoBuoi -> GoiTap
class GoiTheoBuoi : public GoiTap {
private:
    int tongSoBuoi;
    int soBuoiConLai;
    int hanSuDungNgay;

public:
    explicit GoiTheoBuoi(int soBuoi, int hanNgay = 60);

    double giaGoi() const override;
    std::string quyenLoi() const override;
    bool choPhepDungDichVu(const std::string& dichVu) const override;
    NgayThang tinhNgayHetHan(const NgayThang& ngayBatDau) const override;
    int soThangTichLuy() const override { return 0; }    
    int capDo() const override { return 0; }

    bool conBuoi() const override { return soBuoiConLai > 0; }
    bool truMotBuoi() override;
    int getSoBuoiConLai() const override { return soBuoiConLai; }
    void datSoBuoiConLai(int soBuoi) override;
};

#endif
