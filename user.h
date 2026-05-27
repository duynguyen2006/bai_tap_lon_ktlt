#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include "struct.h" // Bao gồm file struct.h vì các hàm sử dụng các struct này

// ============================================================
//  TIỆN ÍCH: đọc / ghi file
// ============================================================
std::vector<khachHang> docKhachHang(const std::string& tenFile);
void ghiKhachHang(const std::string& tenFile, const std::vector<khachHang>& ds);
std::vector<quanLy> docQuanLy(const std::string& tenFile);
std::vector<Phim> docPhim(const std::string& tenFile);
void ghiPhim(const std::string& tenFile, const std::vector<Phim>& ds);
std::vector<doanhThu> docDoanhThu(const std::string& tenFile);
void ghiDoanhThu(const std::string& tenFile, const std::vector<doanhThu>& ds);

// ============================================================
//  SẮP XẾP DOANH THU: Insertion Sort giảm dần theo doanhThu
// ============================================================
void insertionSortDoanhThu(std::vector<doanhThu>& ds);

// ============================================================
//  CHỨC NĂNG QUẢN LÝ
// ============================================================
void themPhim(std::vector<Phim>& dsPhim, const std::string& filePhim,
              std::vector<doanhThu>& dsDoanhThu, const std::string& fileDT);
void xoaPhim(std::vector<Phim>& dsPhim, const std::string& filePhim,
             std::vector<doanhThu>& dsDoanhThu, const std::string& fileDT);
void xemDoanhThu(std::vector<doanhThu>& dsDoanhThu);
void menuQuanLy(std::vector<Phim>& dsPhim, const std::string& filePhim,
                std::vector<doanhThu>& dsDoanhThu, const std::string& fileDT);

// ============================================================
//  ĐĂNG NHẬP / ĐĂNG KÝ
// ============================================================
void dangNhapQuanLy(const std::string& fileQL,
                    std::vector<Phim>& dsPhim, const std::string& filePhim,
                    std::vector<doanhThu>& dsDoanhThu, const std::string& fileDT);
void dangNhap(std::vector<khachHang>& dsKH, const std::string& fileKH);
void dangKy(std::vector<khachHang>& dsKH, const std::string& fileKH);
void menuKhachHang(const std::string& fileKH);

#endif // USER_H