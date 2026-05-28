#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

#include <algorithm>
#include <ctime>
#include "struct.h"
#include "movie_manager.h"
#include "movie.h"
using namespace std;

// ==== HÀM QUẢN LÝ DANH SÁCH MÓC NỐI VÉ ====
void themVe(ListVe &ds, const Ve &ve) {
    NodeVe* p = new NodeVe{ve, nullptr};
    if (!ds.head) ds.head = p;
    else {
        NodeVe* cur = ds.head;
        while (cur->next) cur = cur->next;
        cur->next = p;
    }
}

bool xoaVe(ListVe &ds, const string &maVe) {
    NodeVe *cur = ds.head, *prev = nullptr;
    while (cur) {
        if (cur->ve.maVe == maVe) {
            if (!prev) ds.head = cur->next;
            else prev->next = cur->next;
            delete cur;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void ghiDanhSachVe(const string& tenFile, const ListVe& ds) {
    ofstream file(tenFile);
    NodeVe* cur = ds.head;
    while (cur) {
        const Ve& ve = cur->ve;
        stringstream ss;
        ss << setfill('0') << setw(3) << ve.maPhong;
        file << ve.maVe << "|" << ve.maKH << "|" << ve.maPhim << "|" << ss.str() << "|" << ve.khungGio << "|";
        for (int i = 0; i < ve.soLuongGhe; ++i) {
            string ghe = ve.ghe[i];
            ghe[0] = toupper(ghe[0]);
            file << ghe;
            if (i != ve.soLuongGhe - 1) file << ",";
        }
        file << "|" << ve.soLuongGhe * 60000 << "\n";
        cur = cur->next;
        // Để đọc danh sách phim, sử dụng:
        // std::vector<Phim> dsPhim = docDanhSachPhim("tenfile.txt");
        // Để sửa phim: suaPhim(dsPhim, maPhim, phimMoi);
        // Để ghi lại: ghiDanhSachPhim("tenfile.txt", dsPhim);
    }
}

void docDanhSachVe(const string& tenFile, ListVe& ds) {
    ifstream file(tenFile);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Ve ve;
        getline(ss, ve.maVe, '|');
        getline(ss, ve.maKH, '|');
        getline(ss, ve.maPhim, '|');
        string maPhongStr;
        getline(ss, maPhongStr, '|');
        ve.maPhong = stoi(maPhongStr);
        getline(ss, ve.khungGio, '|');
        string gheStr;
        getline(ss, gheStr, '|');
        stringstream gheSS(gheStr);
        ve.soLuongGhe = 0;
        string gheTmp;
        while (getline(gheSS, gheTmp, ',')) {
            ve.ghe[ve.soLuongGhe++] = gheTmp;
        }
        string thanhTien;
        getline(ss, thanhTien, '|');
        themVe(ds, ve);
    }
}

/* Hàm chuyển chuỗi về chữ thường
string toLower(const string& s) {
    string res = s;
    transform(res.begin(), res.end(), res.begin(), ::tolower);
    return res;
} */

/* Đọc danh sách phim
vector<Phim> docDanhSachPhim(const string& tenFile) {
    vector<Phim> ds;
    ifstream file(tenFile);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Phim m;
        getline(ss, m.maPhim, '|');
        getline(ss, m.tenPhim, '|');
        getline(ss, m.tacGia, '|');
        string thoiLuong;
        getline(ss, thoiLuong, '|');
        m.thoiLuong = stoi(thoiLuong);
        getline(ss, m.chuDe, '|');
        ds.push_back(m);
    }
    return ds;
} */

// Sinh mã khách hàng ngẫu nhiên
string taoMaKH() {
    string ma = "KH";
    for (int i = 0; i < 5; ++i) ma += '0' + rand() % 10;
    return ma;
}

// Đọc danh sách suất chiếu
vector<suatChieu> docDanhSachSuatChieu(const string& tenFile) {
    vector<suatChieu> ds;
    ifstream file(tenFile);
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;
        suatChieu sc;
        stringstream ss(line);
        getline(ss, sc.maPhim, '|');
        getline(ss, sc.khungGio, '|');
        string maPhongStr;
        getline(ss, maPhongStr, '|');
        sc.maPhong = stoi(maPhongStr);
        ds.push_back(sc);
    }
    return ds;
}


// Đọc sơ đồ ghế của 1 phòng ra mảng bool
bool docSoDoGhe(const string& tenFile, const string& maPhongStr, bool ghe[8][10]) {
    ifstream file(tenFile);
    string line;
    while (getline(file, line)) {
        if (line == maPhongStr) {
            for (int i = 0; i < 8; ++i) {
                if (!getline(file, line)) return false;
                for (int j = 0; j < 10; ++j) {
                    ghe[i][j] = (line[j] == '1');
                }
            }
            return true;
        }
    }
    return false;
}

// Ghi lại sơ đồ ghế của 1 phòng từ mảng bool
void capNhatSoDoGhe(const string& tenFile, const string& maPhongStr, bool ghe[8][10]) {
    ifstream file(tenFile);
    vector<string> lines;
    string line;
    while (getline(file, line)) lines.push_back(line);
    file.close();
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i] == maPhongStr) {
            for (int j = 0; j < 8; ++j) {
                string s = "";
                for (int k = 0; k < 10; ++k) s += ghe[j][k] ? '1' : '0';
                lines[i + 1 + j] = s;
            }
            break;
        }
    }
    ofstream out(tenFile);
    for (auto& l : lines) out << l << "\n";
}

