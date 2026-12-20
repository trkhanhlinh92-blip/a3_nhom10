#ifndef HUANLUYENVIEN_H
#define HUANLUYENVIEN_H

#include "NgayThang.h"
#include <string>

class HuanLuyenVien {
private:
    std::string maHLV;
    std::string hoTen;
    std::string chuyenMon;

public:
    HuanLuyenVien(std::string ma, std::string ten, std::string cm);

    std::string getMaHLV() const { return maHLV; }
    std::string getHoTen() const { return hoTen; }
    std::string getChuyenMon() const { return chuyenMon; }
};

class LichTap {
private:
    std::string maHV;
    std::string tenHV;
    std::string maHLV;
    std::string tenHLV;
    NgayThang ngayTap;
    std::string caTap;

public:
    LichTap(std::string mHV, std::string tHV, std::string mHLV,
            std::string tHLV, NgayThang ngay, std::string ca);

    std::string getMaHV() const { return maHV; }
    std::string getMaHLV() const { return maHLV; }
    NgayThang getNgayTap() const { return ngayTap; }
    std::string getCaTap() const { return caTap; }
    void hienThi() const;
};

#endif
