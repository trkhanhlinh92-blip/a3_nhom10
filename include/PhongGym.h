#ifndef PHONGGYM_H
#define PHONGGYM_H

#include "GoiFactory.h"
#include "HoiVien.h"
#include "HuanLuyenVien.h"
#include "QuyTacGiamGia.h"
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

struct GiaoDichDoanhThu {
    std::string maHV;
    std::string tenHV;
    std::string tenGoi;
    NgayThang ngayGiaoDich;
    double soTienThu;
};

class PhongGym {
private:
    std::vector<std::unique_ptr<HoiVien>> dsHoiVien;
    std::vector<HuanLuyenVien> dsHLV;
    std::vector<LichTap> dsLichTap;
    std::vector<GiaoDichDoanhThu> dsDoanhThu;
    std::unique_ptr<QuyTacGiamGia> chienLuocGiamGia;

    int timChiSoHoiVien(const std::string& maHV) const;
    const HuanLuyenVien* timHLV(const std::string& maHLV) const;
    void kiemTraVaNangHangThanThiet(std::size_t index);
    void khoiTaoDuLieuMau();

public:
    PhongGym();

    void setChienLuocGiamGia(std::unique_ptr<QuyTacGiamGia> strategy);

    // 6 nghiep vu chinh theo de bai
    void dangKyHoiVien(const std::string& maHV, const std::string& hoTen,
                       const std::string& sdt, bool laSV, const NgayThang& ngayDK,
                       int loaiGoi, int thamSoGoi, const std::string& maTu,
                       int maKhuyenMai);

    void giaHanGoi(const std::string& maHV, const NgayThang& ngayGiaHan,
                   int loaiGoi, int thamSoGoi, const std::string& maTu,
                   int maKhuyenMai);

    void kiemTraVaoCong(const std::string& maHV, const NgayThang& ngayHienTai,
                        const std::string& dichVuSuDung);

    void datLichHLV(const std::string& maHV, const std::string& maHLV,
                    const NgayThang& ngayTap, const std::string& caTap,
                    const NgayThang& ngayHienTai);

    void baoCaoDoanhThu() const;
    void danhSachSapHetHan(const NgayThang& ngayHienTai, int nguongNgay = 7) const;

    void hienThiDanhSachHLV() const;
    void hienThiDanhSachHoiVien() const;
};

#endif
