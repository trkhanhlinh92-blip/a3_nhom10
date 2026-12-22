#include "PhongGym.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>

PhongGym::PhongGym()
    : chienLuocGiamGia(std::make_unique<KhongGiamGia>()) {
    khoiTaoDuLieuMau();
}

void PhongGym::khoiTaoDuLieuMau() {
    // 3 huan luyen vien mau
    dsHLV.emplace_back("HLV01", "Nguyen Van Minh", "The hinh");
    dsHLV.emplace_back("HLV02", "Tran Thi Lan", "Yoga");
    dsHLV.emplace_back("HLV03", "Le Hoang Nam", "Cardio & Giam can");

    // 4 hoi vien mau tinh theo moc ngay 20/12/2026
    // HV01: Sap het han (con 5 ngay)
    auto goi1 = GoiFactory::taoGoi(1, 1);
    double gia1 = goi1->giaGoi();
    NgayThang dk1(25, 11, 2026);
    dsHoiVien.push_back(std::make_unique<HoiVienThuong>(
        "HV01", "Nguyen An", "0901112223", true,
        goi1->soThangTichLuy(), std::move(goi1), dk1.congThang(1)));
    dsDoanhThu.push_back({"HV01", "Nguyen An", "Goi Thang (1 thang)", dk1, gia1});

    // HV02: Hoi vien than thiet + Goi Nam VIP (co HLV & tu rieng)
    auto goi2 = GoiFactory::taoGoi(3, 1, "T01");
    double gia2 = goi2->giaGoi();
    NgayThang dk2(1, 3, 2026);
    dsHoiVien.push_back(std::make_unique<HoiVienThanThiet>(
        "HV02", "Tran Binh", "0904445556", false,
        12, std::move(goi2), dk2.congThang(12)));
    dsDoanhThu.push_back({"HV02", "Tran Binh", "Goi Nam VIP (1 nam)", dk2, gia2});

    // HV03: Goi theo buoi con 1 buoi (de kiem thu bien)
    auto goi3 = GoiFactory::taoGoi(4, 10);
    double gia3 = goi3->giaGoi();
    goi3->datSoBuoiConLai(1);
    NgayThang dk3(1, 11, 2026);
    dsHoiVien.push_back(std::make_unique<HoiVienThuong>(
        "HV03", "Le Chi", "0907778889", false,
        0, std::move(goi3), dk3.congNgay(60)));
    dsDoanhThu.push_back({"HV03", "Le Chi", "Goi Theo Buoi (10 buoi)", dk3, gia3});

    // HV04: Da het han (de kiem thu chan vao cong)
    auto goi4 = GoiFactory::taoGoi(2, 1);
    double gia4 = goi4->giaGoi();
    NgayThang dk4(1, 12, 2025);
    dsHoiVien.push_back(std::make_unique<HoiVienThanThiet>(
        "HV04", "Pham Dung", "0912345678", false,
        12, std::move(goi4), dk4.congThang(12)));
    dsDoanhThu.push_back({"HV04", "Pham Dung", "Goi Nam (1 nam)", dk4, gia4});
}

void PhongGym::setChienLuocGiamGia(std::unique_ptr<QuyTacGiamGia> strategy) {
    if (strategy) {
        chienLuocGiamGia = std::move(strategy);
    }
}

