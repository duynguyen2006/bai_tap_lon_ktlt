#ifndef STRUCT_H
#define STRUCT_H

#include <string>
using namespace std;

// MOVIE (Phim)
struct Movie {
    string maPhim;
    string tenPhim;
    string tacGia;
    int thoiLuong;
};

// ROOM (Phong chieu)
struct Room {
    int maPhong;
    int soHang;
    int soCot;
    bool seat[10][20]; // false: trống
};

// SHOWTIME (Suat chieu)
struct ShowTime {
    string maSuat;
    string maPhim;
    int maPhong;
    string khungGio;
};

// TICKET (Ve)
struct Ticket {
    string maVe;
    string maKH;
    string maPhim;
    int maPhong;
    string khungGio;
    string ghe[50];   // Đặt được nhiều ghế
    int soLuongGhe;
};

// CUSTOMER (Khach hang)
struct Customer {
    string maKH;
    string hoTen;
    string soDienThoai;
};

#endif