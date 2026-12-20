#ifndef GOIFACTORY_H
#define GOIFACTORY_H

#include "GoiTap.h"
#include <memory>
#include <string>

class GoiFactory {
public:
    // loaiGoi: 1=GoiThang, 2=GoiNam, 3=GoiNamVIP, 4=GoiTheoBuoi
    static std::unique_ptr<GoiTap> taoGoi(int loaiGoi, int thamSo,
                                          const std::string& maTu = "");
};

#endif
