#pragma once
#include "DataStruct.h"
#include "DataController.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>

using namespace std;

namespace FileIO {
    // Tu dong do tim thu muc database/ du chay .exe o bat ky thu muc nao
    inline string GetDBFolder() {
        const char* folders[] = { "database/", "../database/", "../../database/", "" };
        for (int i = 0; i < 4; i++) {
            ifstream fin(string(folders[i]) + "DS_LOP.txt");
            if (fin.is_open()) {
                fin.close();
                return string(folders[i]);
            }
        }
        return "database/";
    }

    inline string GetPath(const string &fileName) {
        static string folder = GetDBFolder();
        return folder + fileName;
    }

    // Xoa ky tu '\r' o cuoi dong (tranh loi khi doc file TXT tren Windows/Linux)
    inline void CleanString(string &str) {
        while (!str.empty() && (str.back() == '\r' || str.back() == '\n' || str.back() == ' ')) {
            str.pop_back();
        }
    }

    // 1. DOC / GHI FILE LOP HANH CHINH (DS_LOP.txt)

    inline void LoadLop(DS_LOP &ds) {
        ifstream fin(GetPath("DS_LOP.txt"));
        if (!fin.is_open()) return;

        string line;
        getline(fin, line); // Bo qua dong so luong dau tien

        while (getline(fin, line)) {
            CleanString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            string maLop, tenLop;
            getline(ss, maLop, ',');
            getline(ss, tenLop);
            CleanString(maLop);
            CleanString(tenLop);

            if (!maLop.empty()) {
                Lop* lopMoi = new Lop;
                lopMoi->MALOP = maLop;
                lopMoi->TENLOP = tenLop;
                lopMoi->dssv.head = NULL;
                lopMoi->dssv.soLuong = 0;
                if (!DataController::ThemLop(ds, lopMoi)) {
                    delete lopMoi;
                }
            }
        }
        fin.close();
    }

    inline void SaveLop(DS_LOP &ds) {
        ofstream fout(GetPath("DS_LOP.txt"));
        if (!fout.is_open()) return;

        fout << ds.n << "\n";
        for (int i = 0; i < ds.n; i++) {
            fout << ds.nodes[i]->MALOP << "," << ds.nodes[i]->TENLOP << "\n";
        }
        fout.close();
    }

    // 2. DOC / GHI FILE MON HOC (DS_MONHOC.txt)

