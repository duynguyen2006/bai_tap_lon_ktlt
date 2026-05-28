#ifndef MOVIE_H
#define MOVIE_H

#include <string>
#include <vector>
#include <iostream> 
#include <iomanip>  
#include <algorithm> 
#include "struct.h" 

// Hàm chuyển chuỗi về chữ thường
std::string toLower(const std::string& s);

// Hiện danh sách phim
void hienDanhSachPhim(const std::vector<Phim>& ds);

// Tìm kiếm phim theo tên, tác giả hoặc chủ đề
void timKiemPhim(const std::vector<Phim>& ds);

#endif 