#include "HuanLuyenVien.h"
#include <iostream>
#include <utility>

HuanLuyenVien::HuanLuyenVien(std::string ma, std::string ten, std::string cm)
    : maHLV(std::move(ma)), hoTen(std::move(ten)), chuyenMon(std::move(cm)) {}

LichTap::LichTap(std::string mHV, std::string tHV, std::string mHLV,
                 std::string tHLV, NgayThang ngay, std::string ca)
    : maHV(std::move(mHV)), tenHV(std::move(tHV)), maHLV(std::move(mHLV)),
      tenHLV(std::move(tHLV)), ngayTap(ngay), caTap(std::move(ca)) {}

void LichTap::hienThi() const {
    std::cout << "  - Ngay: " << ngayTap << " | Ca: " << caTap
              << " | HLV: " << tenHLV << " (" << maHLV << ")"
              << " | Hoi vien: " << tenHV << " (" << maHV << ")\n";
}
