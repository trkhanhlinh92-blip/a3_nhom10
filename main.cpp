#include "PhongGym.h"
#include "TienIch.h"

#include <iostream>
#include <string>

namespace {

void inDanhSachLoaiGoi() {
    std::cout << "  1. Goi thang\n"
              << "  2. Goi nam\n"
              << "  3. Goi nam VIP (kem tu do ca nhan)\n"
              << "  4. Goi theo buoi\n";
}

void inDanhSachKhuyenMai() {
    std::cout << "  0. Khong giam\n"
              << "  1. Giam gia han som (chi ap dung khi gia han)\n"
              << "  2. Giam gioi thieu ban\n"
              << "  3. Giam sinh vien\n";
}

void nhapThongTinGoi(int& loaiGoi, int& thamSoGoi, std::string& maTu) {
    inDanhSachLoaiGoi();
    loaiGoi = nhapSoNguyen("Chon loai goi (1-4): ", 1, 4);
    maTu.clear();

    if (loaiGoi == 1) {
        thamSoGoi = nhapSoNguyen("Nhap so thang (1-11): ", 1, 11);
    } else if (loaiGoi == 2) {
        thamSoGoi = nhapSoNguyen("Nhap so nam (1-5): ", 1, 5);
    } else if (loaiGoi == 3) {
        thamSoGoi = nhapSoNguyen("Nhap so nam VIP (1-5): ", 1, 5);
        maTu = vietHoa(nhapChuoi("Nhap ma tu do ca nhan (vd: T01): ", false));
    } else {
        thamSoGoi = nhapSoNguyen("Nhap so buoi tap (1-100): ", 1, 100);
    }
}

void xuLyDangKy(PhongGym& gym) {
    std::cout << "\n--- DANG KY HOI VIEN MOI ---\n";
    std::string maHV = vietHoa(nhapChuoi("Ma hoi vien (vd: HV04): ", false));
    std::string hoTen = nhapChuoi("Ho ten: ", false);
    std::string sdt = nhapChuoi("So dien thoai: ", false);
    bool laSV = nhapCoKhong("La sinh vien? (Y/N): ");
    NgayThang ngayDK = nhapNgay("Ngay dang ky (dd/mm/yyyy): ");

    int loaiGoi = 1;
    int thamSoGoi = 1;
    std::string maTu;
    nhapThongTinGoi(loaiGoi, thamSoGoi, maTu);

    inDanhSachKhuyenMai();
    int maKM = nhapSoNguyen("Chon ma khuyen mai (0-3): ", 0, 3);

    gym.dangKyHoiVien(maHV, hoTen, sdt, laSV, ngayDK, loaiGoi, thamSoGoi, maTu, maKM);
}

void xuLyGiaHan(PhongGym& gym) {
    std::cout << "\n--- GIA HAN GOI TAP ---\n";
    gym.hienThiDanhSachHoiVien();

    std::string maHV = vietHoa(nhapChuoi("Nhap ma hoi vien can gia han: ", false));
    NgayThang ngayGH = nhapNgay("Ngay gia han (dd/mm/yyyy): ");

    int loaiGoi = 1;
    int thamSoGoi = 1;
    std::string maTu;
    nhapThongTinGoi(loaiGoi, thamSoGoi, maTu);

    inDanhSachKhuyenMai();
    int maKM = nhapSoNguyen("Chon ma khuyen mai (0-3): ", 0, 3);

    gym.giaHanGoi(maHV, ngayGH, loaiGoi, thamSoGoi, maTu, maKM);
}

void xuLyVaoCong(const PhongGym& gym) {
    std::cout << "\n--- KIEM TRA VAO CONG / DICH VU ---\n";
    gym.hienThiDanhSachHoiVien();

    std::string maHV = vietHoa(nhapChuoi("Nhap ma hoi vien: ", false));
    NgayThang ngayHT = nhapNgay("Ngay kiem tra (dd/mm/yyyy): ");

    std::cout << "  1. Tap thuong (TAP_THUONG)\n"
              << "  2. Xong hoi (XONG_HOI)\n"
              << "  3. Tu do VIP (TU_DO)\n";
    int chonDV = nhapSoNguyen("Chon dich vu (1-3): ", 1, 3);
    std::string dichVu = (chonDV == 1) ? "TAP_THUONG"
                        : (chonDV == 2) ? "XONG_HOI"
                                        : "TU_DO";

    gym.kiemTraVaoCong(maHV, ngayHT, dichVu);
}

void xuLyDatLich(PhongGym& gym) {
    std::cout << "\n--- DAT LICH HUAN LUYEN VIEN (HLV) ---\n";
    gym.hienThiDanhSachHoiVien();
    gym.hienThiDanhSachHLV();

    std::string maHV = vietHoa(nhapChuoi("Nhap ma hoi vien: ", false));
    std::string maHLV = vietHoa(nhapChuoi("Nhap ma HLV: ", false));
    NgayThang ngayTap = nhapNgay("Ngay tap (dd/mm/yyyy): ");

    std::cout << "  1. SANG\n"
              << "  2. CHIEU\n"
              << "  3. TOI\n";
    int chonCa = nhapSoNguyen("Chon ca tap (1-3): ", 1, 3);
    std::string caTap = (chonCa == 1) ? "SANG"
                       : (chonCa == 2) ? "CHIEU"
                                       : "TOI";

    gym.datLichHLV(maHV, maHLV, ngayTap, caTap);
}

void xuLyBaoCaoDoanhThu(const PhongGym& gym) {
    std::cout << "\n--- BAO CAO DOANH THU ---\n";
    gym.baoCaoDoanhThu();
}

void xuLySapHetHan(const PhongGym& gym) {
    std::cout << "\n--- DANH SACH HOI VIEN SAP HET HAN ---\n";
    NgayThang ngayHT = nhapNgay("Ngay moc kiem tra (dd/mm/yyyy): ");
    int nguong = nhapSoNguyen("So ngay canh bao truoc (1-60): ", 1, 60);
    gym.danhSachSapHetHan(ngayHT, nguong);
}

void inMenu() {
    std::cout << "\n========================================\n"
              << "   QUAN LY PHONG GYM & GOI HOI VIEN\n"
              << "========================================\n"
              << "  1. Dang ky hoi vien moi\n"
              << "  2. Gia han goi tap\n"
              << "  3. Kiem tra vao cong / dich vu\n"
              << "  4. Dat lich HLV (kiem tra trung ca)\n"
              << "  5. Bao cao doanh thu\n"
              << "  6. Danh sach sap het han\n"
              << "  0. Thoat\n"
              << "========================================\n";
}

} // namespace

int main() {
    PhongGym gym;

    while (true) {
        inMenu();
        int chon = nhapSoNguyen("Chon chuc nang (0-6): ", 0, 6);
        switch (chon) {
            case 1: xuLyDangKy(gym); break;
            case 2: xuLyGiaHan(gym); break;
            case 3: xuLyVaoCong(gym); break;
            case 4: xuLyDatLich(gym); break;
            case 5: xuLyBaoCaoDoanhThu(gym); break;
            case 6: xuLySapHetHan(gym); break;
            case 0:
                std::cout << "Da thoat chuong trinh.\n";
                return 0;
            default:
                break;
        }
    }
}
