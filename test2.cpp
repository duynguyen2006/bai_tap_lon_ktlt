#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "struct.h"
#include "movie_manager.h"

using namespace std;

// --- CÁC HÀM BỔ TRỢ XỬ LÝ CHUỖI ---
string trim(const string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

// --- QUẢN LÝ TÀI KHOẢN KHÁCH HÀNG (MẢNG ĐỘNG) ---
khachHang* docDanhSachKhachHang(const string& tenFile, int& soLuongKH) {
    ifstream file(tenFile);
    soLuongKH = 0;
    if (!file.is_open()) return nullptr;

    string line;
    // Đếm số dòng trước để cấp phát mảng động
    while (getline(file, line)) {
        if (!trim(line).empty()) soLuongKH++;
    }
    
    if (soLuongKH == 0) {
        file.close();
        return nullptr;
    }

    khachHang* dsKH = new khachHang[soLuongKH];
    file.clear();
    file.seekg(0, ios::beg);

    int idx = 0;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;
        size_t pos = line.find('|');
        if (pos != string::npos) {
            dsKH[idx].tenDangNhap = line.substr(0, pos);
            dsKH[idx].matKhau = line.substr(pos + 1);
            dsKH[idx].maKH = "KH" + to_string(idx + 1); // Tự sinh mã khách hàng
            idx++;
        }
    }
    file.close();
    return dsKH;
}

void ghiDanhSachKhachHang(const string& tenFile, khachHang* dsKH, int soLuongKH) {
    ofstream file(tenFile);
    for (int i = 0; i < soLuongKH; i++) {
        file << dsKH[i].tenDangNhap << "|" << dsKH[i].matKhau << "\n";
    }
    file.close();
}

void themKhachHang(khachHang*& dsKH, int& soLuongKH, const string& user, const string& pass) {
    khachHang* dsMoi = new khachHang[soLuongKH + 1];
    for (int i = 0; i < soLuongKH; i++) {
        dsMoi[i] = dsKH[i];
    }
    dsMoi[soLuongKH].tenDangNhap = user;
    dsMoi[soLuongKH].matKhau = pass;
    dsMoi[soLuongKH].maKH = "KH" + to_string(soLuongKH + 1);
    
    delete[] dsKH;
    dsKH = dsMoi;
    soLuongKH++;
}

// --- QUẢN LÝ TÀI KHOẢN QUẢN LÝ (MẢNG ĐỘNG) ---
quanLy* docDanhSachQuanLy(const string& tenFile, int& soLuongQL) {
    ifstream file(tenFile);
    soLuongQL = 0;
    if (!file.is_open()) return nullptr;

    string line;
    while (getline(file, line)) {
        if (!trim(line).empty()) soLuongQL++;
    }

    if (soLuongQL == 0) {
        file.close();
        return nullptr;
    }

    quanLy* dsQL = new quanLy[soLuongQL];
    file.clear();
    file.seekg(0, ios::beg);

    int idx = 0;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;
        size_t pos = line.find('|');
        if (pos != string::npos) {
            dsQL[idx].tenDangNhap = line.substr(0, pos);
            dsQL[idx].matKhau = line.substr(pos + 1);
            dsQL[idx].maQL = "QL" + to_string(idx + 1);
            idx++;
        }
    }
    file.close();
    return dsQL;
}

// --- QUẢN LÝ DOANH THU VÀ INSERTION SORT (MẢNG ĐỘNG) ---
doanhThu* docDanhSachDoanhThu(const string& tenFile, int& soLuongDT) {
    ifstream file(tenFile);
    soLuongDT = 0;
    if (!file.is_open()) return nullptr;

    string line;
    while (getline(file, line)) {
        if (!trim(line).empty()) soLuongDT++;
    }

    if (soLuongDT == 0) {
        file.close();
        return nullptr;
    }

    doanhThu* dsDT = new doanhThu[soLuongDT];
    file.clear();
    file.seekg(0, ios::beg);

    int idx = 0;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;
        stringstream ss(line);
        string veBanStr, doanhThuStr;

        getline(ss, dsDT[idx].tenPhim, '|');
        getline(ss, dsDT[idx].tacGia, '|');
        getline(ss, veBanStr, '|');
        getline(ss, doanhThuStr, '|');

        try {
            dsDT[idx].soVeBan = stoi(trim(veBanStr));
            dsDT[idx].doanhThu = stoi(trim(doanhThuStr));
        } catch (...) {
            dsDT[idx].soVeBan = 0;
            dsDT[idx].doanhThu = 0;
        }
        idx++;
    }
    file.close();
    return dsDT;
}

