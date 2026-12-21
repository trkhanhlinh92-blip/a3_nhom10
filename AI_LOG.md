# Nhat ky su dung AI (AI_LOG.md)

| STT | Ngay | Thanh vien | Cong cu | Noi dung hoi tom tat | Phan da dung | Phan da sua / bac bo & ly do |
|-----|------|------------|---------|----------------------|--------------|------------------------------|
| 1 | 20/12/2026 | Tran Khanh Linh | Gemini | Ho tro khung C++17 va cong thuc tinh ngay Julian Day | Cau truc 17 file .h/.cpp | Da kiem tra bien dich -std=c++17 va cap nhat du lieu mau theo nhom |
| 2 | 21/12/2026 | Tran Khanh Linh | Gemini | Huong dan tao GitHub Actions CI tu bien dich C++17 | Khung .github/workflows/build.yml (actions/checkout@v7, g++ -std=c++17 -Wall -Wextra -Iinclude, smoke test thoat menu 0) | Tu tao truc tiep tren web github.com qua nhanh chore/ci-makefile-tests, gop PR #7 (6f8f482) va kiem tra tich xanh o tab Actions; bao dam bien dich sach khi may chua cai g++ |
| 3 | 21/12/2026 | Tran Khanh Linh | Gemini | Hoi cong dung va cach tao Makefile rut gon lenh bien dich | Cau truc Makefile gom cac bien CXX, CXXFLAGS, TARGET, SRCS va 3 muc tieu all, run, clean | Dat ngang hang main.cpp (tranh gom trung ham main trong src/*.cpp); doi thut le dau 3 dong lenh bang phim Tab that de tranh loi missing separator |
| 4 | 21/12/2026 | Tran Khanh Linh | Gemini | Lap khung bang 24 ca kiem thu | Bang tests/CA_KIEM_THU.md (TC01-TC24) | Sua ma dich vu, gia goi, KM, tong TC24 (26.910.000 VND) khop code; bo ca trung tu VIP (code chua co); de trong ket qua de tu chay |
