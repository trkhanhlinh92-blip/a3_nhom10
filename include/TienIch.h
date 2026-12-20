#ifndef TIENICH_H
#define TIENICH_H

#include "NgayThang.h"
#include <string>

std::string catKhoangTrang(const std::string& s);
std::string nhapChuoiKhongRong(const std::string& thongBao);
int nhapSoNguyen(const std::string& thongBao, int minVal, int maxVal);
bool nhapCoKhong(const std::string& thongBao);
NgayThang nhapNgay(const std::string& thongBao);

#endif
