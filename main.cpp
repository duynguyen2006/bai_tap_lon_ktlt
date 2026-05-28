#include <iostream>
#include <vector>
#include <string>
#include "struct.h"
#include "movie.h"
#include "ticket.h"
#include "user.h"
#include "movie_manager.h"

using namespace std;

// Khai báo các đường dẫn file dữ liệu mẫu
const string FILE_KHACH_HANG = "user.txt";
const string FILE_QUAN_LY = "quanly.txt";
const string FILE_PHIM = "test.txt";
const string FILE_DOANH_THU = "doanhthu.txt";
const string FILE_VE = "ticket.txt";

int main() {
    // Tải dữ liệu ban đầu từ file vào bộ nhớ
    vector<khachHang> dsKhachHang = docKhachHang(FILE_KHACH_HANG);
    vector<quanLy> dsQuanLy = docQuanLy(FILE_QUAN_LY);
    vector<Phim> dsPhim = docPhim(FILE_PHIM);
    vector<doanhThu> dsDoanhThu = docDoanhThu(FILE_DOANH_THU);
    
    ListVe dsVe;
    docDanhSachVe(FILE_VE, dsVe);

    int loaiNguoiDung;
    do {
        cout << "========================================\n";
        cout << "   HE THONG QUAN LY DAT VE PHIM         \n";
        cout << "========================================\n";
        cout << "1. Khach hang\n";
        cout << "2. Quan ly\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "Nhap lua chon cua ban: ";
        cin >> loaiNguoiDung;
        cin.ignore(); // Xóa bộ nhớ đệm sau khi nhập số

        switch (loaiNguoiDung) {
            case 1: { // 1. Khách hàng
                int luaChonKH;
                do {
                    cout << "\n--- MENU KHACH HANG ---\n";
                    cout << "1. Dang nhap\n";
                    cout << "2. Dang ky\n";
                    cout << "0. Quay lai\n";
                    cout << "Nhap lua chon: ";
                    cin >> luaChonKH;
                    cin.ignore();

                    if (luaChonKH == 1) {
                        // Gọi hàm đăng nhập khách hàng có sẵn
                        dangNhap(dsKhachHang, FILE_KHACH_HANG);
                        
                        // Sau khi dang nhap thanh cong thi hien thi cac chuc nang
                        int chucNangKH;
                        do {
                            cout << "\n--- CHUC NANG KHACH HANG ---\n";
                            cout << "1. Xem danh sach phim\n";
                            cout << "2. Tim kiem phim\n";
                            cout << "3. Dat ve\n";
                            cout << "4. Huy ve\n";
                            cout << "5. Tra cuu ve\n";
                            cout << "0. Dang xuat\n";
                            cout << "Nhap chuc nang: ";
                            cin >> chucNangKH;
                            cin.ignore();

                            switch (chucNangKH) {
                                case 1:
                                    hienDanhSachPhim(dsPhim);
                                    break;
                                case 2:
                                    // Tìm kiếm phim theo tên, tác giả hoặc chủ đề
                                    timKiemPhim(dsPhim);
                                    break;
                                case 3:
                                    datVe(dsVe);
                                    // Cập nhật lại file vé sau khi đặt thành công
                                    ghiDanhSachVe(FILE_VE, dsVe);
                                    break;
                                case 4:
                                    huyVe(dsVe);
                                    // Cập nhật lại file vé sau khi hủy thành công
                                    ghiDanhSachVe(FILE_VE, dsVe);
                                    break;
                                case 5:
                                    traCuuVe(dsVe);
                                    break;
                                case 0:
                                    cout << "Da dang xuat khoi tai khoan khach hang.\n";
                                    break;
                                default:
                                    cout << "Chuc nang khong hop le!\n";
                            }
                        } while (chucNangKH != 0);

                    } else if (luaChonKH == 2) {
                        dangKy(dsKhachHang, FILE_KHACH_HANG);
                        // Cập nhật lại danh sách sau khi đăng ký mới
                        dsKhachHang = docKhachHang(FILE_KHACH_HANG);
                    }
                } while (luaChonKH != 0);
                break;
            }
            case 2: { // 2. Quản lý
                cout << "\n--- YEU CAU DANG NHAP QUAN LY ---\n";
                // Gọi hàm đăng nhập và trực tiếp xử lý menu quản lý bên trong theo user.h
                dangNhapQuanLy(FILE_QUAN_LY, dsPhim, FILE_PHIM, dsDoanhThu, FILE_DOANH_THU);
                
                // Đồng bộ lại dữ liệu của phim và doanh thu sau khi quản lý thay đổi
                dsPhim = docPhim(FILE_PHIM);
                dsDoanhThu = docDoanhThu(FILE_DOANH_THU);
                break;
            }
            case 0:
                cout << "Cam on ban da su dung he thong!\n";
                break;
            default:
                cout << "Lua chon loai nguoi dung khong hop le!\n";
        }
    } while (loaiNguoiDung != 0);

    return 0;
}


