#include "PhongGym.h"
#include "TienIch.h"

#include <cctype>
#include <exception>
#include <iostream>
#include <string>

namespace {

std::string vietHoa(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    }
    return s;
}

void chonThongTinGoiVaKM(int& loaiGoi, int& thamSo, std::string& maTu, int& maKM) {
    std::cout << "Chon loai goi tap:\n"
              << "  1. Goi Thang (400.000 VND/thang)\n"
              << "  2. Goi Nam (3.600.000 VND/nam - giam 25% + Xong hoi)\n"
              << "  3. Goi Nam VIP (6.000.000 VND/nam - Goi Nam + HLV + Tu rieng)\n"
              << "  4. Goi Theo Buoi (60.000 VND/buoi, han 60 ngay)\n";
    loaiGoi = nhapSoNguyen("Nhap loai goi (1-4): ", 1, 4);

    thamSo = 1;
    maTu.clear();
    if (loaiGoi == 1) {
        thamSo = nhapSoNguyen("Nhap so thang dang ky (1-11): ", 1, 11);
    } else if (loaiGoi == 2) {
        thamSo = nhapSoNguyen("Nhap so nam dang ky (1-5): ", 1, 5);
    } else if (loaiGoi == 3) {
        thamSo = nhapSoNguyen("Nhap so nam dang ky (1-5): ", 1, 5);
        maTu = vietHoa(nhapChuoiKhongRong("Nhap ma tu do rieng cap cho VIP (vd: T02): "));
    } else if (loaiGoi == 4) {
        thamSo = nhapSoNguyen("Nhap so buoi mua (1-50): ", 1, 50);
    }

    std::cout << "Chon chuong trinh khuyen mai:\n"
              << "  0. Khong ap dung\n"
              << "  1. Gia han som (giam 10% - chi khi gia han truoc ngay het han)\n"
              << "  2. Gioi thieu ban (giam 150.000 VND)\n"
              << "  3. Uu dai sinh vien (giam 15% - chi danh cho sinh vien)\n";
    maKM = nhapSoNguyen("Nhap ma khuyen mai (0-3): ", 0, 3);
}

void xuLyDangKy(PhongGym& gym) {
    std::cout << "\n--- 1. DANG KY HOI VIEN VA GOI TAP ---\n";
    std::string maHV = vietHoa(nhapChuoiKhongRong("Nhap ma hoi vien (vd: HV05): "));
    std::string hoTen = nhapChuoiKhongRong("Nhap ho ten hoi vien: ");
    std::string sdt = nhapChuoiKhongRong("Nhap so dien thoai: ");
    bool laSV = nhapCoKhong("La sinh vien? (Y/N): ");
    NgayThang ngayDK = nhapNgay("Nhap ngay dang ky:");

    int loaiGoi = 1;
    int thamSo = 1;
    int maKM = 0;
    std::string maTu;
    chonThongTinGoiVaKM(loaiGoi, thamSo, maTu, maKM);

    gym.dangKyHoiVien(maHV, hoTen, sdt, laSV, ngayDK, loaiGoi, thamSo, maTu, maKM);
}

void xuLyGiaHan(PhongGym& gym) {
    std::cout << "\n--- 2. GIA HAN GOI TAP ---\n";
    gym.hienThiDanhSachHoiVien();
    std::string maHV = vietHoa(nhapChuoiKhongRong("Nhap ma hoi vien can gia han: "));
    NgayThang ngayGH = nhapNgay("Nhap ngay thuc hien gia han:");

    int loaiGoi = 1;
    int thamSo = 1;
    int maKM = 0;
    std::string maTu;
    chonThongTinGoiVaKM(loaiGoi, thamSo, maTu, maKM);

    gym.giaHanGoi(maHV, ngayGH, loaiGoi, thamSo, maTu, maKM);
}

