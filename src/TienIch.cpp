#include "TienIch.h"

#include <cctype>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>

namespace {

bool laNamNhuan(int nam) {
    return (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
}

int soNgayTrongThang(int thang, int nam) {
    switch (thang) {
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            return 31;
        case 4: case 6: case 9: case 11:
            return 30;
        case 2:
            return laNamNhuan(nam) ? 29 : 28;
        default:
            return 0;
    }
}

std::string vietHoaChuoi(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return s;
}

} // namespace

std::string catKhoangTrang(const std::string& s) {
    std::size_t batDau = 0;
    while (batDau < s.size() &&
           std::isspace(static_cast<unsigned char>(s[batDau]))) {
        ++batDau;
    }
    std::size_t ketThuc = s.size();
    while (ketThuc > batDau &&
           std::isspace(static_cast<unsigned char>(s[ketThuc - 1]))) {
        --ketThuc;
    }
    return s.substr(batDau, ketThuc - batDau);
}

std::string nhapChuoiKhongRong(const std::string& thongBao) {
    while (true) {
        std::cout << thongBao;
        std::string dong;
        if (!std::getline(std::cin, dong)) {
            std::cout << "\nKet thuc luong nhap.\n";
            std::exit(0);
        }
        dong = catKhoangTrang(dong);
        if (!dong.empty()) {
            return dong;
        }
        std::cout << "  [!] Khong duoc de trong. Vui long nhap lai!\n";
    }
}

int nhapSoNguyen(const std::string& thongBao, int minVal, int maxVal) {
    while (true) {
        std::cout << thongBao;
        std::string dong;
        if (!std::getline(std::cin, dong)) {
            std::cout << "\nKet thuc luong nhap.\n";
            std::exit(0);
        }
        dong = catKhoangTrang(dong);
        if (dong.empty()) {
            std::cout << "  [!] Du lieu rong. Vui long nhap so trong khoang ["
                      << minVal << ".." << maxVal << "]!\n";
            continue;
        }
        try {
            std::size_t viTri = 0;
            int giaTri = std::stoi(dong, &viTri);
            if (viTri != dong.size()) {
                std::cout << "  [!] Nhap sai dinh dang so (co ky tu la). Vui long nhap lai!\n";
                continue;
            }
            if (giaTri < minVal || giaTri > maxVal) {
                std::cout << "  [!] Gia tri ngoai pham vi [" << minVal
                          << ".." << maxVal << "]. Nhap lai!\n";
                continue;
            }
            return giaTri;
        } catch (const std::exception&) {
            std::cout << "  [!] Vui long nhap mot so nguyen hop le!\n";
        }
    }
}

bool nhapCoKhong(const std::string& thongBao) {
    while (true) {
        std::string traLoi = vietHoaChuoi(nhapChuoiKhongRong(thongBao));
        if (traLoi == "Y" || traLoi == "YES" || traLoi == "CO" || traLoi == "1") {
            return true;
        }
        if (traLoi == "N" || traLoi == "NO" || traLoi == "KHONG" || traLoi == "0") {
            return false;
        }
        std::cout << "  [!] Vui long nhap Y/N (hoac 1/0)!\n";
    }
}

NgayThang nhapNgay(const std::string& thongBao) {
    std::cout << thongBao << "\n";
    while (true) {
        int d = nhapSoNguyen("  + Ngay (1-31): ", 1, 31);
        int m = nhapSoNguyen("  + Thang (1-12): ", 1, 12);
        int y = nhapSoNguyen("  + Nam (2000-2100): ", 2000, 2100);
        if (d > soNgayTrongThang(m, y)) {
            std::cout << "  [!] Ngay " << d << "/" << m << "/" << y
                      << " khong ton tai tren lich. Vui long nhap lai ngay!\n";
            continue;
        }
        try {
            return NgayThang(d, m, y);
        } catch (const std::exception& e) {
            std::cout << "  [!] " << e.what() << " Vui long nhap lai ngay!\n";
        }
    }
}
