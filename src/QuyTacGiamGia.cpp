#include "QuyTacGiamGia.h"
#include <algorithm>
#include <stdexcept>

std::unique_ptr<QuyTacGiamGia> QuyTacGiamGia::taoQuyTac(int maKhuyenMai) {
    switch (maKhuyenMai) {
        case 0: return std::make_unique<KhongGiamGia>();
        case 1: return std::make_unique<GiamGiaHanSom>();
        case 2: return std::make_unique<GiamGioiThieuBan>();
        case 3: return std::make_unique<GiamSinhVien>();
        default:
            throw std::invalid_argument("Ma khuyen mai khong hop le (chon 0-3)!");
    }
}

double KhongGiamGia::tinhTienGiam(double /*giaGoc*/) const {
    return 0.0;
}

double GiamGiaHanSom::tinhTienGiam(double giaGoc) const {
    return giaGoc * 0.10;
}

double GiamGioiThieuBan::tinhTienGiam(double giaGoc) const {
    return std::min(150000.0, giaGoc);
}

double GiamSinhVien::tinhTienGiam(double giaGoc) const {
    return giaGoc * 0.15;
}