int PhongGym::timChiSoHoiVien(const std::string& maHV) const {
    for (std::size_t i = 0; i < dsHoiVien.size(); ++i) {
        if (dsHoiVien[i]->getMaHV() == maHV) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

const HuanLuyenVien* PhongGym::timHLV(const std::string& maHLV) const {
    for (const auto& hlv : dsHLV) {
        if (hlv.getMaHLV() == maHLV) {
            return &hlv;
        }
    }
    return nullptr;
}

void PhongGym::kiemTraVaNangHangThanThiet(std::size_t index) {
    if (index >= dsHoiVien.size()) return;
    HoiVien* hv = dsHoiVien[index].get();
    // Khong dung dynamic_cast: kiem tra qua ham ao tiLeGiamThanThiet()
    if (hv->getSoThangTichLuy() >= 12 && hv->tiLeGiamThanThiet() == 0.0) {
        std::unique_ptr<GoiTap> goi = hv->layQuyenSoHuuGoi();
        dsHoiVien[index] = std::make_unique<HoiVienThanThiet>(
            hv->getMaHV(), hv->getHoTen(), hv->getSDT(), hv->isSinhVien(),
            hv->getSoThangTichLuy(), std::move(goi), hv->getNgayHetHan());
        std::cout << "  => [NANG HANG] " << dsHoiVien[index]->getHoTen()
                  << " da dat >= 12 thang, len Hoi vien than thiet!\n";
    }
}

void PhongGym::dangKyHoiVien(const std::string& maHV, const std::string& hoTen,
                             const std::string& sdt, bool laSV, const NgayThang& ngayDK,
                             int loaiGoi, int thamSoGoi, const std::string& maTu,
                             int maKhuyenMai) {
    if (timChiSoHoiVien(maHV) != -1) {
        throw std::invalid_argument("Ma hoi vien '" + maHV + "' da ton tai!");
    }
    if (maKhuyenMai == 1) {
        throw std::invalid_argument("Dang ky moi khong duoc ap dung giam gia gia han som!");
    }
    if (maKhuyenMai == 3 && !laSV) {
        throw std::invalid_argument("Hoi vien khong phai sinh vien, khong ap dung uu dai SV!");
    }

    auto goi = GoiFactory::taoGoi(loaiGoi, thamSoGoi, maTu);
    setChienLuocGiamGia(QuyTacGiamGia::taoQuyTac(maKhuyenMai));

    double giaGoc = goi->giaGoi();
    double tienGiam = chienLuocGiamGia->tinhTienGiam(giaGoc);
    double thanhTien = giaGoc - tienGiam;
    if (thanhTien < 0) thanhTien = 0;

    NgayThang hetHan = goi->tinhNgayHetHan(ngayDK);
    std::string tenGoi = goi->getTenGoi();
    int thangMoi = goi->soThangTichLuy();

    dsHoiVien.push_back(std::make_unique<HoiVienThuong>(
        maHV, hoTen, sdt, laSV, thangMoi, std::move(goi), hetHan));
    std::size_t idx = dsHoiVien.size() - 1;
    kiemTraVaNangHangThanThiet(idx);

    dsDoanhThu.push_back({maHV, hoTen, tenGoi, ngayDK, thanhTien});

    std::cout << "\n[THANH CONG] Da dang ky hoi vien " << hoTen << " (" << maHV << ")\n"
              << "  - Goi tap   : " << tenGoi << "\n"
              << "  - Hang HV   : " << dsHoiVien[idx]->loaiHoiVien() << "\n"
              << "  - Khuyen mai: " << chienLuocGiamGia->tenQuyTac() << "\n"
              << "  - Gia goc   : " << std::fixed << std::setprecision(0) << giaGoc << " VND\n"
              << "  - Giam gia  : " << tienGiam << " VND\n"
              << "  - Thanh tien: " << thanhTien << " VND\n"
              << "  - Het han   : " << hetHan << "\n";
}

void PhongGym::giaHanGoi(const std::string& maHV, const NgayThang& ngayGiaHan,
                         int loaiGoi, int thamSoGoi, const std::string& maTu,
                         int maKhuyenMai) {
    int idx = timChiSoHoiVien(maHV);
    if (idx == -1) {
        throw std::invalid_argument("Khong tim thay ma hoi vien '" + maHV + "'!");
    }
    HoiVien* hv = dsHoiVien[static_cast<std::size_t>(idx)].get();

    bool duocGiaHanSom = (ngayGiaHan < hv->getNgayHetHan());
    if (maKhuyenMai == 1 && !duocGiaHanSom) {
        throw std::invalid_argument("Da het han/dung ngay het han, khong duoc ap dung giam gia han som!");
    }
    if (maKhuyenMai == 3 && !hv->isSinhVien()) {
        throw std::invalid_argument("Hoi vien khong phai sinh vien, khong ap dung uu dai SV!");
    }

    auto goiMoi = GoiFactory::taoGoi(loaiGoi, thamSoGoi, maTu);
    setChienLuocGiamGia(QuyTacGiamGia::taoQuyTac(maKhuyenMai));
    // Goi cu con dung duoc thi khong cho thay bang goi lam mat quyen loi da mua
    const GoiTap* goiCu = hv->getGoiHienTai();
    bool goiCuConDung = goiCu != nullptr && hv->conHanVaoNgay(ngayGiaHan) && goiCu->conBuoi();
    if (goiCuConDung && goiMoi->capDo() < goiCu->capDo()) {
        throw std::runtime_error(goiCu->getTenGoi() + " con han den " +
                                 hv->getNgayHetHan().toString() +
                                 ", khong the doi sang goi thap hon. Hay gia han sau ngay nay!");
    }
    if (goiCuConDung && goiCu->capDo() == 0 && goiMoi->capDo() == 0) {
        throw std::runtime_error("Con " + std::to_string(goiCu->getSoBuoiConLai()) +
                                 " buoi chua dung, hay dung het roi mua them!");
    }
    int soBuoiBiHuy = (goiCuConDung && goiCu->capDo() == 0) ? goiCu->getSoBuoiConLai() : 0;
    double giaGoc = goiMoi->giaGoi();
    double giamStrategy = chienLuocGiamGia->tinhTienGiam(giaGoc);
    double giamThanThiet = giaGoc * hv->tiLeGiamThanThiet();
    double thanhTien = giaGoc - giamStrategy - giamThanThiet;
    if (thanhTien < 0) thanhTien = 0;

    // Neu goi cu theo thoi han va con han thi cong tiep tu ngay het han cu
    bool congNoiTiep = hv->conHanVaoNgay(ngayGiaHan) &&
                       hv->getGoiHienTai() != nullptr &&
                       hv->getGoiHienTai()->getSoBuoiConLai() < 0 &&
                       goiMoi->getSoBuoiConLai() < 0;
    NgayThang ngayBatDau = congNoiTiep ? hv->getNgayHetHan() : ngayGiaHan;
    NgayThang hetHanMoi = goiMoi->tinhNgayHetHan(ngayBatDau);
    std::string tenGoi = goiMoi->getTenGoi();

    hv->capNhatGoi(std::move(goiMoi), hetHanMoi);
    kiemTraVaNangHangThanThiet(static_cast<std::size_t>(idx));

    HoiVien* hvSau = dsHoiVien[static_cast<std::size_t>(idx)].get();
    dsDoanhThu.push_back({hvSau->getMaHV(), hvSau->getHoTen(), tenGoi, ngayGiaHan, thanhTien});

    std::cout << "\n[THANH CONG] Da gia han cho " << hvSau->getHoTen() << " (" << maHV << ")\n"
              << "  - Goi moi        : " << tenGoi << "\n"
              << "  - Hang HV        : " << hvSau->loaiHoiVien() << "\n"
              << "  - Gia goc        : " << std::fixed << std::setprecision(0) << giaGoc << " VND\n"
              << "  - Giam khuyen mai: " << giamStrategy << " VND ("
              << chienLuocGiamGia->tenQuyTac() << ")\n"
              << "  - Giam than thiet: " << giamThanThiet << " VND\n"
              << "  - Thanh tien     : " << thanhTien << " VND\n"
              << "  - Het han moi    : " << hetHanMoi << "\n";
    if (soBuoiBiHuy > 0) {
        std::cout << "  - Luu y          : " << soBuoiBiHuy
                  << " buoi chua dung cua goi cu khong duoc bao luu\n";
    }
}

void PhongGym::kiemTraVaoCong(const std::string& maHV, const NgayThang& ngayHienTai,
                              const std::string& dichVuSuDung) {
    int idx = timChiSoHoiVien(maHV);
    if (idx == -1) {
        throw std::invalid_argument("Khong tim thay ma hoi vien '" + maHV + "'!");
    }
    HoiVien* hv = dsHoiVien[static_cast<std::size_t>(idx)].get();

    if (!hv->conHanVaoNgay(ngayHienTai)) {
        throw std::runtime_error("Tu choi vao cong: Goi cua " + hv->getHoTen() +
                                 " da het han ngay " + hv->getNgayHetHan().toString() + "!");
    }
    if (!hv->choPhepDungDichVu(dichVuSuDung)) {
        throw std::runtime_error("Tu choi vao cong: Goi/hang cua " + hv->getHoTen() +
                                 " khong bao gom dich vu '" + dichVuSuDung + "'!");
    }
    if (!hv->conBuoiTap()) {
        throw std::runtime_error("Tu choi vao cong: Goi theo buoi cua " + hv->getHoTen() +
                                 " da het so buoi!");
    }
    hv->truMotBuoiTap();

    std::cout << "\n[MO CONG] Chao mung " << hv->getHoTen()
              << " (" << hv->loaiHoiVien() << ")!\n"
              << "  - Dich vu : " << dichVuSuDung << "\n"
              << "  - Quyen loi: " << hv->quyenLoi() << "\n"
              << "  - Het han : " << hv->getNgayHetHan()
              << " (con " << hv->soNgayConLai(ngayHienTai) << " ngay)\n";
    if (hv->getGoiHienTai() && hv->getGoiHienTai()->getSoBuoiConLai() >= 0) {
        std::cout << "  - So buoi con lai sau luot nay: "
                  << hv->getGoiHienTai()->getSoBuoiConLai() << " buoi\n";
    }
}

void PhongGym::datLichHLV(const std::string& maHV, const std::string& maHLV,
                          const NgayThang& ngayTap, const std::string& caTap,
                          const NgayThang& ngayHienTai) {
    if (ngayTap < ngayHienTai) {
        throw std::invalid_argument("Khong the dat lich cho ngay da qua (" +
                                    ngayTap.toString() + ")!");
    }
    int idx = timChiSoHoiVien(maHV);
    if (idx == -1) {
        throw std::invalid_argument("Khong tim thay ma hoi vien '" + maHV + "'!");
    }
    HoiVien* hv = dsHoiVien[static_cast<std::size_t>(idx)].get();

    if (!hv->conHanVaoNgay(ngayTap)) {
        throw std::runtime_error("Goi cua hoi vien het han truoc ngay tap (" +
                                 hv->getNgayHetHan().toString() + ")!");
    }
    if (!hv->choPhepDungDichVu("HLV")) {
        throw std::runtime_error("Chi goi Nam VIP moi duoc dat lich huan luyen vien ca nhan!");
    }

    const HuanLuyenVien* hlv = timHLV(maHLV);
    if (!hlv) {
        throw std::invalid_argument("Khong tim thay ma HLV '" + maHLV + "'!");
    }

    for (const auto& lich : dsLichTap) {
        if (lich.getMaHLV() == maHLV && lich.getNgayTap() == ngayTap &&
            lich.getCaTap() == caTap) {
            throw std::runtime_error("HLV " + hlv->getHoTen() +
                                     " da kin lich vao ngay " + ngayTap.toString() +
                                     " ca " + caTap + "!");
        }
        if (lich.getMaHV() == maHV && lich.getNgayTap() == ngayTap &&
            lich.getCaTap() == caTap) {
            throw std::runtime_error("Hoi vien da co lich tap khac trong cung ngay/ca nay!");
        }
    }

    dsLichTap.emplace_back(hv->getMaHV(), hv->getHoTen(), hlv->getMaHLV(),
                           hlv->getHoTen(), ngayTap, caTap);
    std::cout << "\n[THANH CONG] Da dat lich HLV:\n";
    dsLichTap.back().hienThi();
}

void PhongGym::baoCaoDoanhThu() const {
    double tong = 0.0;
    std::cout << "\n=== BAO CAO DOANH THU ===\n";
    if (dsDoanhThu.empty()) {
        std::cout << "Chua co giao dich nao.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(0);
    for (std::size_t i = 0; i < dsDoanhThu.size(); ++i) {
        const auto& gd = dsDoanhThu[i];
        tong += gd.soTienThu;
        std::cout << i + 1 << ". " << gd.ngayGiaoDich
                  << " | " << gd.maHV << " - " << gd.tenHV
                  << " | " << gd.tenGoi
                  << " | " << gd.soTienThu << " VND\n";
    }
    std::cout << "-------------------------\n"
              << "Tong so giao dich: " << dsDoanhThu.size() << "\n"
              << "Tong doanh thu   : " << tong << " VND\n";
}

void PhongGym::danhSachSapHetHan(const NgayThang& ngayHienTai, int nguongNgay) const {
    if (nguongNgay < 0) {
        throw std::invalid_argument("Nguong so ngay phai >= 0!");
    }
    std::cout << "\n=== HOI VIEN SAP HET HAN (trong " << nguongNgay
              << " ngay tu " << ngayHienTai << ") ===\n";
    int dem = 0;
    for (const auto& hv : dsHoiVien) {
        long long conLai = hv->soNgayConLai(ngayHienTai);
        if (conLai >= 0 && conLai <= nguongNgay) {
            dem++;
            std::cout << dem << ". " << hv->getMaHV() << " - " << hv->getHoTen()
                      << " | SDT: " << hv->getSDT()
                      << " | Het han: " << hv->getNgayHetHan()
                      << " (con " << conLai << " ngay)\n";
        }
    }
    if (dem == 0) {
        std::cout << "Khong co hoi vien nao sap het han trong nguong nay.\n";
    }
}

void PhongGym::hienThiDanhSachHLV() const {
    std::cout << "\n--- Danh sach huan luyen vien ---\n";
    for (const auto& hlv : dsHLV) {
        std::cout << "  " << hlv.getMaHLV() << " - " << hlv.getHoTen()
                  << " (" << hlv.getChuyenMon() << ")\n";
    }
}

void PhongGym::hienThiDanhSachHoiVien() const {
    std::cout << "\n--- Danh sach hoi vien hien co ---\n";
    for (const auto& hv : dsHoiVien) {
        std::string tenGoi = hv->getGoiHienTai() ? hv->getGoiHienTai()->getTenGoi() : "Chua co";
        std::cout << "  " << hv->getMaHV() << " - " << hv->getHoTen()
                  << " | " << hv->loaiHoiVien()
                  << " | " << tenGoi
                  << " | Het han: " << hv->getNgayHetHan() << "\n";
    }
}