    inline void LoadMonHoc(TREE_MONHOC &root) {
        ifstream fin(GetPath("DS_MONHOC.txt"));
        if (!fin.is_open()) return;

        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            CleanString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            MonHoc mh;
            getline(ss, mh.MAMH, ',');
            getline(ss, mh.TENMH);
            CleanString(mh.MAMH);
            CleanString(mh.TENMH);
            mh.dsCHT.head = NULL;
            mh.dsCHT.soLuong = 0;

            if (!mh.MAMH.empty()) {
                DataController::ThemMonHoc(root, mh);
            }
        }
        fin.close();
    }

    // Duyet Tien tu (NLR) de ghi cay BST ra file TXT (Khi doc lai se tai tao dung cau truc cay)
    inline void GhiNodeMonHocNLR(TREE_MONHOC root, ofstream &fout) {
        if (root == NULL) return;
        fout << root->data.MAMH << "," << root->data.TENMH << "\n";
        GhiNodeMonHocNLR(root->left, fout);
        GhiNodeMonHocNLR(root->right, fout);
    }

    inline void SaveMonHoc(TREE_MONHOC root) {
        ofstream fout(GetPath("DS_MONHOC.txt"));
        if (!fout.is_open()) return;

        int total = DataController::DemSoMonHoc(root);
        fout << total << "\n";
        GhiNodeMonHocNLR(root, fout);
        fout.close();
    }

    // 3. DOC / GHI FILE SINH VIEN (DS_SINHVIEN.txt)

    inline void LoadSinhVien(DS_LOP &dsLop) {
        ifstream fin(GetPath("DS_SINHVIEN.txt"));
        if (!fin.is_open()) return;

        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            CleanString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            string maSV, maLop, ho, ten, phai;
            getline(ss, maSV, ',');
            getline(ss, maLop, ',');
            getline(ss, ho, ',');
            getline(ss, ten, ',');
            getline(ss, phai, ',');

            CleanString(maSV); CleanString(maLop);
            CleanString(ho);   CleanString(ten);
            CleanString(phai);

            Lop* lop = DataController::TimLop(dsLop, maLop);
            if (lop != NULL && DataController::TimSinhVien(dsLop, maSV) == NULL) {
                SinhVien sv;
                sv.MASV = maSV;
                sv.HO = ho;
                sv.TEN = ten;
                sv.PHAI = phai;
                DataController::ThemSinhVienVaoLop(lop, sv);
            }
        }
        fin.close();
    }

    inline void SaveSinhVien(DS_LOP &dsLop) {
        ofstream fout(GetPath("DS_SINHVIEN.txt"));
        if (!fout.is_open()) return;

        int totalSV = 0;
        for (int i = 0; i < dsLop.n; i++) totalSV += dsLop.nodes[i]->dssv.soLuong;

        fout << totalSV << "\n";
        for (int i = 0; i < dsLop.n; i++) {
            string maLop = dsLop.nodes[i]->MALOP;
            nodeSV* p = dsLop.nodes[i]->dssv.head;
            while (p != NULL) {
                fout << p->data.MASV << ","
                     << maLop << ","
                     << p->data.HO << ","
                     << p->data.TEN << ","
                     << p->data.PHAI << "\n";
                p = p->next;
            }
        }
        fout.close();
    }

    // 4. DOC / GHI FILE CAU HOI THI (DS_CAUHOI.txt)

    inline void LoadCauHoiThi(TREE_MONHOC root, int &maCauHoiTuDong) {
        ifstream fin(GetPath("DS_CAUHOI.txt"));
        if (!fin.is_open()) return;

        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            CleanString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            string id_str, maMH, noiDung, a, b, c, d, dapAn_str;

            getline(ss, id_str, ',');
            getline(ss, maMH, ',');
            getline(ss, noiDung, ',');
            getline(ss, a, ',');
            getline(ss, b, ',');
            getline(ss, c, ',');
            getline(ss, d, ',');
            getline(ss, dapAn_str);

            CleanString(id_str); CleanString(maMH); CleanString(dapAn_str);

            nodeMH* nodeMon = DataController::TimMonHoc(root, maMH);
            if (nodeMon != NULL && !id_str.empty() && !dapAn_str.empty()) {
                int id = stoi(id_str);
                CauHoiThi cht = {id, noiDung, a, b, c, d, (char)toupper(dapAn_str[0])};
                DataController::ThemCauHoiThi(&(nodeMon->data), cht);

                if (id >= maCauHoiTuDong) maCauHoiTuDong = id + 1;
            }
        }
        fin.close();
    }

    inline void DemTongCauHoiNLR(TREE_MONHOC root, int &count) {
        if (root == NULL) return;
        count += root->data.dsCHT.soLuong;
        DemTongCauHoiNLR(root->left, count);
        DemTongCauHoiNLR(root->right, count);
    }

    inline void GhiCauHoiNLR(TREE_MONHOC root, ofstream &fout) {
        if (root == NULL) return;
        nodeCHT* p = root->data.dsCHT.head;
        while (p != NULL) {
            fout << p->data.Id << ","
                 << root->data.MAMH << ","
                 << p->data.NoiDung << ","
                 << p->data.A << ","
                 << p->data.B << ","
                 << p->data.C << ","
                 << p->data.D << ","
                 << p->data.DapAn << "\n";
            p = p->next;
        }
        GhiCauHoiNLR(root->left, fout);
        GhiCauHoiNLR(root->right, fout);
    }

    inline void SaveCauHoiThi(TREE_MONHOC root) {
        ofstream fout(GetPath("DS_CAUHOI.txt"));
        if (!fout.is_open()) return;

        int totalCHT = 0;
        DemTongCauHoiNLR(root, totalCHT);
        fout << totalCHT << "\n";
        GhiCauHoiNLR(root, fout);
        fout.close();
    }

    // 5. DOC / GHI FILE DIEM THI & CHI TIET BAI LAM (DS_DIEMTHI.txt)

    inline char LayDapAnSai(char dapAnDung) {
        if (dapAnDung != 'A') return 'A';
        return 'B';
    }

    inline void LoadDiemThi(DS_LOP &dsLop, TREE_MONHOC dsMonHoc) {
        ifstream fin(GetPath("DS_DIEMTHI.txt"));
        if (!fin.is_open()) return;

        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            CleanString(line);
            if (line.empty()) continue;

            stringstream ss(line);
            string maSV, maMH, diem_str, soCau_str, chiTiet_str;

            getline(ss, maSV, ',');
            getline(ss, maMH, ',');
            getline(ss, diem_str, ',');
            getline(ss, soCau_str, ',');
            getline(ss, chiTiet_str);

            CleanString(maSV); CleanString(maMH); CleanString(diem_str);
            CleanString(soCau_str); CleanString(chiTiet_str);

            SinhVien* sv = DataController::TimSinhVien(dsLop, maSV);
            if (sv == NULL || diem_str.empty()) continue;

            float diem = stof(diem_str);
            DiemThi dt(maMH, diem, 0, NULL);

            // Neu dong du lieu da co san lich su chi tiet cau hoi (Dinh dang: Id1:Ans1|Id2:Ans2)
            if (!soCau_str.empty() && !chiTiet_str.empty()) {
                int soCau = stoi(soCau_str);
                if (soCau > 0) {
                    dt.soCau = soCau;
                    dt.dsChiTiet = new ChiTietCauThi[soCau];
                    stringstream ssCT(chiTiet_str);
                    string token;
                    int idx = 0;
                    // while (getline(ssCT, token, '|') && idx < soCau) {
                    //     size_t pos = token.find(':');
                    //     if (pos != string::npos) {
                    //         dt.dsChiTiet[idx].idCauHoi = stoi(token.substr(0, pos));
                    //         dt.dsChiTiet[idx].dapAnChon = token[pos + 1];
                    //         idx++;
                    //     }
                    // }
                    while (getline(ssCT, token, '|') && idx < soCau) {
                        size_t pos = token.find(':');
                        if (pos != string::npos) {
                            int idCH = stoi(token.substr(0, pos));
                            dt.dsChiTiet[idx].idCauHoi = idCH;
                            dt.dsChiTiet[idx].dapAnChon = token[pos + 1];

                            // Kich hoat trang thai daThi cho cau hoi
                            nodeMH* mNode = DataController::TimMonHoc(dsMonHoc, maMH);
                            if (mNode != NULL) {
                                CauHoiThi* cht = DataController::TimCauHoiTheoID(&(mNode->data), idCH);
                                if (cht != NULL) cht->daThi = true;
                            }
                            idx++;
                        }
                    }
                    dt.soCau = idx;
                }
            }
            // Tuong thich nguoc: Neu file cu chi co 3 cot (MASV,MAMH,DIEM), tu dong anh xa cau hoi cua mon do
            else {
                nodeMH* nodeMon = DataController::TimMonHoc(dsMonHoc, maMH);
                if (nodeMon != NULL && nodeMon->data.dsCHT.soLuong > 0) {
                    int nCau = nodeMon->data.dsCHT.soLuong;
                    int soCauDung = (int)((diem / 10.0f) * nCau + 0.5f);
                    dt.soCau = nCau;
                    dt.dsChiTiet = new ChiTietCauThi[nCau];

                    nodeCHT* pCHT = nodeMon->data.dsCHT.head;
                    int idx = 0;
                    while (pCHT != NULL && idx < nCau) {
                        dt.dsChiTiet[idx].idCauHoi = pCHT->data.Id;
                        if (idx < soCauDung) dt.dsChiTiet[idx].dapAnChon = pCHT->data.DapAn;
                        else dt.dsChiTiet[idx].dapAnChon = LayDapAnSai(pCHT->data.DapAn);
                        idx++;
                        pCHT = pCHT->next;
                    }
                }
            }

            DataController::ThemDiemThi(sv, dt);
        }
        fin.close();
    }

    inline void SaveDiemThi(DS_LOP &dsLop) {
        ofstream fout(GetPath("DS_DIEMTHI.txt"));
        if (!fout.is_open()) return;

        int totalDiem = 0;
        for (int i = 0; i < dsLop.n; i++) {
            nodeSV* pSV = dsLop.nodes[i]->dssv.head;
            while (pSV != NULL) {
                totalDiem += pSV->data.dsDiem.soLuong;
                pSV = pSV->next;
            }
        }

        fout << totalDiem << "\n";
        for (int i = 0; i < dsLop.n; i++) {
            nodeSV* pSV = dsLop.nodes[i]->dssv.head;
            while (pSV != NULL) {
                nodeDiem* pD = pSV->data.dsDiem.head;
                while (pD != NULL) {
                    fout << pSV->data.MASV << ","
                         << pD->data.MAMH << ","
                         << fixed << setprecision(1) << pD->data.Diem;

                    if (pD->data.soCau > 0 && pD->data.dsChiTiet != NULL) {
                        fout << "," << pD->data.soCau << ",";
                        for (int k = 0; k < pD->data.soCau; k++) {
                            if (k > 0) fout << "|";
                            fout << pD->data.dsChiTiet[k].idCauHoi << ":" << pD->data.dsChiTiet[k].dapAnChon;
                        }
                    }
                    fout << "\n";
                    pD = pD->next;
                }
                pSV = pSV->next;
            }
        }
        fout.close();
    }

    // Luu dong bo toan bo Co so du lieu xuong cac file TXT
    inline void SaveAll(DS_LOP &dsLop, TREE_MONHOC dsMonHoc) {
        SaveLop(dsLop);
        SaveSinhVien(dsLop);
        SaveMonHoc(dsMonHoc);
        SaveCauHoiThi(dsMonHoc);
        SaveDiemThi(dsLop);
    }

    // Nap lai toan bo du lieu tu thu muc database/ vao RAM (Xoa sach RAM cu truoc khi nap)
    inline void LoadAll(DS_LOP &dsLop, TREE_MONHOC &dsMonHoc, int &maCauHoiTuDong) {
        DataController::GiaiPhongCayMonHoc(dsMonHoc);
        DataController::GiaiPhongDanhSachLop(dsLop);
        DataController::XoaLichSuUndoRedo();
        maCauHoiTuDong = 1;

        LoadLop(dsLop);
        LoadSinhVien(dsLop);
        LoadMonHoc(dsMonHoc);
        LoadCauHoiThi(dsMonHoc, maCauHoiTuDong);
        LoadDiemThi(dsLop, dsMonHoc);
    }

    // Dem so dong du lieu thuc te trong 1 file TXT tren o dia de doi chieu
    inline int CountLinesInFile(const string &fileName) {
        ifstream fin(GetPath(fileName));
        if (!fin.is_open()) return -1;
        string line;
        if (!getline(fin, line)) return 0; // Bo qua dong header so luong
        int count = 0;
        while (getline(fin, line)) {
            CleanString(line);
            if (!line.empty()) count++;
        }
        fin.close();
        return count;
    }

    struct DiffReport {
        int ramCount[5];
        int diskCount[5];
        bool isDiff[5];
        bool hasAnyDiff;
    };

    // Doi chieu 5 danh sach giua RAM (CMD hien tai) va Database tren o dia
    inline DiffReport CompareRAMWithDatabase(DS_LOP &dsLop, TREE_MONHOC dsMonHoc) {
        DiffReport rep;
        rep.ramCount[0] = dsLop.n;
        rep.ramCount[1] = DataController::DemTongSinhVien(dsLop);
        rep.ramCount[2] = DataController::DemSoMonHoc(dsMonHoc);
        rep.ramCount[3] = DataController::DemTongCauHoi(dsMonHoc);
        rep.ramCount[4] = DataController::DemTongDiemThi(dsLop);

        const char* files[5] = {
            "DS_LOP.txt", "DS_SINHVIEN.txt", "DS_MONHOC.txt",
            "DS_CAUHOI.txt", "DS_DIEMTHI.txt"
        };

        rep.hasAnyDiff = false;
        for (int i = 0; i < 5; i++) {
            rep.diskCount[i] = CountLinesInFile(files[i]);
            rep.isDiff[i] = (rep.ramCount[i] != rep.diskCount[i]) || (DataController::g_UndoStack.count > 0);
            if (rep.isDiff[i]) rep.hasAnyDiff = true;
        }
        return rep;
    }
}