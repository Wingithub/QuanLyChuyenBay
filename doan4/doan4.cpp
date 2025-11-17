#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>
#include <cstdio>
#include <conio.h>
#include <windows.h>
using namespace std;
struct KhachHang {
    int stt;
    string cmnd;
    string hoTen;
};

struct Ve {
    string maVe;
    string maChuyenBay;
    KhachHang khach;
    int soGhe;
};

struct ChuyenBay {
    string maChuyenBay;
    string soHieuMayBay;
    string ngayKhoiHanh;
    string sanBayDen;
    int trangThai;
    vector<Ve> danhSachVe;
    vector<int> gheTrong;
};

void setcolor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}
string inputPassword() {
    string pass = "";
    char ch;
    while (true) {
        ch = _getch();
        if (ch == 13) {
            cout << endl;
            break;
        }
        else if (ch == 27) {
            return "__ESC__";
        }
        else if (ch == 8) {
            if (!pass.empty()) {
                pass.pop_back();
                cout << "\b \b";
            }
        }
        else {
            pass.push_back(ch);
            cout << "*";
        }
    }
    return pass;
}

// ======================= LOGIN ===========================

bool checkLogin(const string& user, const string& pass) {
    ifstream fin("Admin.txt");
    if (!fin.is_open()) {
        cout << "Khong the mo file Admin.txt\n";
        return false;
    }

    string u, p;
    while (fin >> u >> p) {
        if (u == user && p == pass) {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}

bool loginScreen() {
    int attempts = 0;
    while (attempts < 3) {
        setcolor(11);
        cout << "******************************\n";
        cout << "*     DANG NHAP HE THONG     *\n";
        cout << "******************************\n";
        cout << "User: ";

        string user;
        cin >> user;

        cout << "Password: ";
        string pass = inputPassword();

        if (pass == "__ESC__") {
            cout << "Ban da nhan ESC -> Thoat he thong.\n";
            return false;
        }

        if (checkLogin(user, pass)) {
            setcolor(10);
            cout << "Dang nhap thanh cong!\n";

            return true;
        }
        else {
            setcolor(12);
            cout << "Sai user hoac password!\n";
            attempts++;
            cout << "Con lai " << (3 - attempts) << " lan.\n\n";
        }
    }

    cout << "Nhap sai 3 lan. Thoat he thong!\n";
    return 0;
}

bool datVe(ChuyenBay& cb, KhachHang khach, int gheChon) {
    if (cb.trangThai != 1) {
        cout << "Chuyen bay khong con ve hoac da hoan tat.\n";
        return false;
    }

    auto it = find(cb.gheTrong.begin(), cb.gheTrong.end(), gheChon);
    if (it == cb.gheTrong.end()) {
        cout << "Ghe da duoc dat hoac khong ton tai.\n";
        return false;
    }

    stringstream ss;
    ss << gheChon;
    string maVe = cb.maChuyenBay + "_" + ss.str();

    Ve ve;
    ve.maVe = maVe;
    ve.maChuyenBay = cb.maChuyenBay;
    ve.khach = khach;
    ve.soGhe = gheChon;

    cb.danhSachVe.push_back(ve);
    cb.gheTrong.erase(it);

    ofstream file((maVe + ".txt").c_str());
    if (!file.is_open()) {
        cout << "Khong the ghi file ve.\n";
        return false;
    }

    file << "Ma ve: " << ve.maVe << "\n";
    file << "Ma chuyen bay: " << ve.maChuyenBay << "\n";
    file << "CMND: " << ve.khach.cmnd << "\n";
    file << "Ho ten: " << ve.khach.hoTen << "\n";
    file << "So ghe: " << ve.soGhe << "\n";
    file.close();

    cout << "Dat ve thanh cong: " << maVe << "\n";
    return true;
}

// ======================= TRẢ VÉ ===========================

bool traVe(ChuyenBay& cb, string maVe) {
    if (cb.trangThai == 3) {
        cout << "Chuyen bay da hoan tat, khong the hoan ve!\n";
        return false;
    }

    auto it = find_if(cb.danhSachVe.begin(), cb.danhSachVe.end(),
        [&](Ve& v) { return v.maVe == maVe; });

    if (it == cb.danhSachVe.end()) {
        cout << "Khong tim thay ve.\n";
        return false;
    }

    cb.gheTrong.push_back(it->soGhe);
    cb.danhSachVe.erase(it);

    if (remove((maVe + ".txt").c_str()) == 0)
        cout << "Tra ve thanh cong!\n";
    else
        cout << "Khong the xoa file ve.\n";

    return true;
}

// ======================= THỐNG KÊ ===========================

void thongKeDanhSachKhach(ChuyenBay cb) {
    cout << "\n=== DANH SACH KHACH ===\n";
    for (auto ve : cb.danhSachVe) {
        cout << "Ghe " << ve.soGhe
            << " | " << ve.khach.cmnd
            << " | " << ve.khach.hoTen << "\n";
    }
}

void thongKeGheTrong(ChuyenBay cb) {
    cout << "\nGhe trong: ";
    for (int g : cb.gheTrong) 
        cout << g << " ";
    cout << "\n";
}

int thongKeSoChuyen(vector<ChuyenBay>& ds, string soHieu) {
    int dem = 0;
    for (auto& cb : ds)
        if (cb.soHieuMayBay == soHieu)
            dem++;
    return dem;
}

// ======================= MENU QUẢN LÝ ===========================

void menuQuanLy(vector<ChuyenBay>& ds) {
    while (true) {
        cout << "\n===== MENU QUAN LY =====\n";
        cout << "1. Xu ly dat ve\n";
        cout << "2. Xu ly tra ve\n";
        cout << "3. Danh sach khach\n";
        cout << "4. Danh sach ghe trong\n";
        cout << "5. Thong ke so chuyen cua may bay\n";
        cout << "6. Thoat\n";
        cout << "=========================\nNhap: ";

        int chon;
        cin >> chon;

        switch (chon) {
        case 1: {
            string ma;
            cout << "Nhap ma chuyen bay: ";
            cin >> ma;
            for (auto& cb : ds) 
                if(cb.maChuyenBay == ma) {
                KhachHang kh;
                cout << "CMND: "; cin >> kh.cmnd;
                cin.ignore();
                cout << "Ho ten: "; getline(cin, kh.hoTen);
                int ghe;
                cout << "So ghe: "; cin >> ghe;
                datVe(cb, kh, ghe);
            }
            break;
        }
        case 2: {
            string ma;
            cout << "Nhap ma ve: ";
            cin >> ma;

            bool found = false;
            for (auto& cb : ds) {
                if (ma.find(cb.maChuyenBay) == 0) {   
                    traVe(cb, ma);
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Khong tim thay chuyen bay chua ve nay!\n";
            break;
        }

        case 3: {
            string ma;
            cout << "Nhap ma chuyen bay: ";
            cin >> ma;
            for (auto cb : ds) if (cb.maChuyenBay == ma)
                thongKeDanhSachKhach(cb);
            break;
        }
        case 4: {
            string ma;
            cout << "Nhap ma chuyen bay: ";
            cin >> ma;
            for (auto cb : ds) if (cb.maChuyenBay == ma)
                thongKeGheTrong(cb);
            break;
        }
        case 5: {
            string so;
            cout << "Nhap so hieu may bay: ";
            cin >> so;
            cout << "So chuyen da thuc hien: " << thongKeSoChuyen(ds, so) << endl;
            break;
        }
        case 6:
            return;

        default:
            cout << "Lua chon khong hop le!\n";
        }
    }
}

// ======================= MENU CHÍNH ===========================
vector<string> split(const string& s, char delim) {
    vector<string> parts;
    string item;
    stringstream ss(s);
    while (getline(ss, item, delim)) {
        if (!item.empty() && item.back() == '\r')
            item.pop_back();
        parts.push_back(item);
    }
    return parts;
}


vector<ChuyenBay> loadDanhSachChuyenBay() {
    vector<ChuyenBay> ds;
    ifstream file("ChuyenBay.txt");

    if (!file.is_open()) {
        cout << "Khong the mo file ChuyenBay.txt!\n";
        return ds;
    }

    string line;
    while (getline(file, line)) {

        if (line == "") continue;

        vector<string> p = split(line, '|');
        if (p.size() != 5) {
            cout << "Dong loi: " << line << endl;
            continue;
        }

        ChuyenBay cb;
        cb.maChuyenBay = p[0];
        cb.soHieuMayBay = p[1];
        cb.ngayKhoiHanh = p[2];
        cb.sanBayDen = p[3];
        cb.trangThai = stoi(p[4]);

        // TẠO 20 GHẾ TRỐNG MẶC ĐỊNH
        cb.gheTrong.clear();
        for (int i = 1; i <= 20; i++)
            cb.gheTrong.push_back(i);

        cb.danhSachVe.clear();

        ds.push_back(cb);
    }

    file.close();
    cout << "Da tai " << ds.size() << " chuyen bay tu file.\n";
    return ds;
}


void hienThiDanhSachChuyenBay(vector<ChuyenBay>& ds) {
    cout << "\n===== DANH SACH CHUYEN BAY =====\n";
    for (auto cb : ds) {
        cout << cb.maChuyenBay << " | "
            << cb.ngayKhoiHanh << " | "
            << cb.sanBayDen << " | Trang thai: " << cb.trangThai
            << " | Ve da dat: " << cb.danhSachVe.size() << "\n";
    }
}

void datVeNguoiDung(vector<ChuyenBay>& ds) {
    string ma;
    cout << "Nhap ma chuyen bay: ";
    cin >> ma;

    for (auto& cb : ds) {
        if (cb.maChuyenBay == ma) {
            KhachHang kh;
            cout << "CMND: "; cin >> kh.cmnd;
            cin.ignore();
            cout << "Ho ten: "; getline(cin, kh.hoTen);

            int ghe;
            cout << "So ghe muon dat: ";
            cin >> ghe;

            datVe(cb, kh, ghe);
            return;
        }
    }

    cout << "Khong tim thay chuyen bay!\n";
}

void menuChinh(vector<ChuyenBay>& ds) {
    while (true) {
        cout << "\n===== MENU CHINH =====\n";
        cout << "1. Hien thi danh sach chuyen bay\n";
        cout << "2. Dat ve\n";
        cout << "3. Quan ly\n";
        cout << "4. Thoat\nNhap: ";

        int chon;
        cin >> chon;

        switch (chon) {
        case 1:
            hienThiDanhSachChuyenBay(ds);
            break;
        case 2:
            datVeNguoiDung(ds);
            break;
        case 3:
            if (loginScreen()) menuQuanLy(ds);
            break;
        case 4:
            return;
        default:
            cout << "Lua chon sai!\n";
        }
    }
}

// ======================= MAIN ===========================

int main() {
    vector<ChuyenBay> ds = loadDanhSachChuyenBay();
	menuChinh(ds);
    
    return 0;
}
