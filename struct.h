#ifndef STRUCT_H
#define STRUCT_H

#include <string>
using namespace std;

// PHIM 
struct Phim {
    string maPhim;
    string tenPhim;
    string tacGia;
    int thoiLuong;
    string chuDe;
};

// PHÒNG CHIẾU
struct phongChieu {
    int maPhong;
    int soHang;
    int soCot;
    bool seat[10][20]; // false: trống
};

// SUẤT CHIẾU
struct suatChieu {
    string maSuatChieu;
    string maPhim;
    int maPhong;
    string khungGio;
};


// VÉ
struct Ve {
    string maVe;
    string maKH;
    string maPhim;
    int maPhong;
    string khungGio;
    string ghe[50];   // Đặt được nhiều ghế
    int soLuongGhe;
    string maSuatChieu;
};

// Node cho danh sách móc nối vé
struct NodeVe {
    Ve ve;
    NodeVe* next;
};

// Danh sách vé
struct ListVe {
    NodeVe* head;
    ListVe() : head(nullptr) {}
};

// KHÁCH HÀNG
struct khachHang {
    string maKH;
    string tenDangNhap;
    string matKhau;
};

// QUẢN LÝ
struct quanLy {
    string maQL;
    string tenDangNhap;
    string matKhau;
};

// DOANH THU
struct doanhThu {
    string tenPhim;
    string tacGia;
    int soVeBan;
    int doanhThu;
};

#endif