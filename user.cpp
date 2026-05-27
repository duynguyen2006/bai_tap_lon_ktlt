#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>
#include <algorithm>
#include "struct.h"

using namespace std;

// ============================================================
//  TIỆN ÍCH: đọc / ghi file
// ============================================================

// Đọc danh sách khách hàng từ file user.txt (tenDangNhap|matKhau)
vector<khachHang> docKhachHang(const string& tenFile) {
    vector<khachHang> ds;
    ifstream file(tenFile);
    if (!file.is_open()) return ds;

    string line;
    int idx = 1;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t p = line.find('|');
        if (p == string::npos) continue;
        khachHang kh;
        kh.tenDangNhap = line.substr(0, p);
        kh.matKhau     = line.substr(p + 1);
        kh.maKH        = "KH" + to_string(idx++);
        ds.push_back(kh);
    }
    return ds;
}

// Ghi danh sách khách hàng ra file
void ghiKhachHang(const string& tenFile, const vector<khachHang>& ds) {
    ofstream file(tenFile);
    for (const auto& kh : ds)
        file << kh.tenDangNhap << "|" << kh.matKhau << "\n";
}

// Đọc danh sách quản lý từ file quanly.txt (tenDangNhap|matKhau)
vector<quanLy> docQuanLy(const string& tenFile) {
    vector<quanLy> ds;
    ifstream file(tenFile);
    if (!file.is_open()) return ds;

    string line;
    int idx = 1;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t p = line.find('|');
        if (p == string::npos) continue;
        quanLy ql;
        ql.tenDangNhap = line.substr(0, p);
        ql.matKhau     = line.substr(p + 1);
        ql.maQL        = "QL" + to_string(idx++);
        ds.push_back(ql);
    }
    return ds;
}

// Đọc danh sách phim từ file (maPhim|tenPhim|tacGia|thoiLuong|chuDe)
vector<Phim> docPhim(const string& tenFile) {
    vector<Phim> ds;
    ifstream file(tenFile);
    if (!file.is_open()) return ds;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        size_t p4 = line.find('|', p3 + 1);
        if (p1 == string::npos || p2 == string::npos ||
            p3 == string::npos || p4 == string::npos) continue;
        Phim m;
        m.maPhim    = line.substr(0, p1);
        m.tenPhim   = line.substr(p1 + 1, p2 - p1 - 1);
        m.tacGia    = line.substr(p2 + 1, p3 - p2 - 1);
        try { m.thoiLuong = stoi(line.substr(p3 + 1, p4 - p3 - 1)); }
        catch (...) { m.thoiLuong = 0; }
        m.chuDe     = line.substr(p4 + 1);
        ds.push_back(m);
    }
    return ds;
}

// Ghi danh sách phim ra file
void ghiPhim(const string& tenFile, const vector<Phim>& ds) {
    ofstream file(tenFile);
    for (const auto& m : ds)
        file << m.maPhim << "|" << m.tenPhim << "|"
             << m.tacGia << "|" << m.thoiLuong << "|"
             << m.chuDe << "\n";
}

// Đọc danh sách doanh thu từ file (tenPhim|tacGia|soVeBan|doanhThu)
vector<doanhThu> docDoanhThu(const string& tenFile) {
    vector<doanhThu> ds;
    ifstream file(tenFile);
    if (!file.is_open()) return ds;

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);
        if (p1 == string::npos || p2 == string::npos || p3 == string::npos) continue;
        doanhThu dt;
        dt.tenPhim  = line.substr(0, p1);
        dt.tacGia   = line.substr(p1 + 1, p2 - p1 - 1);
        try { dt.soVeBan  = stoi(line.substr(p2 + 1, p3 - p2 - 1)); }
        catch (...) { dt.soVeBan = 0; }
        try { dt.doanhThu = stoi(line.substr(p3 + 1)); }
        catch (...) { dt.doanhThu = 0; }
        ds.push_back(dt);
    }
    return ds;
}

// Ghi danh sách doanh thu ra file
void ghiDoanhThu(const string& tenFile, const vector<doanhThu>& ds) {
    ofstream file(tenFile);
    for (const auto& dt : ds)
        file << dt.tenPhim << "|" << dt.tacGia << "|"
             << dt.soVeBan << "|" << dt.doanhThu << "\n";
}

// ============================================================
//  SẮP XẾP DOANH THU: Insertion Sort giảm dần theo doanhThu
// ============================================================
void insertionSortDoanhThu(vector<doanhThu>& ds) {
    int n = (int)ds.size();
    for (int i = 1; i < n; ++i) {
        doanhThu key = ds[i];
        int j = i - 1;
        while (j >= 0 && ds[j].doanhThu < key.doanhThu) {
            ds[j + 1] = ds[j];
            --j;
        }
        ds[j + 1] = key;
    }
}

// ============================================================
//  CHỨC NĂNG QUẢN LÝ
// ============================================================