// Thuật toán Insertion Sort sắp xếp giảm dần theo doanh thu
void insertionSortDoanhThuGiamDan(doanhThu* arr, int n) {
    for (int i = 1; i < n; i++) {
        doanhThu key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].doanhThu < key.doanhThu) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

// --- CHỨC NĂNG XỬ LÝ ĐĂNG NHẬP KHÁCH HÀNG ---
void xuLyKhachHang() {
    int soLuongKH = 0;
    khachHang* dsKH = docDanhSachKhachHang("user.txt", soLuongKH);

    string user, pass;
    while (true) {
        cout << "\n=== ĐĂNG NHẬP KHÁCH HÀNG ===\n";
        cout << "Nhập tên tài khoản: ";
        cin >> user;
        cout << "Nhập mật khẩu: ";
        cin >> pass;

        // Kiểm tra tài khoản tồn tại hay chưa
        bool timThay = false;
        for (int i = 0; i < soLuongKH; i++) {
            if (dsKH[i].tenDangNhap == user) {
                timThay = true;
                if (dsKH[i].matKhau == pass) {
                    cout << "\n Đăng nhập thành công! Chào mừng khách hàng " << user << ".\n";
                    delete[] dsKH;
                    return;
                } else {
                    cout << " Sai mật khẩu! Vui lòng thử lại.\n";
                    break;
                }
            }
        }

        // Nếu tài khoản chưa tồn tại -> Yêu cầu đăng ký
        if (!timThay) {
            cout << " Tài khoản không tồn tại trong hệ thống!\n";
            cout << "=== ĐĂNG KÝ TÀI KHOẢN MỚI ===\n";
            string mkMoi;
            while (true) {
                cout << "Nhập mật khẩu mới (phải nhiều hơn 8 ký tự): ";
                cin >> mkMoi;
                if (mkMoi.length() > 8) {
                    break;
                }
                cout << " Mật khẩu quá ngắn! Vui lòng nhập lại.\n";
            }
            
            themKhachHang(dsKH, soLuongKH, user, mkMoi);
            ghiDanhSachKhachHang("user.txt", dsKH, soLuongKH);
            cout << " Đăng ký tài khoản thành công! Vui lòng tiến hành đăng nhập lại.\n";
        }
    }
}

