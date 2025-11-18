#include "ha.h"
using namespace std;


void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnter() {
    cout << "\nNhan Enter de tiep tuc...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// ====== TRIỂN KHAI CLASS NHÂN VIÊN ======
void NhanVien::Nhap() {
    cout << "Nhap ma NV: "; cin >> maNV;
    cout << "Ho ten: "; cin.ignore(); getline(cin, hoTen);
    cout << "Ngay sinh: "; getline(cin, ngaySinh);
    cout << "Dia chi: "; getline(cin, diaChi);
    cout << "Chuc vu: "; getline(cin, chucVu);
}

void NhanVien::Xuat() {
    cout << "MaNV: " << maNV << " | Ten: " << hoTen
        << " | Ngay sinh: " << ngaySinh
        << " | Dia chi: " << diaChi
        << " | Chuc vu: " << chucVu;
}

void NhanVien::GhiFile(ofstream& out) {
    out << maNV << '\n' << hoTen << '\n' << ngaySinh << '\n'
        << diaChi << '\n' << chucVu << '\n';
}
void NhanVien::DocFile(ifstream& in) {
    getline(in, maNV);
    getline(in, hoTen);
    getline(in, ngaySinh);
    getline(in, diaChi);
    getline(in, chucVu);
}

// === Văn phòng ===
void NhanVienVanPhong::Nhap() {
    NhanVien::Nhap();
    cout << "So ngay lam: "; cin >> soNgayLam;
    cout << "Luong ngay: "; cin >> luongNgay;
}
void NhanVienVanPhong::Xuat() {
    NhanVien::Xuat();
    cout << " | Loai: Van phong | Luong: " << TinhLuong() << endl;
}
double NhanVienVanPhong::TinhLuong() { return soNgayLam * luongNgay; }

void NhanVienVanPhong::GhiFile(ofstream& out) {
    out << getLoaiNV() << '\n';
    NhanVien::GhiFile(out);
    out << soNgayLam << '\n' << luongNgay << '\n';
}
void NhanVienVanPhong::DocFile(ifstream& in) {
    NhanVien::DocFile(in);
    in >> soNgayLam; in >> luongNgay; in.ignore();
}

// === Sản xuất ===
void NhanVienSanXuat::Nhap() {
    NhanVien::Nhap();
    cout << "So san pham: "; cin >> soSP;
    cout << "Tien cong moi SP: "; cin >> tienCong;
}
void NhanVienSanXuat::Xuat() {
    NhanVien::Xuat();
    cout << " | Loai: San xuat | Luong: " << TinhLuong() << endl;
}
double NhanVienSanXuat::TinhLuong() { return soSP * tienCong; }

void NhanVienSanXuat::GhiFile(ofstream& out) {
    out << getLoaiNV() << '\n';
    NhanVien::GhiFile(out);
    out << soSP << '\n' << tienCong << '\n';
}
void NhanVienSanXuat::DocFile(ifstream& in) {
    NhanVien::DocFile(in);
    in >> soSP; in >> tienCong; in.ignore();
}

// === Quản lý ===
void NhanVienQuanLy::Nhap() {
    NhanVien::Nhap();
    cout << "Luong co ban: "; cin >> luongCB;
    cout << "He so chuc vu: "; cin >> heSo;
    cout << "Thuong: "; cin >> thuong;
}
void NhanVienQuanLy::Xuat() {
    NhanVien::Xuat();
    cout << " | Loai: Quan ly | Luong: " << TinhLuong() << endl;
}
double NhanVienQuanLy::TinhLuong() { return luongCB * heSo + thuong; }

void NhanVienQuanLy::GhiFile(ofstream& out) {
    out << getLoaiNV() << '\n';
    NhanVien::GhiFile(out);
    out << luongCB << '\n' << heSo << '\n' << thuong << '\n';
}
void NhanVienQuanLy::DocFile(ifstream& in) {
    NhanVien::DocFile(in);
    in >> luongCB >> heSo >> thuong; in.ignore();
}

// ====== PHÒNG BAN ======
void PhongBan::Nhap() {
    cout << "Nhap ma phong ban: "; cin >> maPB;
    cout << "Ten phong ban: "; cin.ignore(); getline(cin, tenPB);
    cout << "Mo ta: "; getline(cin, moTa);
}
void PhongBan::Xuat() {
    cout << "MaPB: " << maPB << " | Ten: " << tenPB << " | Mo ta: " << moTa << endl;
}
void PhongBan::themNhanVien(string maNV) {
    dsNhanVien.push_back(maNV);
}

void PhongBan::GhiFile(ofstream& out) {
    out << maPB << '\n' << tenPB << '\n' << moTa << '\n';
}
void PhongBan::DocFile(ifstream& in) {
    getline(in, maPB);
    getline(in, tenPB);
    getline(in, moTa);
}

// ====== QUẢN LÝ CÔNG TY ======
void QuanLyCongTy::themNhanVien() {
    clearScreen();
    int loai;
    cout << "1. Nhan vien van phong\n2. Nhan vien san xuat\n3. Nhan vien quan ly\nChon loai: ";
    cin >> loai;

    shared_ptr<NhanVien> nv;
    if (loai == 1) nv = make_shared<NhanVienVanPhong>();
    else if (loai == 2) nv = make_shared<NhanVienSanXuat>();
    else if (loai == 3) nv = make_shared<NhanVienQuanLy>();
    else { cout << "Lua chon khong hop le!\n"; return; }

    nv->Nhap();
    dsNV.push_back(nv);
    cout << "Da them nhan vien!\n";
}

void QuanLyCongTy::hienThiToanBoNV() {
    clearScreen();
    cout << "\n=== DANH SACH NHAN VIEN ===\n";
    for (auto& nv : dsNV) nv->Xuat();
}

void QuanLyCongTy::themPhongBan() {
    clearScreen();
    PhongBan pb;
    pb.Nhap();
    dsPB.push_back(pb);
    cout << "Da them phong ban!\n";
}

void QuanLyCongTy::hienThiToanBoPB() {
    clearScreen();
    cout << "\n=== DANH SACH PHONG BAN ===\n";
    for (auto& pb : dsPB) pb.Xuat();
}

void QuanLyCongTy::luuFile() {
    clearScreen();
    ofstream out("data.txt");
    if (!out) {
        cout << "Khong mo duoc file de ghi!\n";
        return;
    }

    out << dsNV.size() << '\n';
    for (auto& nv : dsNV) nv->GhiFile(out);

    out << dsPB.size() << '\n';
    for (auto& pb : dsPB) pb.GhiFile(out);

    cout << "Da luu du lieu vao file data.txt\n";
}

void QuanLyCongTy::docFile() {
    clearScreen();
    ifstream in("data.txt");
    if (!in) {
        cout << "Khong tim thay file data.txt!\n";
        return;
    }

    dsNV.clear();
    dsPB.clear();

    int soNV; in >> soNV; in.ignore();
    for (int i = 0; i < soNV; ++i) {
        string loai;
        getline(in, loai);
        shared_ptr<NhanVien> nv;
        if (loai == "VANPHONG") nv = make_shared<NhanVienVanPhong>();
        else if (loai == "SANXUAT") nv = make_shared<NhanVienSanXuat>();
        else if (loai == "QUANLY") nv = make_shared<NhanVienQuanLy>();
        if (nv) {
            nv->DocFile(in);
            dsNV.push_back(nv);
        }
    }

    int soPB; in >> soPB; in.ignore();
    for (int i = 0; i < soPB; ++i) {
        PhongBan pb;
        pb.DocFile(in);
        dsPB.push_back(pb);
    }

    cout << "Da doc du lieu tu file data.txt\n";
}

// ====== MAIN ======
int main() {
    QuanLyCongTy congTy;
    int chon;

    do {
        clearScreen();
        cout << "=== HE THONG QUAN LY NHAN SU ===\n";
        cout << "1. Them nhan vien\n";
        cout << "2. Hien thi nhan vien\n";
        cout << "3. Them phong ban\n";
        cout << "4. Hien thi phong ban\n";
        cout << "5. Luu du lieu ra file\n";
        cout << "6. Doc du lieu tu file\n";
        cout << "0. Thoat\n";
        cout << "Chon: ";
        cin >> chon;

        switch (chon) {
        case 1: congTy.themNhanVien(); break;
        case 2: congTy.hienThiToanBoNV(); break;
        case 3: congTy.themPhongBan(); break;
        case 4: congTy.hienThiToanBoPB(); break;
        case 5: congTy.luuFile(); break;
        case 6: congTy.docFile(); break;
        case 0: cout << "Tam biet!\n"; break;
        default: cout << "Lua chon khong hop le!\n";
        }

        if (chon != 0) pressEnter();
    } while (chon != 0);

    return 0;
}
