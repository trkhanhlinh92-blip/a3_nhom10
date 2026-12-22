# Bảng ca kiểm thử — INF211 Nhóm 10 (Quản lý phòng gym & gói hội viên)

- **Mốc ngày kiểm thử chuẩn:** `20/12/2026`
- **Dữ liệu mẫu khởi tạo sẵn:**
  - `HLV01` (Nguyen Van Minh — The hinh), `HLV02` (Tran Thi Lan — Yoga), `HLV03` (Le Hoang Nam — Cardio & Giam can)
  - `HV01` (Nguyen An — SV, Thường, `Goi Thang (1 thang)`, hạn `25/12/2026`, hóa đơn `400.000 VND`)
  - `HV02` (Tran Binh — Thân thiết, `Goi Nam VIP (1 nam)`, tủ `T01`, hạn `01/03/2027`, hóa đơn `6.000.000 VND`)
  - `HV03` (Le Chi — Thường, `Goi Theo Buoi (10 buoi)` còn `1` buổi, hạn `31/12/2026`, hóa đơn `600.000 VND`)
  - `HV04` (Pham Dung — Thân thiết, `Goi Nam (1 nam)`, đã hết hạn `01/12/2026`, hóa đơn `3.600.000 VND`)

| Mã ca | Nhóm chức năng | Dữ liệu đầu vào / Thao tác | Kết quả mong đợi | Kết quả thực tế | Trạng thái |
| :--- | :--- | :--- | :--- | :--- | :--- |
| TC01 | Menu / `TienIch` | Tại menu chính, nhập `abc`, sau đó `-1`, `9` | Báo lỗi nhập sai định dạng / ngoài `[0..6]`, yêu cầu nhập lại, không lặp vô hạn | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC02 | `nhapChuoiKhongRong` | Mục 1: bấm Enter trống và nhập `"   "` ở Mã HV / Họ tên | Báo `Khong duoc de trong`, yêu cầu nhập lại | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC03 | `nhapSoNguyen` | Mục 1: chọn gói `1`, nhập số tháng `12abc`, `0`, `12` | Báo ký tự lạ / ngoài phạm vi `[1..11]`, yêu cầu nhập lại | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC04 | `nhapNgay` | Mục 6: nhập `29/02/2025`, sau đó `31/04/2026` | Báo ngày không tồn tại trên lịch, yêu cầu nhập lại | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC05 | `nhapCoKhong` | Mục 1: câu hỏi SV nhập `x`, sau đó `y` | Lần đầu báo nhập `Y/N`; lần sau nhận `y` là `true` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC06 | Mục 5 — Doanh thu ban đầu | Mở mục 5 ngay khi khởi chạy chương trình | Hiển thị `4` giao dịch, tổng doanh thu `10.600.000 VND` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC07 | Mục 6 — Sắp hết hạn | Nhập mốc `20/12/2026`, ngưỡng `7` ngày (rồi thử `11` ngày) | Ngưỡng `7`: chỉ hiện `HV01` (còn `5` ngày); ngưỡng `11`: hiện thêm `HV03` (còn `11` ngày) | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC08 | Mục 3 — Quyền Gói Tháng | `HV01` ngày `20/12/2026`: quét `CO_BAN`, rồi `XONG_HOI`, `HLV`, `TU_RIENG` | Cho vào `CO_BAN`; báo `[LOI]` từ chối 3 dịch vụ còn lại, quay lại menu | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC09 | Mục 3 — Quyền Gói VIP | `HV02` ngày `20/12/2026`: quét lần lượt `CO_BAN`, `XONG_HOI`, `HLV`, `TU_RIENG` | Cho phép sử dụng cả 4 dịch vụ (`[MO CONG]`) | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC10 | Mục 3 — Chuẩn hóa mã | Quét thẻ nhập chữ thường `hv02`, ngày `20/12/2026`, `CO_BAN` | Tự đổi `hv02` → `HV02` và mở cổng bình thường | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC11 | Mục 3 — Gói Theo Buổi | `HV03` (còn `1` buổi) ngày `20/12/2026`: quét `CO_BAN` 2 lần | Lần 1 mở cổng (còn `0` buổi); lần 2 báo `[LOI]` hết số buổi, quay lại menu | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC12 | Mục 3 — Thẻ hết hạn | `HV04` (hết hạn `01/12/2026`) ngày `20/12/2026`: quét `CO_BAN` | Báo `[LOI]` gói đã hết hạn ngày `01/12/2026`, quay lại menu | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC13 | Mục 4 — Đặt lịch & trùng ca | `HV02` đặt `HLV01`, ngày hiện tại `20/12/2026`, ngày tập `22/12/2026`, ca `Sang (07:00 - 09:00)` 2 lần | Lần 1 thành công; lần 2 báo `[LOI]` HLV đã kín lịch, quay lại menu | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC14 | Mục 4 — Sai quyền HLV | `HV01` (Gói Tháng) đặt `HLV01`, ngày hiện tại `20/12/2026`, ngày tập `22/12/2026`, ca `Chieu (14:00 - 16:00)` | Báo `[LOI]` chỉ gói Nam VIP mới được đặt HLV, quay lại menu | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC15 | Mục 1 — Đăng ký SV | `HV05`, SV = `Y`, ngày `20/12/2026`, Gói Tháng `3` tháng, KM `3` (15%) | Giá gốc `1.200.000`, giảm `180.000`, thành tiền `1.020.000 VND`, hạn `20/03/2027` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC16 | Mục 1 — Ràng buộc KM | `HV06`, SV = `N`, Gói Tháng `1` tháng, thử KM `3` rồi thử KM `1` | Cả hai lần báo `[LOI]` đúng lý do nghiệp vụ, không crash, quay lại menu | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC17 | Mục 1 — Gói Năm & nâng hạng | `HV07`, SV = `N`, ngày `20/12/2026`, Gói Năm `1` năm, KM `0` | Thành tiền `3.600.000 VND`, hạn `20/12/2027`, tự nâng lên `Hoi vien than thiet` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC18 | Mục 1 — Gói VIP & KM 2 | `HV08`, SV = `N`, ngày `20/12/2026`, Gói Năm VIP `1` năm, tủ `T02`, KM `2` | Giá gốc `6.000.000`, giảm `150.000`, thành tiền `5.850.000 VND`, hạn `20/12/2027` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC19 | Mục 1 — Trùng mã HV | Đăng ký trùng mã `HV01` | Báo `[LOI] Ma hoi vien 'HV01' da ton tai!`, không ghi đè, quay lại menu | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC20 | Mục 2 — Biên đúng ngày hết hạn | Gia hạn `HV01` đúng ngày `25/12/2026`, Gói Tháng `1` tháng, KM `1` | Báo `[LOI]` đúng/sau ngày hết hạn, không áp giảm gia hạn sớm | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC21 | Mục 2 — Gia hạn sớm | Gia hạn `HV01` ngày `20/12/2026`, Gói Tháng `1` tháng, KM `1` (10%) | Thành tiền `360.000 VND` (giảm `40.000`), hạn mới nối tiếp `25/01/2027` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC22 | Mục 2 — Gia hạn HV thân thiết hết hạn | Gia hạn `HV04` ngày `20/12/2026`, Gói Tháng `1` tháng, KM `0`; sau đó quét `XONG_HOI` | Thành tiền `380.000 VND` (giảm thân thiết 5% = `20.000`), hạn `20/01/2027`; vẫn vào được `XONG_HOI` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC23 | Mục 2 — Cộng dồn KM + thân thiết | Gia hạn `HV02` ngày `20/12/2026`, Gói Năm VIP `1` năm, tủ `T01`, KM `1` | Gốc `6.000.000`, giảm KM `600.000` + thân thiết `300.000`, thu `5.100.000 VND`, hạn `01/03/2028` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC24 | Mục 5 & 0 — Đối soát & thoát | Xem mục 5 sau khi chạy TC15–TC23, sau đó chọn `0` | Có `10` giao dịch (`4` cũ + `6` mới), tổng `26.910.000 VND`; chọn `0` thoát sạch mã `0` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC25 | Mục 2 — Hạ gói khi còn hạn | Gia hạn `HV02` (VIP) ngày `20/12/2026`: thử Gói Theo Buổi `1` buổi, rồi Gói Tháng `1` tháng, KM `0` | Cả hai lần báo `[LOI]` không thể đổi sang gói thấp hơn; hạn VIP vẫn `01/03/2027` | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC26 | Mục 2 — Mua thêm khi còn buổi | Gia hạn `HV03` (còn `1` buổi) ngày `20/12/2026`: Gói Theo Buổi `5` buổi, KM `0` | Báo `[LOI]` còn `1` buổi chưa dùng | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC27 | Mục 2 — Nâng từ gói buổi | Gia hạn `HV03` ngày `20/12/2026`: Gói Tháng `1` tháng, KM `0` | Thành công, hạn `20/01/2027`, báo `1` buổi không được bảo lưu | `[Điền sau khi chạy]` | `[ ] Đạt` |
| TC28 | Mục 4 — Ngày đã qua | `HV02` đặt `HLV01`, ngày hiện tại `20/12/2026`, ngày tập `19/12/2026`, ca `Sang` | Báo `[LOI]` không thể đặt lịch cho ngày đã qua | `[Điền sau khi chạy]` | `[ ] Đạt` |