// --- CHỨC NĂNG XỬ LÝ QUẢN LÝ (ADMIN) ---
void xuLyQuanLy() {
    int soLuongQL = 0;
    quanLy* dsQL = docDanhSachQuanLy("quanly.txt", soLuongQL);

    if (soLuongQL == 0) {
        cout << " Dữ liệu quản lý trống hoặc file quanly.txt không tồn tại!\n";
        return;
    }

    string user, pass;
    bool loggedIn = false;

    cout << "\n=== ĐĂNG NHẬP QUẢN LÝ ===\n";
    while (!loggedIn) {
        cout << "Nhập tài khoản Admin: ";
        cin >> user;
        cout << "Nhập mật khẩu Admin: ";
        cin >> pass;

        for (int i = 0; i < soLuongQL; i++) {
            if (dsQL[i].tenDangNhap == user && dsQL[i].matKhau == pass) {
                loggedIn = true;
                break;
            }
        }
        if (!loggedIn) {
            cout << " Tài khoản hoặc mật khẩu Admin sai! Vui lòng nhập lại.\n";
        }
    }
    delete[] dsQL; // Giải phóng mảng quản lý sau khi đăng nhập xong

    cout << "\n Đăng nhập Admin thành công!\n";

    // MENU QUẢN LÝ
    int luaChon;
    string filePhim = "test.txt";

    do {
        cout << "\n================ MENU QUẢN LÝ ================\n";
        cout << "| 1. Thêm phim mới                           |\n";
        cout << "| 2. Xóa phim                                |\n";
        cout << "| 3. Xem bảng doanh thu (Sắp xếp Insertion)   |\n";
        cout << "| 4. Đăng xuất                               |\n";
        cout << "==============================================\n";
        cout << "Nhập lựa chọn của bạn: ";
        cin >> luaChon;

        if (luaChon == 1) {
            // Đọc danh sách phim hiện tại bằng movie_manager
            vector<Phim> dsPhim = docDanhSachPhim(filePhim);
            Phim pMoi;
            cout << "Nhập mã phim: "; cin >> pMoi.maPhim;
            cin.ignore();
            cout << "Nhập tên phim: "; getline(cin, pMoi.tenPhim);
            cout << "Nhập tác giả/Đạo diễn: "; getline(cin, pMoi.tacGia);
            cout << "Nhập thời lượng (phút): "; cin >> pMoi.thoiLuong;
            cin.ignore();
            cout << "Nhập chủ đề/Thể loại: "; getline(cin, pMoi.chuDe);

            dsPhim.push_back(pMoi);
            ghiDanhSachPhim(filePhim, dsPhim);
            cout << " Thêm phim thành công và đã cập nhật file!\n";

        } else if (luaChon == 2) {
            vector<Phim> dsPhim = docDanhSachPhim(filePhim);
            string maXoa;
            cout << "Nhập mã phim muốn xóa: "; cin >> maXoa;

            bool timThay = false;
            for (auto it = dsPhim.begin(); it != dsPhim.end(); ++it) {
                if (it->maPhim == maXoa) {
                    dsPhim.erase(it);
                    timThay = true;
                    break;
                }
            }

            if (timThay) {
                ghiDanhSachPhim(filePhim, dsPhim);
                cout << " Xóa phim thành công và đã cập nhật file!\n";
            } else {
                cout << " Không tìm thấy phim có mã này!\n";
            }

        } else if (luaChon == 3) {
            int soLuongDT = 0;
            doanhThu* dsDT = docDanhSachDoanhThu("doanhthu.txt", soLuongDT);

            if (soLuongDT == 0) {
                cout << " Không có dữ liệu doanh thu!\n";
            } else {
                // Thực hiện sắp xếp mảng động theo Insertion Sort giảm dần
                insertionSortDoanhThuGiamDan(dsDT, soLuongDT);

                cout << "\n--- BẢNG XẾP HẠNG DOANH THU PHIM (GIẢM DẦN) ---\n";
                for (int i = 0; i < soLuongDT; i++) {
                    cout << "Top " << (i + 1) << " : " 
                         << dsDT[i].tenPhim << " | " 
                         << dsDT[i].tacGia << " | " 
                         << dsDT[i].soVeBan << " vé | " 
                         << dsDT[i].doanhThu << " VND\n";
                }
                delete[] dsDT; // Giải phóng mảng động doanh thu sau khi in
            }
        }
    } while (luaChon != 4);
    cout << " Đã đăng xuất tài khoản quản lý.\n";
}

// --- HÀM MAIN CHÍNH ---
int main() {
    // Thiết lập hiển thị UTF-8 trên một số console (tùy chọn)
    int luaChonDoiTuong;
    
    while (true) {
        cout << "\n=========================================\n";
        cout << "1. Ban la khach hang\n";
        cout << "2. Ban la quan ly\n";
        cout << "3. Thoat chuong trinh\n";
        cout << "-----------------------------------------\n";
        cout << "Chon doi tuong dang nhap: ";
        cin >> luaChonDoiTuong;

        if (luaChonDoiTuong == 1) {
            xuLyKhachHang();
        } else if (luaChonDoiTuong == 2) {
            xuLyQuanLy();
        } else if (luaChonDoiTuong == 3) {
            cout << "Cảm ơn bạn đã sử dụng chương trình!\n";
            break;
        } else {
            cout << "Lựa chọn không hợp lệ. Vui lòng chọn lại!\n";
        }
    }
    return 0;
}