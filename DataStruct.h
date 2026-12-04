#pragma once
#include <string>

using namespace std;

// Cau truc luu chi tiet tung cau hoi ma sinh vien da lam trong bai thi (Cau h)
struct ChiTietCauThi {
    int idCauHoi;
    char dapAnChon; // 'A', 'B', 'C', 'D' hoac '?' neu het gio chua chon
};

// 1. DANH SACH DIEM THI (Danh sach lien ket don)
struct DiemThi {
    string MAMH;
    float Diem;
    int soCau;
    ChiTietCauThi* dsChiTiet; // Mang dong luu danh sach cau hoi va dap an da chon

    DiemThi() : MAMH(""), Diem(0.0f), soCau(0), dsChiTiet(NULL) {}

    DiemThi(string maMH, float diem, int sc = 0, ChiTietCauThi* ct = NULL) {
        MAMH = maMH;
        Diem = diem;
        soCau = sc;
        if (soCau > 0 && ct != NULL) {
            dsChiTiet = new ChiTietCauThi[soCau];
            for (int i = 0; i < soCau; i++) dsChiTiet[i] = ct[i];
        } else {
            dsChiTiet = NULL;
        }
    }

    // Copy Constructor (Deep Copy) tranh loi trung vung nho khi truyen tham tri
    DiemThi(const DiemThi &other) {
        MAMH = other.MAMH;
        Diem = other.Diem;
        soCau = other.soCau;
        if (soCau > 0 && other.dsChiTiet != NULL) {
            dsChiTiet = new ChiTietCauThi[soCau];
            for (int i = 0; i < soCau; i++) dsChiTiet[i] = other.dsChiTiet[i];
        } else {
            dsChiTiet = NULL;
        }
    }

    // Toan tu gan (Deep Copy)
    DiemThi& operator=(const DiemThi &other) {
        if (this != &other) {
            if (dsChiTiet != NULL) delete[] dsChiTiet;
            MAMH = other.MAMH;
            Diem = other.Diem;
            soCau = other.soCau;
            if (soCau > 0 && other.dsChiTiet != NULL) {
                dsChiTiet = new ChiTietCauThi[soCau];
                for (int i = 0; i < soCau; i++) dsChiTiet[i] = other.dsChiTiet[i];
            } else {
                dsChiTiet = NULL;
            }
        }
        return *this;
    }

    ~DiemThi() {
        if (dsChiTiet != NULL) {
            delete[] dsChiTiet;
            dsChiTiet = NULL;
        }
    }
};

struct nodeDiem {
    DiemThi data;
    nodeDiem* next;
    nodeDiem(const DiemThi &dt) : data(dt), next(NULL) {}
};

struct DS_DIEMTHI {
    nodeDiem* head = NULL;
    int soLuong = 0;
};


// 2. DANH SACH SINH VIEN (Danh sach lien ket don)
const string SV_DEFAULT_PASSWORD = "123456";

struct SinhVien {
    string MASV;
    string HO;
    string TEN;
    string PHAI;
    DS_DIEMTHI dsDiem; // Con tro quan ly danh sach diem cac mon da thi
};

struct nodeSV {
    SinhVien data;
    nodeSV* next;
    nodeSV(const SinhVien &sv) : data(sv), next(NULL) {}
};

struct DS_SINHVIEN {
    nodeSV* head = NULL;
    int soLuong = 0;
};


// 3. DANH SACH LOP (Mang con tro toi da 10000 lop)
const int MAX_LOP = 10000;

struct Lop {
    string MALOP;
    string TENLOP;
    DS_SINHVIEN dssv; // Con tro den danh sach sinh vien thuoc lop
};

struct DS_LOP {
    Lop* nodes[MAX_LOP];
    int n = 0;
};


// 4. DANH SACH CAU HOI THI (Danh sach lien ket don)
struct CauHoiThi {
    int Id;
    string NoiDung;
    string A, B, C, D;
    char DapAn; // Chi nhan 'A', 'B', 'C', 'D'
    bool daThi = false; // state de kiem tra cau hoi da duoc thi
};

struct nodeCHT {
    CauHoiThi data;
    nodeCHT* next;
    nodeCHT(const CauHoiThi &cht) : data(cht), next(NULL) {}
};

struct DS_CHT {
    nodeCHT* head = NULL;
    int soLuong = 0;
};


// 5. DANH SACH MON HOC (Cay nhi phan tim kiem - BST)
struct MonHoc {
    string MAMH; // (C15)
    string TENMH;
    DS_CHT dsCHT; // Con tro quan ly danh sach cau hoi thi cua mon
};

struct nodeMH {
    MonHoc data;
    nodeMH *left, *right;
    nodeMH(const MonHoc &mh) : data(mh), left(NULL), right(NULL) {}
};

typedef nodeMH* TREE_MONHOC;