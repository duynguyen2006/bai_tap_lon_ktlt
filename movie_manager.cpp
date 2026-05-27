
#include "movie_manager.h"
#include <fstream>
#include <sstream>
#include <iostream>

// Đọc danh sách phim từ file
std::vector<Phim> docDanhSachPhim(const std::string& tenFile) {
    std::vector<Phim> ds;
    std::ifstream file(tenFile);
    if (!file.is_open()) {
        std::cout << "Khong mo duoc file!\n";
        return ds;
    }
    std::string line;
    int lineNum = 0;
    while (getline(file, line)) {
        ++lineNum;
        if (line.empty()) continue;
        Phim m;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);
        if (p1 == std::string::npos || p2 == std::string::npos || p3 == std::string::npos || p4 == std::string::npos) {
            std::cout << "Dong " << lineNum << " khong dung dinh dang, bo qua!\n";
            continue;
        }
        m.maPhim = line.substr(0, p1);
        m.tenPhim = line.substr(p1 + 1, p2 - p1 - 1);
        m.tacGia = line.substr(p2 + 1, p3 - p2 - 1);
        std::string thoiLuongStr = line.substr(p3 + 1, p4 - p3 - 1);
        thoiLuongStr.erase(0, thoiLuongStr.find_first_not_of(" \t"));
        thoiLuongStr.erase(thoiLuongStr.find_last_not_of(" \t") + 1);
        try {
            m.thoiLuong = std::stoi(thoiLuongStr);
        } catch (const std::exception& e) {
            std::cout << "Dong " << lineNum << " co truong thoi luong khong phai so: '" << thoiLuongStr << "', bo qua!\n";
            continue;
        }
        m.chuDe = line.substr(p4 + 1);
        ds.push_back(m);
    }
    file.close();
    return ds;
}

// Sửa thông tin một phim trong danh sách
bool suaPhim(std::vector<Phim>& ds, const std::string& maPhim, const Phim& phimMoi) {
    for (auto& m : ds) {
        if (m.maPhim == maPhim) {
            m = phimMoi;
            return true;
        }
    }
    return false;
}

// Ghi danh sách phim ra file
void ghiDanhSachPhim(const std::string& tenFile, const std::vector<Phim>& ds) {
    std::ofstream file(tenFile);
    for (const auto& m : ds) {
        file << m.maPhim << "|" << m.tenPhim << "|" << m.tacGia << "|" << m.thoiLuong << "|" << m.chuDe << "\n";
    }
}