// Sinh mã vé ngẫu nhiên
string taoMaVe() {
    srand(time(0));
    string ma = "V";
    for (int i = 0; i < 5; ++i) ma += '0' + rand() % 10;
    return ma;
}

// Ghi vé vào file
void ghiVe(const string& tenFile, const Ve& ve) {
    ofstream file(tenFile, ios::app);
    stringstream ss;
    ss << setfill('0') << setw(3) << ve.maPhong;
    file << ve.maVe << "|" << ve.maKH << "|" << ve.maPhim << "|" << ss.str() << "|" << ve.khungGio << "|";
    for (int i = 0; i < ve.soLuongGhe; ++i) {
        string ghe = ve.ghe[i];
        ghe[0] = toupper(ghe[0]);
        file << ghe;
        if (i != ve.soLuongGhe - 1) file << ",";
    }
    file << "|" << ve.soLuongGhe * 60000 << "\n";
}

void inSoDoGhe(const bool ghe[8][10]) {
    cout << "      1 2 3 4 5 6 7 8 9 10\n";
    char row = 'A';
    for (int i = 0; i < 8; ++i) {
        cout << "   " << (char)(row + i) << "  ";
        for (int j = 0; j < 10; ++j) {
            cout << (ghe[i][j] ? "X " : "O ");
        }
        cout << "\n";
    }
}
void capNhatDoanhThuFile(string tenPhim, string tacGia, int soLuongVeMoi) {
    vector<doanhThu> dsDT;
    ifstream fileIn("doanhthu.txt");
    string line;

    // 1. Đọc dữ liệu hiện có từ file doanhthu.txt
    if (fileIn.is_open()) {
        while (getline(fileIn, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            doanhThu dt;
            string soVeStr, doanhThuStr;

            // Đọc theo định dạng: Tên phim|Tác giả|Số vé|Doanh thu
            getline(ss, dt.tenPhim, '|');
            getline(ss, dt.tacGia, '|');
            getline(ss, soVeStr, '|');
            getline(ss, doanhThuStr, '|');

            if (!soVeStr.empty()) dt.soVeBan = stoi(soVeStr);
            if (!doanhThuStr.empty()) dt.doanhThu = stoi(doanhThuStr);

            dsDT.push_back(dt);
        }
        fileIn.close();
    }

    // 2. Tìm kiếm phim xem đã có trong danh sách doanh thu chưa
    bool timThay = false;
    for (auto& dt : dsDT) {
        if (dt.tenPhim == tenPhim) {
            dt.soVeBan += soLuongVeMoi;
            dt.doanhThu += soLuongVeMoi * 60000; // Giá vé 60.000đ theo mẫu
            timThay = true;
            break;
        }
    }

    // Nếu là phim mới, tạo bản ghi mới
    if (!timThay) {
        doanhThu dtMoi;
        dtMoi.tenPhim = tenPhim;
        dtMoi.tacGia = tacGia;
        dtMoi.soVeBan = soLuongVeMoi;
        dtMoi.doanhThu = soLuongVeMoi * 60000;
        dsDT.push_back(dtMoi);
    }

    // 3. Ghi ngược lại toàn bộ danh sách đã cập nhật vào file
    ofstream fileOut("doanhthu.txt");
    if (fileOut.is_open()) {
        for (const auto& dt : dsDT) {
            fileOut << dt.tenPhim << "|" 
                    << dt.tacGia << "|" 
                    << dt.soVeBan << "|" 
                    << dt.doanhThu << "\n";
        }
        fileOut.close();
    } else {
        cout << "Loi: Khong the mo file doanhthu.txt de cap nhat!\n";
    }
}

void datVe(ListVe &dsVe) {
    vector<Phim> dsPhim = docDanhSachPhim("test.txt");
    vector<suatChieu> dsSC = docDanhSachSuatChieu("suatchieu.txt");
    string tenPhim;
    cout << "Nhap ten phim: ";
    getline(cin, tenPhim);
    // Tìm phim
    vector<Phim> phimTimDuoc;
    for (auto& p : dsPhim) {
        if (toLower(p.tenPhim).find(toLower(tenPhim)) != string::npos) phimTimDuoc.push_back(p);
    }
    if (phimTimDuoc.empty()) {
        cout << "Khong tim thay phim!\n";
        return;
    }
    Phim phim = phimTimDuoc[0];
    cout << "\nCac suat chieu cua phim: " << phim.tenPhim << "\n";
    cout << left << setw(8) << "Ma phim" << setw(20) << "Khung gio" << setw(8) << "Phong" << endl;
    vector<string> phongHopLe;
    for (auto& sc : dsSC) {
        if (sc.maPhim == phim.maPhim) {
            stringstream ss;
            ss << setfill('0') << setw(3) << sc.maPhong;
            string maPhongStr = ss.str();
            cout << left << setw(8) << sc.maPhim << setw(20) << sc.khungGio << setw(8) << maPhongStr << endl;
            phongHopLe.push_back(maPhongStr);
        }
    }
    string phong;
    cout << "Nhap ma phong (dung dinh dang 3 so, vd: 001): ";
    getline(cin, phong);
    if (find(phongHopLe.begin(), phongHopLe.end(), phong) == phongHopLe.end()) {
        cout << "Ma phong khong hop le!\n";
        return;
    }
    bool ghe[8][10];
    if (!docSoDoGhe("ghe.txt", phong, ghe)) {
        cout << "Khong tim thay phong!\n";
        return;
    }
    inSoDoGhe(ghe);

    cout << "Nhap cac ghe muon dat (vd: A1,B2,c3): ";
    string gheStr;
    getline(cin, gheStr);
    vector<string> gheDat;
    stringstream ss(gheStr);
    string gheTmp;
    while (getline(ss, gheTmp, ',')) {
        gheTmp.erase(remove_if(gheTmp.begin(), gheTmp.end(), ::isspace), gheTmp.end());
        if (!gheTmp.empty()) gheDat.push_back(gheTmp);
    }

    // Kiểm tra ghế đã đặt chưa
    bool hopLe = true;
    for (auto& g : gheDat) {
        char row = toupper(g[0]);
        int col = stoi(g.substr(1)) - 1;
        int i = row - 'A';
        if (i < 0 || i >= 8 || col < 0 || col >= 10 || ghe[i][col]) {
            cout << "Ghe " << g << " khong hop le hoac da duoc dat!\n";
            hopLe = false;
        }
    }
    if (!hopLe) {
        cout << "Vui long chon lai ghe!\n";
        return;
    }

    cout << "Bam phim 1 de xac nhan, 0 de chon lai ghe: ";
    int xacnhan;
    cin >> xacnhan;
    cin.ignore();
    if (xacnhan == 0) return;


    Ve ve;
    ve.maVe = taoMaVe();
    ve.maKH = taoMaKH();
    ve.maPhim = phim.maPhim;
    ve.maPhong = stoi(phong);
    for (auto& sc : dsSC) {
        stringstream ss;
        ss << setfill('0') << setw(3) << sc.maPhong;
        if (sc.maPhim == phim.maPhim && ss.str() == phong) {
            ve.khungGio = sc.khungGio;
            break;
        }
    }
    ve.soLuongGhe = gheDat.size();
    for (int i = 0; i < ve.soLuongGhe; ++i) {
        ve.ghe[i] = gheDat[i];
        ve.ghe[i][0] = toupper(ve.ghe[i][0]);
    }

    cout << "\n===== THONG TIN VE =====\n";
    cout << "Ma ve: " << ve.maVe << endl;
    cout << "Ma KH: " << ve.maKH << endl;
    cout << "Ma phim: " << phim.maPhim << " - " << phim.tenPhim << " - " << phim.tacGia << endl;
    cout << "Thoi luong: " << phim.thoiLuong << endl;
    cout << "Khung gio: " << ve.khungGio << endl;
    cout << "Phong: " << phong << endl;
    cout << "Ghe da dat: ";
    for (int i = 0; i < ve.soLuongGhe; ++i) cout << ve.ghe[i] << (i == ve.soLuongGhe-1 ? "\n" : ", ");
    cout << "Thanh tien: " << ve.soLuongGhe * 60000 << endl;

    cout << "Bam phim 1 de xac nhan thanh toan, 0 de huy: ";
    int pay;
    cin >> pay;
    cin.ignore();
    if (pay == 1) {
        // Cập nhật ghế
        for (auto& g : gheDat) {
            char row = toupper(g[0]);
            int col = stoi(g.substr(1)) - 1;
            ghe[row-'A'][col] = true;
        }
        capNhatSoDoGhe("ghe.txt", phong, ghe);
        themVe(dsVe, ve);
        ghiDanhSachVe("ticket.txt", dsVe);
        capNhatDoanhThuFile(phim.tenPhim, phim.tacGia, ve.soLuongGhe);
        cout << "\nDat ve thanh cong!\n";
    } else {
        cout << "\nDa huy dat ve.\n";
    }
}

void hienThiMenu() {
    cout << "\n===== QUAN LY DAT VE =====\n";
    cout << "1. Dat ve\n";
    cout << "2. Huy ve\n";
    cout << "3. Tra cuu ve\n";
    cout << "0. Thoat\n";
}

void giamDoanhThuKhiHuy(string maPhim, int soLuongVeHuy) {
    // 1. Tìm tên phim từ maPhim trong file test.txt
    string tenPhimCanTim = "";
    ifstream filePhim("test.txt");
    string line;
    
    if (filePhim.is_open()) {
        while (getline(filePhim, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string mp, tenPhim, tacGia;
            
            // Giả sử test.txt phân tách bằng dấu '|'
            // Định dạng giả định: MaPhim|TenPhim|TacGia|ThoiLuong|ChuDe
            getline(ss, mp, '|');
            getline(ss, tenPhim, '|');
            
            if (mp == maPhim) {
                tenPhimCanTim = tenPhim;
                break;
            }
        }
        filePhim.close();
    }

    if (tenPhimCanTim.empty()) return; // Không tìm thấy phim thì bỏ qua

    // 2. Đọc file doanhthu.txt và giảm trừ dữ liệu
    vector<doanhThu> dsDT;
    ifstream fileDT("doanhthu.txt");
    
    if (fileDT.is_open()) {
        while (getline(fileDT, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            doanhThu dt;
            string soVeStr, doanhThuStr;

            getline(ss, dt.tenPhim, '|');
            getline(ss, dt.tacGia, '|');
            getline(ss, soVeStr, '|');
            getline(ss, doanhThuStr, '|');

            if (!soVeStr.empty()) dt.soVeBan = stoi(soVeStr);
            if (!doanhThuStr.empty()) dt.doanhThu = stoi(doanhThuStr);

            dsDT.push_back(dt);
        }
        fileDT.close();
    }

    // 3. Cập nhật giảm số vé và doanh thu
    for (auto& dt : dsDT) {
        if (dt.tenPhim == tenPhimCanTim) {
            dt.soVeBan -= soLuongVeHuy;
            dt.doanhThu -= soLuongVeHuy * 60000; // Giá vé 60.000đ

            if (dt.soVeBan < 0) dt.soVeBan = 0;
            if (dt.doanhThu < 0) dt.doanhThu = 0;
            break;
        }
    }

    // 4. Ghi đè lại file doanhthu.txt
    ofstream fileOut("doanhthu.txt");
    if (fileOut.is_open()) {
        for (const auto& dt : dsDT) {
            fileOut << dt.tenPhim << "|" 
                    << dt.tacGia << "|" 
                    << dt.soVeBan << "|" 
                    << dt.doanhThu << "\n";
        }
        fileOut.close();
    }
}

void huyVe(ListVe &dsVe) {
    string maVe;
    cout << "Nhap ma ve can huy: ";
    getline(cin, maVe);
    NodeVe* cur = dsVe.head;
    Ve* veHuy = nullptr;
    while (cur) {
        if (cur->ve.maVe == maVe) {
            veHuy = &cur->ve;
            break;
        }
        cur = cur->next;
    }
    if (!veHuy) {
        cout << "Khong tim thay ma ve!\n";
        return;
    }
    // Hiển thị thông tin vé
    cout << "\n===== THONG TIN VE =====\n";
    cout << "Ma ve: " << veHuy->maVe << endl;
    cout << "Ma KH: " << veHuy->maKH << endl;
    cout << "Ma phim: " << veHuy->maPhim << endl;
    cout << "Khung gio: " << veHuy->khungGio << endl;
    stringstream ss;
    ss << setfill('0') << setw(3) << veHuy->maPhong;
    cout << "Phong: " << ss.str() << endl;
    cout << "Ghe da dat: ";
    for (int i = 0; i < veHuy->soLuongGhe; ++i) cout << veHuy->ghe[i] << (i == veHuy->soLuongGhe-1 ? "\n" : ", ");
    cout << "Bam phim 1 de xac nhan huy ve, phim khac de thoat: ";
    int xacnhan;
    cin >> xacnhan;
    cin.ignore();
    if (xacnhan != 1) return;
    // Cập nhật lại trạng thái ghế
    string phongStr = ss.str();
    bool ghe[8][10];
    if (!docSoDoGhe("ghe.txt", phongStr, ghe)) {
        cout << "Khong tim thay phong!\n";
        return;
    }
    for (int i = 0; i < veHuy->soLuongGhe; ++i) {
        string gheCode = veHuy->ghe[i];
        char row = toupper(gheCode[0]);
        int col = stoi(gheCode.substr(1)) - 1;
        ghe[row-'A'][col] = false;
    }
    capNhatSoDoGhe("ghe.txt", phongStr, ghe);
    giamDoanhThuKhiHuy(veHuy->maPhim, veHuy->soLuongGhe);

    // Xóa vé khỏi danh sách
    xoaVe(dsVe, maVe);
    ghiDanhSachVe("ticket.txt", dsVe);
    cout << "Da huy ve va cap nhat ghe!\n";
}

void traCuuVe(ListVe &dsVe) {
    docDanhSachVe("ticket.txt", dsVe); 

    if (dsVe.head == nullptr) {
        cout << "He thong hien tai chua co ve nao duoc dat (hoac file ticket.txt trong)!\n";
        return;
    }

    string maVe;
    NodeVe* cur = nullptr;

    // Vòng lặp bắt nhập lại nếu sai hoặc không tồn tại mã vé
    while (true) {
        cout << "Nhap ma ve can tra cuu: ";
        getline(cin, maVe);

        cur = dsVe.head;
        while (cur) {
            if (cur->ve.maVe == maVe) {
                break; 
            }
            cur = cur->next;
        }

        if (cur != nullptr) {
            break; // Tìm thấy mã vé, thoát vòng lặp nhập
        } else {
            cout << "Ma ve khong ton tai hoac nhap sai! Vui long nhap lai.\n\n";
        }
    }

    Ve veTimDuoc = cur->ve;
    
    string tenPhim = "Khong ro";
    string tacGia = "Khong ro";
    
    vector<Phim> dsPhim = docDanhSachPhim("test.txt"); 

    // Duyệt qua vector danh sách phim để đối chiếu maPhim
    for (auto& p : dsPhim) {
        if (p.maPhim == veTimDuoc.maPhim) {
            tenPhim = p.tenPhim;
            tacGia = p.tacGia;
            break;
        }
    }

    // Chuẩn hóa định dạng hiển thị mã phòng thành 3 chữ số (vd: từ số 3 -> "003")
    stringstream ssPhong;
    ssPhong << setfill('0') << setw(3) << veTimDuoc.maPhong;

    // 3. In thông tin vé 
    cout << "\n===== THONG TIN VE =====\n";
    cout << "Ma ve: " << veTimDuoc.maVe << endl;
    cout << "Ma khach hang: " << veTimDuoc.maKH << endl;
    cout << "Ten phim: " << tenPhim << endl;
    cout << "Tac gia: " << tacGia << endl;
    cout << "Phong: " << ssPhong.str() << endl;
    cout << "Khung gio chieu: " << veTimDuoc.khungGio << endl;
    cout << "Vi tri ghe da dat: ";
    for (int i = 0; i < veTimDuoc.soLuongGhe; ++i) {
        cout << veTimDuoc.ghe[i] << (i == veTimDuoc.soLuongGhe - 1 ? "" : ", ");
    }
    cout << "\n========================\n";
}

/*int main() {
    ListVe dsVe;
    docDanhSachVe("ticket.txt", dsVe);
    int luaChon;
    do {
        hienThiMenu();
        cout << "Nhap lua chon: ";
        cin >> luaChon;
        cin.ignore();
        switch(luaChon) {
            case 1:
                datVe(dsVe);
                break;
            case 2:
                huyVe(dsVe);
                break;
            case 3:
                traCuuVe(dsVe);
                break;
            case 0:
                cout << "Thoat chuong trinh.\n";
                break;
            default:
                cout << "Lua chon khong hop le!";
        }
    } while(luaChon != 0);
    return 0;
}*/
