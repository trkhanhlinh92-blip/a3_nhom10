#include "GoiTap.h"
#include <stdexcept>
#include <utility>

GoiTap::GoiTap(std::string ten, double giaCB)
    : tenGoi(std::move(ten)), giaCoBan(giaCB) {}

// --- GoiThang ---
GoiThang::GoiThang(int soThang)
    : GoiThang("Goi Thang (" + std::to_string(soThang) + " thang)", 400000.0, soThang) {}

GoiThang::GoiThang(std::string ten, double giaCB, int soThang)
    : GoiTap(std::move(ten), giaCB), soThang(soThang) {
    if (soThang <= 0) {
        throw std::invalid_argument("So thang phai lon hon 0!");
    }
}

double GoiThang::giaGoi() const {
    return giaCoBan * soThang;
}

std::string GoiThang::quyenLoi() const {
    return "Khu vuc co ban (may tap, cardio)";
}

bool GoiThang::choPhepDungDichVu(const std::string& dichVu) const {
    return dichVu == "CO_BAN";
}

NgayThang GoiThang::tinhNgayHetHan(const NgayThang& ngayBatDau) const {
    return ngayBatDau.congThang(soThang);
}

// --- GoiNam ---
GoiNam::GoiNam(int soNam)
    : GoiNam("Goi Nam (" + std::to_string(soNam) + " nam)", 400000.0, soNam) {}

GoiNam::GoiNam(std::string ten, double giaCB, int soNam)
    : GoiThang(std::move(ten), giaCB, soNam * 12), soNam(soNam) {
    if (soNam <= 0) {
        throw std::invalid_argument("So nam phai lon hon 0!");
    }
}

double GoiNam::giaGoi() const {
    // Giam 25% so voi mua le tung thang -> 3.600.000 VND / nam
    return GoiThang::giaGoi() * 0.75;
}

std::string GoiNam::quyenLoi() const {
    return GoiThang::quyenLoi() + " + Xong hoi";
}

bool GoiNam::choPhepDungDichVu(const std::string& dichVu) const {
    return GoiThang::choPhepDungDichVu(dichVu) || dichVu == "XONG_HOI";
}

// --- GoiNamVIP ---
GoiNamVIP::GoiNamVIP(int soNam, std::string maTu)
    : GoiNam("Goi Nam VIP (" + std::to_string(soNam) + " nam)", 400000.0, soNam),
      maTuRieng(std::move(maTu)) {
    if (maTuRieng.empty()) {
        throw std::invalid_argument("Goi Nam VIP bat buoc nhap ma tu rieng!");
    }
}

double GoiNamVIP::giaGoi() const {
    // Cong 2.400.000 VND / nam cho HLV ca nhan va tu rieng -> 6.000.000 VND / nam
    return GoiNam::giaGoi() + 2400000.0 * soNam;
}

std::string GoiNamVIP::quyenLoi() const {
    return GoiNam::quyenLoi() + " + HLV ca nhan + Tu rieng (" + maTuRieng + ")";
}

bool GoiNamVIP::choPhepDungDichVu(const std::string& dichVu) const {
    return GoiNam::choPhepDungDichVu(dichVu) || dichVu == "HLV" || dichVu == "TU_RIENG";
}

// --- GoiTheoBuoi ---
GoiTheoBuoi::GoiTheoBuoi(int soBuoi, int hanNgay)
    : GoiTap("Goi Theo Buoi (" + std::to_string(soBuoi) + " buoi)", 60000.0),
      tongSoBuoi(soBuoi), soBuoiConLai(soBuoi), hanSuDungNgay(hanNgay) {
    if (soBuoi <= 0) {
        throw std::invalid_argument("So buoi phai lon hon 0!");
    }
    if (hanNgay <= 0) {
        throw std::invalid_argument("Han su dung ngay phai lon hon 0!");
    }
}

double GoiTheoBuoi::giaGoi() const {
    return giaCoBan * tongSoBuoi;
}

std::string GoiTheoBuoi::quyenLoi() const {
    return "Khu vuc co ban (con " + std::to_string(soBuoiConLai) + "/"
         + std::to_string(tongSoBuoi) + " buoi)";
}

bool GoiTheoBuoi::choPhepDungDichVu(const std::string& dichVu) const {
    return dichVu == "CO_BAN";
}

NgayThang GoiTheoBuoi::tinhNgayHetHan(const NgayThang& ngayBatDau) const {
    return ngayBatDau.congNgay(hanSuDungNgay);
}

bool GoiTheoBuoi::truMotBuoi() {
    if (soBuoiConLai <= 0) return false;
    soBuoiConLai--;
    return true;
}

void GoiTheoBuoi::datSoBuoiConLai(int soBuoi) {
    if (soBuoi < 0 || soBuoi > tongSoBuoi) {
        throw std::invalid_argument("So buoi con lai khong hop le!");
    }
    soBuoiConLai = soBuoi;
}
