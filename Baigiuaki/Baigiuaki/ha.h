#ifndef HA_H
#define HA_H

#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <algorithm>
#include <fstream>
#include <limits>

using namespace std;

void clearScreen();
void pressEnter();

// ======= CLASS NHÂN VIÊN CƠ SỞ =======
class NhanVien {
protected:
    string maNV;
    string hoTen;
    string ngaySinh;
    string diaChi;
    string chucVu;

public:
    virtual void Nhap();
    virtual void Xuat();
    virtual double TinhLuong() = 0;
    virtual string getLoaiNV() = 0;

    string getMaNV() { return maNV; }
    string getHoTen() { return hoTen; }
    virtual void GhiFile(ofstream& out);
    virtual void DocFile(ifstream& in);
    virtual ~NhanVien() = default;
};

// ======= NHÂN VIÊN VĂN PHÒNG =======
class NhanVienVanPhong : public NhanVien {
private:
    int soNgayLam;
    double luongNgay;
public:
    void Nhap() override;
    void Xuat() override;
    double TinhLuong() override;
    string getLoaiNV() override { return "VANPHONG"; }
    void GhiFile(ofstream& out) override;
    void DocFile(ifstream& in) override;
};

// ======= NHÂN VIÊN SẢN XUẤT =======
class NhanVienSanXuat : public NhanVien {
private:
    int soSP;
    double tienCong;
public:
    void Nhap() override;
    void Xuat() override;
    double TinhLuong() override;
    string getLoaiNV() override { return "SANXUAT"; }
    void GhiFile(ofstream& out) override;
    void DocFile(ifstream& in) override;
};

// ======= NHÂN VIÊN QUẢN LÝ =======
class NhanVienQuanLy : public NhanVien {
private:
    double luongCB, heSo, thuong;
public:
    void Nhap() override;
    void Xuat() override;
    double TinhLuong() override;
    string getLoaiNV() override { return "QUANLY"; }
    void GhiFile(ofstream& out) override;
    void DocFile(ifstream& in) override;
};

// ======= PHÒNG BAN =======
class PhongBan {
private:
    string maPB, tenPB, moTa;
    vector<string> dsNhanVien;
public:
    void Nhap();
    void Xuat();
    string getMaPB() { return maPB; }
    void themNhanVien(string maNV);
    void GhiFile(ofstream& out);
    void DocFile(ifstream& in);
};

// ======= QUẢN LÝ CÔNG TY =======
class QuanLyCongTy {
private:
    vector<shared_ptr<NhanVien>> dsNV;
    vector<PhongBan> dsPB;
public:
    void themNhanVien();
    void hienThiToanBoNV();
    void themPhongBan();
    void hienThiToanBoPB();

    void luuFile();
    void docFile();
};

#endif
