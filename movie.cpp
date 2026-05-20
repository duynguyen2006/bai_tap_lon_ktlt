#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;


struct Movie {
    string tenPhim;
    string tacGia;
    int thoiLuong;
};

// HÀM XEM DANH SÁCH PHIM CÓ Ở RẠP

void xemDanhSachPhim() {

    ifstream file("C:\\Users\\admin\\Desktop\\bai_tap_lon_ktlt\\test.txt");

    if (!file.is_open()) {
        cout << "Khong mo duoc file!\n";
        return;
    }

    Movie movie;

    cout << left
         << setw(20) << "Ten phim"
         << setw(20) << "Tac gia"
         << setw(10) << "Thoi luong"
         << endl;

    cout << "------------------------------------------------\n";

    while (
        getline(file, movie.tenPhim, '|') &&
        getline(file, movie.tacGia, '|') &&
        (file >> movie.thoiLuong)
    ) {

        file.ignore(1000, '\n');

        cout << left
             << setw(20) << movie.tenPhim
             << setw(20) << movie.tacGia
             << setw(10) << movie.thoiLuong
             << endl;
    }

    file.close();
}


// HÀM TÌM KIẾM PHIM

void timKiemPhim() {

    ifstream file("C:\\Users\\admin\\Desktop\\bai_tap_lon_ktlt\\test.txt");

    if (!file) {
        cout << "Khong mo duoc file!\n";
        return;
    }

    string tenCanTim;

    cout << "Nhap ten phim can tim: ";
    getline(cin, tenCanTim);

    Movie movie;

    bool found = false;

    while (getline(file, movie.tenPhim, '|')) {

        getline(file, movie.tacGia, '|');

        file >> movie.thoiLuong;
        file.ignore(1000, '\n');

        if (movie.tenPhim == tenCanTim) {

            cout << "\nTim thay phim:\n\n";

            cout << left
                 << setw(25) << "Ten phim"
                 << setw(25) << "Tac gia"
                 << setw(15) << "Thoi luong"
                 << endl;

            cout << "-------------------------------------------------------------\n";

            cout << left
                 << setw(25) << movie.tenPhim
                 << setw(25) << movie.tacGia
                 << setw(15) << movie.thoiLuong
                 << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "Khong ton tai phim!\n";
    }

    file.close();
}

// ==========================
// Main
// ==========================
int main() {

    int choice;

    cout << "===== MENU =====\n";
    cout << "1. Xem danh sach phim\n";
    cout << "2. Tim kiem phim\n";

    cout << "Nhap lua chon: ";
    cin >> choice;

    cin.ignore();

    switch(choice) {

        case 1:
            xemDanhSachPhim();
            break;

        case 2:
            timKiemPhim();
            break;

        default:
            cout << "Lua chon khong hop le!\n";
    }

    return 0;
}