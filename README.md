# INF211 - Bai tap lon A3 - Nhom 10 - Chu de 13: Phong gym va goi hoi vien

![Build C++17](https://github.com/trkhanhlinh92-blip/a3_nhom10/actions/workflows/build.yml/badge.svg)

## 1. Thong tin nhom
- Hoc phan: Lap trinh huong doi tuong (INF211) - Vien Cong nghe thong tin, Truong DHSP Ha Noi 2
- Giang vien huong dan: Tran Tuan Vinh
- Kho ma nguon GitHub: https://github.com/trkhanhlinh92-blip/a3_nhom10
- Thanh vien:
  1. Tran Khanh Linh (NT) - 257140210062
  2. Pham Thi Thu Huong - 257480201050
  3. Doan Quang Huy - 257140210041
  4. Le Kim Hue - 257140210039

## 2. Bien dich va chay (C++17)

### Cach 1: Dung Makefile (Linux / macOS / Codespaces / Git Bash co `make`)
```bash
make
make run
make clean
```

### Cach 2: Dong lenh `g++`
- **Linux / macOS / Codespaces:**
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp src/*.cpp -o phonggym
./phonggym
```
- **Windows (MinGW / Git Bash / CMD):**
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude main.cpp src/*.cpp -o phonggym.exe
./phonggym.exe
```

### Cach 3: Dev-C++
1. Tao Project Console C++ moi tai thu muc goc `a3_nhom10`.
2. Add toan bo tep trong `include/`, `src/` va `main.cpp` vao Project.
3. Vao `Project -> Project Options -> Parameters -> C++ Compiler`, them `-std=c++17 -Iinclude`.
4. Nhan `F11` de bien dich va chay.
*(Luu y: dung phien ban Dev-C++ kem trinh bien dich GCC ho tro chuan C++17, vi du Embarcadero Dev-C++ 6.3 tro len.)*

## 3. Cau truc thu muc
```text
a3_nhom10/
├── .github/workflows/
│   └── build.yml          # GitHub Actions CI tu dong bien dich C++17 va smoke test
├── include/               # 8 tep khai bao lop (.h)
│   ├── GoiFactory.h
│   ├── GoiTap.h
│   ├── HoiVien.h
│   ├── HuanLuyenVien.h
│   ├── NgayThang.h
│   ├── PhongGym.h
│   ├── QuyTacGiamGia.h
│   └── TienIch.h
├── src/                   # 8 tep cai dat lop (.cpp)
│   ├── GoiFactory.cpp
│   ├── GoiTap.cpp
│   ├── HoiVien.cpp
│   ├── HuanLuyenVien.cpp
│   ├── NgayThang.cpp
│   ├── PhongGym.cpp
│   ├── QuyTacGiamGia.cpp
│   └── TienIch.cpp
├── tests/
│   └── CA_KIEM_THU.md     # Bang 28 ca kiem thu (thuong, bien, loi)
├── .gitignore
├── AI_LOG.md              # Nhat ky su dung AI
├── Makefile               # Lenh rut gon: make, make run, make clean
├── README.md              # Huong dan bien dich, chay va tong quan du an
└── main.cpp               # Menu lap 0..6 va 6 ham xu ly rieng
```

## 4. Chuc nang va quy tac nghiep vu chinh

### Menu chuong trinh
- `1.` Dang ky hoi vien moi (cap goi bang `GoiFactory`, ap khuyen mai bang Strategy `QuyTacGiamGia`)
- `2.` Gia han goi tap (cong noi ngay het han neu goi cu va goi moi theo thoi han va con han)
- `3.` Kiem tra quet the vao cong / dich vu (`CO_BAN`, `XONG_HOI`, `HLV`, `TU_RIENG`)
- `4.` Dat lich HLV ca nhan (chi ap dung voi Goi Nam VIP, chan trung lich HLV va trung lich hoi vien)
- `5.` Bao cao doanh thu
- `6.` Danh sach hoi vien sap het han theo nguong ngay
- `0.` Thoat chuong trinh

- Khi goi cu con dung duoc: khong cho doi sang goi thap hon (Theo buoi < Thang < Nam < Nam VIP); goi theo buoi phai dung het roi moi mua them.
- Khong dat lich HLV cho ngay truoc ngay hien tai.
  
### Bang gia goi tap va quyen loi
| Ma loai | Ten goi | Don gia | Quyen loi dich vu |
| :---: | :--- | :--- | :--- |
| `1` | Goi Thang | `400.000 VND/thang` | `CO_BAN` |
| `2` | Goi Nam | `3.600.000 VND/nam` (giam 25% so voi mua le) | `CO_BAN`, `XONG_HOI` |
| `3` | Goi Nam VIP | `6.000.000 VND/nam` | `CO_BAN`, `XONG_HOI`, `HLV`, `TU_RIENG` |
| `4` | Goi Theo Buoi | `60.000 VND/buoi` (han 60 ngay) | `CO_BAN` |

### Hang hoi vien va khuyen mai
- **Hoi vien than thiet** (tich luy tu `12` thang tro len): giam them `5%` gia goi khi gia han va duoc mien phi dich vu `XONG_HOI`.
- **Ma khuyen mai (`QuyTacGiamGia`):**
  - `0`: Khong giam gia (`0 VND`)
  - `1`: Gia han som (giam `10%`, chi ap dung khi gia han truoc ngay het han)
  - `2`: Gioi thieu ban (giam `150.000 VND`, khong vuot qua gia goc)
  - `3`: Uu dai sinh vien (giam `15%`, chi danh cho hoi vien la sinh vien)

## 5. Du lieu mau (khoi tao theo moc ngay 20/12/2026)

### Huan luyen vien
- `HLV01` - Nguyen Van Minh (`The hinh`)
- `HLV02` - Tran Thi Lan (`Yoga`)
- `HLV03` - Le Hoang Nam (`Cardio & Giam can`)

### Hoi vien va giao dich ban dau (4 giao dich, tong `10.600.000 VND`)
| Ma HV | Ho ten | SDT | Hang / SV | Goi tap | Ngay DK | Het han | Hoa don |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `HV01` | Nguyen An | `0901112223` | Thuong (SV) | Goi Thang (1 thang) | `25/11/2026` | `25/12/2026` (con 5 ngay) | `400.000 VND` |
| `HV02` | Tran Binh | `0904445556` | Than thiet | Goi Nam VIP (1 nam, tu `T01`) | `01/03/2026` | `01/03/2027` | `6.000.000 VND` |
| `HV03` | Le Chi | `0907778889` | Thuong | Goi Theo Buoi (10 buoi, con `1` buoi) | `01/11/2026` | `31/12/2026` (con 11 ngay) | `600.000 VND` |
| `HV04` | Pham Dung | `0912345678` | Than thiet | Goi Nam (1 nam) | `01/12/2025` | `01/12/2026` (da het han) | `3.600.000 VND` |

*(Ghi chu: Du lieu khoi tao trong bo nho trong `PhongGym::khoiTaoDuLieuMau()`, chua doc/ghi tep; giao dich mau `HV01` giu gia goc `400.000 VND` va he thong hien chua kiem tra trung ma tu rieng VIP giua cac hoi vien.)*

## 6. Tai lieu lien quan
- Bang ca kiem thu: [`tests/CA_KIEM_THU.md`](tests/CA_KIEM_THU.md)
- Nhat ky su dung AI: [`AI_LOG.md`](AI_LOG.md)
