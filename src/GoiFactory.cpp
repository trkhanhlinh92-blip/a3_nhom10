#include "GoiFactory.h"
#include <stdexcept>

std::unique_ptr<GoiTap> GoiFactory::taoGoi(int loaiGoi, int thamSo,
                                           const std::string& maTu) {
    switch (loaiGoi) {
        case 1:
            return std::make_unique<GoiThang>(thamSo);
        case 2:
            return std::make_unique<GoiNam>(thamSo);
        case 3:
            return std::make_unique<GoiNamVIP>(thamSo, maTu);
        case 4:
            return std::make_unique<GoiTheoBuoi>(thamSo);
        default:
            throw std::invalid_argument("Loai goi tap khong hop le (chon 1-4)!");
    }
}