void themPhim(vector<Phim>& dsPhim, const string& filePhim,
              vector<doanhThu>& dsDoanhThu, const string& fileDT) {
    Phim m;
    cout << "\n--- THEM PHIM MOI ---\n";
    cout << "Ma phim: "; cin >> m.maPhim;
    cin.ignore();

    // Kiểm tra trùng mã
    for (const auto& p : dsPhim) {
        if (p.maPhim == m.maPhim) {
            cout << "Ma phim da ton tai!\n";
            return;
        }
    }

    cout << "Ten phim: "; getline(cin, m.tenPhim);
    cout << "Tac gia: ";  getline(cin, m.tacGia);
    cout << "Thoi luong (phut): "; cin >> m.thoiLuong;
    cin.ignore();
    cout << "Chu de: ";   getline(cin, m.chuDe);

    dsPhim.push_back(m);
    ghiPhim(filePhim, dsPhim);

    // Thêm bản ghi doanh thu mới (mặc định 0)
    doanhThu dt;
    dt.tenPhim  = m.tenPhim;
    dt.tacGia   = m.tacGia;
    dt.soVeBan  = 0;
    dt.doanhThu = 0;
    dsDoanhThu.push_back(dt);
    ghiDoanhThu(fileDT, dsDoanhThu);

    cout << "Them phim thanh cong!\n";
}

void xoaPhim(vector<Phim>& dsPhim, const string& filePhim,
             vector<doanhThu>& dsDoanhThu, const string& fileDT) {
    cout << "\n--- XOA PHIM ---\n";
    if (dsPhim.empty()) { cout << "Danh sach phim trong!\n"; return; }

    cout << "Danh sach phim hien tai:\n";
    for (size_t i = 0; i < dsPhim.size(); ++i)
        cout << "  " << i + 1 << ". [" << dsPhim[i].maPhim << "] "
             << dsPhim[i].tenPhim << "\n";

    string maXoa;
    cout << "Nhap ma phim can xoa: "; cin >> maXoa;

    auto it = remove_if(dsPhim.begin(), dsPhim.end(),
                        [&](const Phim& p){ return p.maPhim == maXoa; });
    if (it == dsPhim.end()) {
        cout << "Khong tim thay phim co ma " << maXoa << "!\n";
        return;
    }
    string tenXoa = it->tenPhim;
    dsPhim.erase(it, dsPhim.end());
    ghiPhim(filePhim, dsPhim);

    // Xoá doanh thu tương ứng
    auto itDT = remove_if(dsDoanhThu.begin(), dsDoanhThu.end(),
                          [&](const doanhThu& d){ return d.tenPhim == tenXoa; });
    dsDoanhThu.erase(itDT, dsDoanhThu.end());
    ghiDoanhThu(fileDT, dsDoanhThu);

    cout << "Xoa phim thanh cong!\n";
}

void xemDoanhThu(vector<doanhThu>& dsDoanhThu) {
    cout << "\n--- DOANH THU CAC PHIM (giam dan) ---\n";
    if (dsDoanhThu.empty()) { cout << "Khong co du lieu doanh thu!\n"; return; }

    // Sao chép để sort mà không làm thay đổi mảng gốc khi in
    vector<doanhThu> sorted = dsDoanhThu;
    insertionSortDoanhThu(sorted);

    for (size_t i = 0; i < sorted.size(); ++i) {
        cout << "  Top " << i + 1 << ": "
             << sorted[i].tenPhim << " | "
             << sorted[i].tacGia  << " | "
             << "So ve ban: " << sorted[i].soVeBan << " | "
             << "Doanh thu: " << sorted[i].doanhThu << "\n";
    }
}