void xuLyVaoCong(PhongGym& gym) {
    std::cout << "\n--- 3. KIEM TRA QUET THE VAO CONG ---\n";
    gym.hienThiDanhSachHoiVien();
    std::string maHV = vietHoa(nhapChuoiKhongRong("Quet ma the hoi vien: "));
    NgayThang ngayHienTai = nhapNgay("Nhap ngay hien tai:");
    std::cout << "Chon dich vu muon su dung:\n"
              << "  1. CO_BAN (Khu vuc co ban: may tap, cardio)\n"
              << "  2. XONG_HOI (Phong xong hoi)\n"
              << "  3. HLV (Huan luyen vien ca nhan)\n"
              << "  4. TU_RIENG (Tu do rieng VIP)\n";
    int chonDV = nhapSoNguyen("Nhap dich vu (1-4): ", 1, 4);
    std::string tenDV = (chonDV == 1) ? "CO_BAN"
                       : (chonDV == 2) ? "XONG_HOI"
                       : (chonDV == 3) ? "HLV"
                                       : "TU_RIENG";

    gym.kiemTraVaoCong(maHV, ngayHienTai, tenDV);
}

void xuLyDatLichHLV(PhongGym& gym) {
    std::cout << "\n--- 4. DAT LICH HUAN LUYEN VIEN CA NHAN ---\n";
    gym.hienThiDanhSachHoiVien();
    std::string maHV = vietHoa(nhapChuoiKhongRong("Nhap ma hoi vien: "));
    gym.hienThiDanhSachHLV();
    std::string maHLV = vietHoa(nhapChuoiKhongRong("Nhap ma HLV muon dat (vd: HLV01): "));
    NgayThang ngayHienTai = nhapNgay("Nhap ngay hien tai:");
    NgayThang ngayTap = nhapNgay("Nhap ngay tap:");
    std::cout << "Chon ca tap:\n"
              << "  1. Sang (07:00 - 09:00)\n"
              << "  2. Chieu (14:00 - 16:00)\n"
              << "  3. Toi (18:00 - 20:00)\n";
    int chonCa = nhapSoNguyen("Nhap ca tap (1-3): ", 1, 3);
    std::string caTap = (chonCa == 1) ? "Sang (07:00 - 09:00)"
                       : (chonCa == 2) ? "Chieu (14:00 - 16:00)"
                                       : "Toi (18:00 - 20:00)";

    gym.datLichHLV(maHV, maHLV, ngayTap, caTap, ngayHienTai);
}

void xuLyBaoCaoDoanhThu(PhongGym& gym) {
    gym.baoCaoDoanhThu();
}

void xuLyHoiVienSapHetHan(PhongGym& gym) {
    std::cout << "\n--- 6. DANH SACH HOI VIEN SAP HET HAN ---\n";
    NgayThang ngayHienTai = nhapNgay("Nhap ngay kiem tra hien tai:");
    int nguong = nhapSoNguyen("So ngay canh bao truoc (1-60, goi y 7): ", 1, 60);
    gym.danhSachSapHetHan(ngayHienTai, nguong);
}

void inMenu() {
    std::cout << "\n========================================\n"
              << "   QUAN LY PHONG GYM & GOI HOI VIEN\n"
              << "========================================\n"
              << "  1. Dang ky hoi vien moi\n"
              << "  2. Gia han goi tap\n"
              << "  3. Kiem tra quet the vao cong\n"
              << "  4. Dat lich HLV ca nhan\n"
              << "  5. Bao cao doanh thu\n"
              << "  6. Danh sach hoi vien sap het han\n"
              << "  0. Thoat\n"
              << "========================================\n";
}

} // namespace

int main() {
    PhongGym gym;

    while (true) {
        inMenu();
        int chon = nhapSoNguyen("Chon chuc nang (0-6): ", 0, 6);
        try {
            switch (chon) {
                case 1: xuLyDangKy(gym); break;
                case 2: xuLyGiaHan(gym); break;
                case 3: xuLyVaoCong(gym); break;
                case 4: xuLyDatLichHLV(gym); break;
                case 5: xuLyBaoCaoDoanhThu(gym); break;
                case 6: xuLyHoiVienSapHetHan(gym); break;
                case 0:
                    std::cout << "Da thoat chuong trinh.\n";
                    return 0;
                default:
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "\n[LOI] " << e.what() << "\n";
        }
    }
}
