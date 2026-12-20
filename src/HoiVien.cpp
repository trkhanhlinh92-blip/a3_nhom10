#include "HoiVien.h"
#include <utility>

HoiVien::HoiVien(std::string ma, std::string ten, std::string soDT, bool isSV,
                 int thangTichLuy, std::unique_ptr<GoiTap> goi, NgayThang hetHan)
    : maHV(std::move(ma)), hoTen(std::move(ten)), sdt(std::move(soDT)),
      laSinhVien(isSV), soThangTichLuy(thangTichLuy),
      goiHienTai(std::move(goi)), ngayHetHan(hetHan) {}

void HoiVien::capNhatGoi(std::unique_ptr<GoiTap> goiMoi, const NgayThang& hetHanMoi) {
    if (goiMoi) {
        soThangTichLuy += goiMoi->soThangTichLuy();
    }
    goiHienTai = std::move(goiMoi);
    ngayHetHan = hetHanMoi;
}

std::unique_ptr<GoiTap> HoiVien::layQuyenSoHuuGoi() {
    return std::move(goiHienTai);
}

bool HoiVien::conHanVaoNgay(const NgayThang& ngay) const {
    return ngay <= ngayHetHan;
}

long long HoiVien::soNgayConLai(const NgayThang& ngay) const {
    return ngayHetHan - ngay;
}

bool HoiVien::conBuoiTap() const {
    return goiHienTai && goiHienTai->conBuoi();
}

bool HoiVien::truMotBuoiTap() {
    return goiHienTai && goiHienTai->truMotBuoi();
}

bool HoiVien::choPhepDungDichVu(const std::string& dichVu) const {
    return goiHienTai && goiHienTai->choPhepDungDichVu(dichVu);
}

// --- HoiVienThuong ---
HoiVienThuong::HoiVienThuong(std::string ma, std::string ten, std::string soDT, bool isSV,
                             int thangTichLuy, std::unique_ptr<GoiTap> goi, NgayThang hetHan)
    : HoiVien(std::move(ma), std::move(ten), std::move(soDT), isSV,
              thangTichLuy, std::move(goi), hetHan) {}

std::string HoiVienThuong::quyenLoi() const {
    std::string qlGoi = goiHienTai ? goiHienTai->quyenLoi() : "Chua co goi";
    return "Uu dai co ban | " + qlGoi;
}

// --- HoiVienThanThiet ---
HoiVienThanThiet::HoiVienThanThiet(std::string ma, std::string ten, std::string soDT, bool isSV,
                                   int thangTichLuy, std::unique_ptr<GoiTap> goi, NgayThang hetHan)
    : HoiVienThuong(std::move(ma), std::move(ten), std::move(soDT), isSV,
                    thangTichLuy, std::move(goi), hetHan) {}

std::string HoiVienThanThiet::quyenLoi() const {
    std::string qlGoi = goiHienTai ? goiHienTai->quyenLoi() : "Chua co goi";
    return "Giam them 5% gia goi + Mien phi xong hoi | " + qlGoi;
}

bool HoiVienThanThiet::choPhepDungDichVu(const std::string& dichVu) const {
    if (dichVu == "XONG_HOI") return true;
    return HoiVienThuong::choPhepDungDichVu(dichVu);
}
