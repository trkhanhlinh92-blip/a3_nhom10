#ifndef NGAYTHANG_H
#define NGAYTHANG_H

#include <iostream>
#include <string>

class NgayThang {
private:
    int ngay;
    int thang;
    int nam;

    long long chuyenSangSoNgay() const;

public:
    NgayThang();
    NgayThang(int d, int m, int y);

    static bool laNamNhuan(int y);
    static int soNgayTrongThang(int m, int y);
    static bool hopLe(int d, int m, int y);

    int getNgay() const { return ngay; }
    int getThang() const { return thang; }
    int getNam() const { return nam; }

    NgayThang congNgay(int soNgay) const;
    NgayThang congThang(int soThang) const;
    std::string toString() const;

    bool operator<(const NgayThang& other) const;
    bool operator<=(const NgayThang& other) const;
    bool operator==(const NgayThang& other) const;
    long long operator-(const NgayThang& other) const;

    friend std::ostream& operator<<(std::ostream& os, const NgayThang& nt);
};

#endif
