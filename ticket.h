#ifndef TICKET_H
#define TICKET_H

#include <iostream>
#include <vector>
#include <string>
#include "struct.h"
#include "movie_manager.h"

using namespace std;

void themVe(ListVe &ds, const Ve &ve);

bool xoaVe(ListVe &ds, const string &maVe);

void ghiDanhSachVe(const string& tenFile, const ListVe& ds);

void docDanhSachVe(const string& tenFile, ListVe& ds);


// XU LY CHUOI
string toLower(const string& s);

// KHACH HANG

string taoMaKH();

// SUAT CHIEU

vector<suatChieu> docDanhSachSuatChieu(const string& tenFile);

// SO DO GHE

bool docSoDoGhe(const string& tenFile,
                const string& maPhongStr,
                bool ghe[8][10]);

void capNhatSoDoGhe(const string& tenFile,
                    const string& maPhongStr,
                    bool ghe[8][10]);

void inSoDoGhe(const bool ghe[8][10]);

// VE

string taoMaVe();

void ghiVe(const string& tenFile, const Ve& ve);

void datVe(ListVe &dsVe);

void huyVe(ListVe &dsVe);

void traCuuVe(ListVe &dsVe);

// DOANH THU
void capNhatDoanhThuFile(string tenPhim, string tacGia, int soLuongVeMoi);

void giamDoanhThuKhiHuy(string tenPhim, int soLuongVeHuy);

// MENU

void hienThiMenu();

#endif