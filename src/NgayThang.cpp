#include "NgayThang.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

NgayThang::NgayThang() : ngay(1), thang(1), nam(2026) {}

NgayThang::NgayThang(int d, int m, int y) : ngay(d), thang(m), nam(y) {
    if (!hopLe(d, m, y)) {
        throw std::invalid_argument("Ngay thang khong hop le!");
    }
}

bool NgayThang::laNamNhuan(int y) {
    return (y % 400 == 0) || (y % 4 == 0 && y % 100 != 0);
}

int NgayThang::soNgayTrongThang(int m, int y) {
    static const int ngayThang[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (m < 1 || m > 12) return 0;
    if (m == 2 && laNamNhuan(y)) return 29;
    return ngayThang[m];
}

bool NgayThang::hopLe(int d, int m, int y) {
    if (y < 1900 || y > 2100) return false;
    int maxD = soNgayTrongThang(m, y);
    return maxD > 0 && d >= 1 && d <= maxD;
}

// Chuyen ngay duong lich sang Julian Day Number (chinh xac moi nam nhuan)
long long NgayThang::chuyenSangSoNgay() const {
    int a = (14 - thang) / 12;
    int y = nam + 4800 - a;
    int m = thang + 12 * a - 3;
    return ngay + (153LL * m + 2) / 5 + 365LL * y + y / 4 - y / 100 + y / 400 - 32045;
}

NgayThang NgayThang::congNgay(int soNgay) const {
    if (soNgay < 0) {
        throw std::invalid_argument("So ngay cong phai >= 0!");
    }
    int d = ngay + soNgay;
    int m = thang;
    int y = nam;
    while (d > soNgayTrongThang(m, y)) {
        d -= soNgayTrongThang(m, y);
        m++;
        if (m > 12) {
            m = 1;
            y++;
        }
    }
    return NgayThang(d, m, y);
}

NgayThang NgayThang::congThang(int soThang) const {
    if (soThang < 0) {
        throw std::invalid_argument("So thang cong phai >= 0!");
    }
    int tongThang = (thang - 1) + soThang;
    int y = nam + tongThang / 12;
    int m = (tongThang % 12) + 1;
    int maxD = soNgayTrongThang(m, y);
    int d = (ngay > maxD) ? maxD : ngay;
    return NgayThang(d, m, y);
}

std::string NgayThang::toString() const {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << ngay << "/"
        << std::setw(2) << thang << "/" << nam;
    return oss.str();
}

bool NgayThang::operator<(const NgayThang& other) const {
    return chuyenSangSoNgay() < other.chuyenSangSoNgay();
}

bool NgayThang::operator<=(const NgayThang& other) const {
    return chuyenSangSoNgay() <= other.chuyenSangSoNgay();
}

bool NgayThang::operator==(const NgayThang& other) const {
    return ngay == other.ngay && thang == other.thang && nam == other.nam;
}

long long NgayThang::operator-(const NgayThang& other) const {
    return chuyenSangSoNgay() - other.chuyenSangSoNgay();
}

std::ostream& operator<<(std::ostream& os, const NgayThang& nt) {
    os << nt.toString();
    return os;
}