void menuQuanLy(vector<Phim>& dsPhim, const string& filePhim,
                vector<doanhThu>& dsDoanhThu, const string& fileDT) {
    int choice;
    do {
        cout << "\n========== MENU QUAN LY ==========\n";
        cout << "  1. Them phim\n";
        cout << "  2. Xoa phim\n";
        cout << "  3. Xem doanh thu\n";
        cout << "  0. Dang xuat\n";
        cout << "===================================\n";
        cout << "Chon chuc nang: ";
        cin >> choice;

        switch (choice) {
            case 1: themPhim(dsPhim, filePhim, dsDoanhThu, fileDT); break;
            case 2: xoaPhim(dsPhim, filePhim, dsDoanhThu, fileDT); break;
            case 3: xemDoanhThu(dsDoanhThu); break;
            case 0: cout << "Da dang xuat khoi he thong quan ly.\n"; break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);
}

// ============================================================
//  ĐĂNG NHẬP / ĐĂNG KÝ
// ============================================================

// Đăng nhập quản lý (không cho tạo tài khoản mới)
void dangNhapQuanLy(const string& fileQL,
                    vector<Phim>& dsPhim, const string& filePhim,
                    vector<doanhThu>& dsDoanhThu, const string& fileDT) {
    vector<quanLy> dsQL = docQuanLy(fileQL);

    while (true) {
        string ten, mk;
        cout << "\n--- DANG NHAP QUAN LY ---\n";
        cout << "Ten tai khoan: "; getline(cin, ten);
        cout << "Mat khau: ";      getline(cin, mk);

        bool found = false;
        for (const auto& ql : dsQL) {
            if (ql.tenDangNhap == ten && ql.matKhau == mk) {
                found = true;
                break;
            }
        }

        if (found) {
            cout << "Dang nhap thanh cong! Chao mung, " << ten << "!\n";
            menuQuanLy(dsPhim, filePhim, dsDoanhThu, fileDT);
            return;
        } else {
            cout << "Ten tai khoan hoac mat khau sai! Vui long nhap lai.\n";
        }
    }
}

// Đăng nhập khách hàng
void dangNhap(vector<khachHang>& dsKH, const string& fileKH) {
    while (true) {
        string ten, mk;
        cout << "\n--- DANG NHAP ---\n";
        cout << "Ten tai khoan: "; getline(cin, ten);
        cout << "Mat khau: ";      getline(cin, mk);

        bool tenTonTai = false;
        bool dangNhapOk = false;
        for (const auto& kh : dsKH) {
            if (kh.tenDangNhap == ten) {
                tenTonTai = true;
                if (kh.matKhau == mk) dangNhapOk = true;
                break;
            }
        }

        if (dangNhapOk) {
            cout << "Dang nhap thanh cong! Chao mung, " << ten << "!\n";
            // TODO: menu chức năng khách hàng ở đây
            return;
        } else if (tenTonTai) {
            cout << "Mat khau khong dung! Vui long thu lai.\n";
        } else {
            cout << "Ten tai khoan khong ton tai! Vui long thu lai.\n";
        }
    }
}

// Đăng ký tài khoản khách hàng mới
void dangKy(vector<khachHang>& dsKH, const string& fileKH) {
    cout << "\n--- DANG KY TAI KHOAN ---\n";
    string ten;
    while (true) {
        cout << "Ten tai khoan moi: "; getline(cin, ten);
        if (ten.empty()) { cout << "Ten tai khoan khong duoc de trong!\n"; continue; }

        bool trung = false;
        for (const auto& kh : dsKH)
            if (kh.tenDangNhap == ten) { trung = true; break; }

        if (trung)
            cout << "Ten tai khoan da ton tai! Vui long chon ten khac.\n";
        else
            break;
    }

    string mkMoi, mkXacNhan;
    while (true) {
        cout << "Mat khau (it nhat 8 ky tu): "; getline(cin, mkMoi);
        if (mkMoi.length() < 8) {
            cout << "Mat khau phai co it nhat 8 ky tu! Thu lai.\n";
            continue;
        }
        cout << "Xac nhan mat khau: "; getline(cin, mkXacNhan);
        if (mkMoi != mkXacNhan) {
            cout << "Mat khau xac nhan khong khop! Thu lai.\n";
            continue;
        }
        break;
    }

    khachHang khMoi;
    khMoi.tenDangNhap = ten;
    khMoi.matKhau     = mkMoi;
    khMoi.maKH        = "KH" + to_string(dsKH.size() + 1);
    dsKH.push_back(khMoi);
    ghiKhachHang(fileKH, dsKH);

    cout << "Dang ky thanh cong! Vui long dang nhap lai.\n";
}

// Menu khách hàng: chọn đăng nhập hoặc đăng ký
void menuKhachHang(const string& fileKH) {
    vector<khachHang> dsKH = docKhachHang(fileKH);

    int choice;
    do {
        cout << "\n========== KHACH HANG ==========\n";
        cout << "  1. Dang nhap\n";
        cout << "  2. Dang ky\n";
        cout << "  0. Quay lai\n";
        cout << "=================================\n";
        cout << "Chon: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: dangNhap(dsKH, fileKH);  break;
            case 2: dangKy(dsKH, fileKH);    break;
            case 0: break;
            default: cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);
}

// ============================================================
//  MAIN
// ============================================================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001); 
    // Tên các file dữ liệu
    const string filePhim  = "test.txt";
    const string fileKH    = "user.txt";
    const string fileQL    = "quanly.txt";
    const string fileDT    = "doanhthu.txt";

    // Nạp dữ liệu phim & doanh thu một lần vào bộ nhớ
    vector<Phim>      dsPhim     = docPhim(filePhim);
    vector<doanhThu>  dsDoanhThu = docDoanhThu(fileDT);

    int loaiNguoiDung;
    do {
        cout << "\n========================================\n";
        cout << "  HE THONG QUAN LY RAP CHIEU PHIM\n";
        cout << "========================================\n";
        cout << "  1. Khach hang\n";
        cout << "  2. Quan ly\n";
        cout << "  0. Thoat\n";
        cout << "----------------------------------------\n";
        cout << "Chon loai nguoi dung: ";
        cin >> loaiNguoiDung;

        switch (loaiNguoiDung) {
            case 1:
                cin.ignore();
                menuKhachHang(fileKH);
                break;
            case 2:
                cin.ignore();
                dangNhapQuanLy(fileQL, dsPhim, filePhim, dsDoanhThu, fileDT);
                break;
            case 0:
                cout << "Tam biet!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (loaiNguoiDung != 0);

    return 0;
}