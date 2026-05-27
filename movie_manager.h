
#ifndef MOVIE_MANAGER_H
#define MOVIE_MANAGER_H

#include <vector>
#include <string>
#include "struct.h"

// Đọc danh sách phim từ file
std::vector<Phim> docDanhSachPhim(const std::string& tenFile);

// Sửa thông tin một phim trong danh sách
bool suaPhim(std::vector<Phim>& danhSach, const std::string& maPhim, const Phim& phimMoi);

// Ghi danh sách phim ra file
void ghiDanhSachPhim(const std::string& tenFile, const std::vector<Phim>& danhSach);

#endif // MOVIE_MANAGER_H
