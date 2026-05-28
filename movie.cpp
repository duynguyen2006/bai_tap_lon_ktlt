// ...existing code...
#include "movie_manager.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
using namespace std;

using namespace std;

// Hàm chuyển chuỗi về chữ thường
string toLower(const string& s) {
    string res = s;
    transform(res.begin(), res.end(), res.begin(), ::tolower);
    return res;
}

// Đọc danh sách phim từ file sử dụng movie_manager.h

// Hiện danh sách phim
void hienDanhSachPhim(const vector<Phim>& ds) {
        cout << left
            << setw(8)  << "Ma phim"
            << setw(25) << "Ten phim"
            << setw(20) << "Tac gia"
            << setw(12) << "Thoi luong"
            << setw(20) << "Chu de"
            << endl;
        cout << string(85, '-') << endl;
        for (const auto& m : ds) {
           cout << left
               << setw(8)  << m.maPhim
               << setw(25) << m.tenPhim
               << setw(20) << m.tacGia
               << setw(12) << m.thoiLuong
               << setw(20) << m.chuDe
               << endl;
        }
}

// Tìm kiếm phim
void timKiemPhim(const vector<Phim>& ds) {
    cout << "Ban muon tim theo:\n";
    cout << "1. Ten phim\n2. Tac gia\n3. Chu de\nChon: ";
    int loai;
    cin >> loai;
    cin.ignore();
    string tuKhoa;
    cout << "Nhap tu khoa can tim: ";
    getline(cin, tuKhoa);
    tuKhoa = toLower(tuKhoa);
    vector<Phim> ketQua;
    for (const auto& m : ds) {
        if (loai == 1 && toLower(m.tenPhim).find(tuKhoa) != string::npos)
            ketQua.push_back(m);
        else if (loai == 2 && toLower(m.tacGia).find(tuKhoa) != string::npos)
            ketQua.push_back(m);
        else if (loai == 3 && toLower(m.chuDe).find(tuKhoa) != string::npos)
            ketQua.push_back(m);
    }
    if (ketQua.empty()) {
        cout << "Khong tim thay phim phu hop!\n";
    } else {
        cout << "\nDanh sach phim tim duoc:\n";
        hienDanhSachPhim(ketQua);
    }
}

/* int main() {
    vector<Phim> ds = docDanhSachPhim("C:\\Users\\admin\\Desktop\\bai_tap_lon_ktlt\\test.txt"); // Đã dùng hàm từ movie_manager.h
    int choice;
    do {
        cout << "===== MENU =====\n";
        cout << "1. Xem danh sach phim\n";
        cout << "2. Tim kiem phim\n";
        cout << "0. Thoat\n";
        cout << "Nhap lua chon: ";
        cin >> choice;
        cin.ignore();
        switch(choice) {
            case 1:
                hienDanhSachPhim(ds);
                break;
            case 2:
                timKiemPhim(ds);
                break;
            case 0:
                cout << "Tam biet!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
        cout << endl;
    } while (choice != 0);
    return 0;
} */