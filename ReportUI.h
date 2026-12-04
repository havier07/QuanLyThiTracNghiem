#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include "DataStruct.h"
#include "DataController.h"
#include "ConsoleUI.h"

using namespace std;

namespace ReportUI {

    // Ve khung tieu de chung cho cac man hinh bao cao
    inline void DrawReportBanner(string title) {
        system("cls");
        ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
        cout << "\n";
        cout << "    ╔══════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "    ║                       HE THONG THI TRAC NGHIEM - PTIT                        ║\n";
        cout << "    ╚══════════════════════════════════════════════════════════════════════════════╝\n";
        ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
        cout << "      >> " << title << " <<\n\n";
        ConsoleUI::SetColor(BLACK, WHITE);
    }

    // =========================================================================
    // CAU H: IN CHI TIET CAC CAU HOI DA THI 1 MON HOC CUA 1 SINH VIEN
    // (Co phan trang, to mau Xanh cho dap an dung va Do cho dap an sai)
    // =========================================================================
    inline void HienThiChiTietBaiThi(SinhVien* sv, nodeMH* nodeMon, DiemThi* dt) {
        int page = 0;
        int itemPerPage = 2; // Hien thi 2 cau hoi / trang de khong bi tran man hinh
        int totalPages = (dt->soCau + itemPerPage - 1) / itemPerPage;
        if (totalPages == 0) totalPages = 1;

        ConsoleUI::ShowCursor(false);
        while (true) {
            DrawReportBanner("CHI TIET BAI THI DA LAM (CAU H)");

            ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
            cout << "    Sinh vien : " << sv->HO << " " << sv->TEN << " (" << sv->MASV << ")\n";
            cout << "    Mon hoc   : " << nodeMon->data.TENMH << " (" << nodeMon->data.MAMH << ")\n";
            cout << "    Diem so   : " << fixed << setprecision(1) << dt->Diem << " / 10.0"
                 << "  |  Tong so cau: " << dt->soCau << " cau\n";
            ConsoleUI::SetColor(BLACK, GRAY);
            cout << "    ────────────────────────────────────────────────────────────────────────────────\n";
            ConsoleUI::SetColor(BLACK, WHITE);

            if (dt->soCau == 0 || dt->dsChiTiet == NULL) {
                cout << "\n    [!] Bai thi nay khong co du lieu chi tiet tung cau.\n";
            } else {
                int startIdx = page * itemPerPage;
                int endIdx = startIdx + itemPerPage;
                if (endIdx > dt->soCau) endIdx = dt->soCau;

                for (int i = startIdx; i < endIdx; i++) {
                    int idCH = dt->dsChiTiet[i].idCauHoi;
                    char chon = dt->dsChiTiet[i].dapAnChon;
                    CauHoiThi* cht = DataController::TimCauHoiTheoID(&(nodeMon->data), idCH);

                    if (cht == NULL) {
                        cout << "    Cau " << (i + 1) << " [ID: " << idCH << "]: (Cau hoi da bi xoa khoi ngan hang de)\n\n";
                        continue;
                    }

                    bool isCorrect = (chon == cht->DapAn);
                    ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
                    cout << "    Cau " << (i + 1) << " [ID #" << cht->Id << "]: ";
                    ConsoleUI::SetColor(BLACK, BRIGHT_WHITE);
                    cout << cht->NoiDung << "\n";

                    // Hien thi 4 phuong an A, B, C, D
                    char labels[4] = {'A', 'B', 'C', 'D'};
                    string texts[4] = {cht->A, cht->B, cht->C, cht->D};

                    for (int k = 0; k < 4; k++) {
                        cout << "       ";
                        if (labels[k] == cht->DapAn) {
                            ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
                            cout << labels[k] << ". " << texts[k] << "  [Dap an dung]\n";
                        } else if (labels[k] == chon && !isCorrect) {
                            ConsoleUI::SetColor(BLACK, LIGHT_RED);
                            cout << labels[k] << ". " << texts[k] << "  [Ban chon - SAI]\n";
                        } else {
                            ConsoleUI::SetColor(BLACK, WHITE);
                            cout << labels[k] << ". " << texts[k] << "\n";
                        }
                    }

                    // Ket luan tung cau
                    cout << "       => SV chon: ";
                    if (isCorrect) {
                        ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
                        cout << chon << " (CHINH XAC)\n\n";
                    } else {
                        ConsoleUI::SetColor(BLACK, LIGHT_RED);
                        cout << (chon == '?' ? "Bo trong" : string(1, chon))
                             << " (SAI - Dap an dung la " << cht->DapAn << ")\n\n";
                    }
                    ConsoleUI::SetColor(BLACK, WHITE);
                }
            }

            ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
            cout << "    Trang " << (page + 1) << "/" << totalPages
                 << "  |  [Phim <- / ->]: Chuyen trang  |  [ESC]: Quay lai";
            ConsoleUI::SetColor(BLACK, WHITE);

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == KEY_LEFT && page > 0) page--;
                else if (key == KEY_RIGHT && page < totalPages - 1) page++;
            } else if (key == KEY_ESC) {
                break;
            }
        }
    }

    // Giao dien chon Sinh vien & Mon hoc de xem chi tiet bai thi (Dung cho ca GV va SV)
    inline void XemChiTietCauHoiDaThi(DS_LOP &dsLop, TREE_MONHOC dsMonHoc, SinhVien* fixedSV = NULL) {
        DrawReportBanner("IN CHI TIET CAC CAU HOI DA THI CUA SINH VIEN");

        SinhVien* sv = fixedSV;
        if (sv == NULL) {
            cout << "    (Nhan ESC de quay lai Menu)\n";
            cout << "    >> Nhap Ma Sinh Vien can xem (VD: N25DCCN098): ";
            string maSV = "";
            if (!ConsoleUI::InputCode(maSV, 15)) return;

            sv = DataController::TimSinhVien(dsLop, maSV);
            if (sv == NULL) {
                ConsoleUI::ShowMessage("Khong tim thay sinh vien co ma: " + maSV, true, 12);
                return;
            }
        }

        if (sv->dsDiem.head == NULL) {
            ConsoleUI::ShowMessage("Sinh vien " + sv->MASV + " hien chua thi mon hoc nao!", true, 12);
            return;
        }

        cout << "\n    Sinh vien: " << sv->HO << " " << sv->TEN << " (" << sv->MASV << ")\n";
        cout << "    Cac mon da thi:\n";
        nodeDiem* p = sv->dsDiem.head;
        while (p != NULL) {
            nodeMH* m = DataController::TimMonHoc(dsMonHoc, p->data.MAMH);
            cout << "      - " << left << setw(10) << p->data.MAMH
                 << ": " << setw(35) << (m ? m->data.TENMH : "N/A")
                 << " (Diem: " << fixed << setprecision(1) << p->data.Diem << ")\n";
            p = p->next;
        }

        cout << "\n    >> Nhap Ma Mon Hoc muon xem chi tiet: ";
        string maMH = "";
        if (!ConsoleUI::InputCode(maMH, 15)) return;

        nodeMH* nodeMon = DataController::TimMonHoc(dsMonHoc, maMH);
        if (nodeMon == NULL) {
            ConsoleUI::ShowMessage("Ma mon hoc khong ton tai trong he thong!", true, 22);
            return;
        }

        DiemThi* dt = DataController::TimDiemThi(sv, maMH);
        if (dt == NULL) {
            ConsoleUI::ShowMessage("Sinh vien chua thi mon hoc " + maMH + "!", true, 22);
            return;
        }

        HienThiChiTietBaiThi(sv, nodeMon, dt);
    }

    // =========================================================================
    // CAU I: IN BANG DIEM THI TRAC NGHIEM MON HOC CUA 1 LOP
    // (Neu sinh vien chua thi thi ghi "Chua thi")
    // =========================================================================
    inline void InBangDiemLop(DS_LOP &dsLop, TREE_MONHOC dsMonHoc) {
        DrawReportBanner("IN BANG DIEM THI TRAC NGHIEM MON HOC CUA 1 LOP (CAU I)");

        if (dsLop.n == 0) {
            ConsoleUI::ShowMessage("Danh sach lop hien dang rong!", true, 10);
            return;
        }

        cout << "    Danh sach cac lop hien co:\n";
        for (int i = 0; i < dsLop.n; i++) {
            cout << "      - " << left << setw(15) << dsLop.nodes[i]->MALOP
                 << ": " << dsLop.nodes[i]->TENLOP
                 << " (" << dsLop.nodes[i]->dssv.soLuong << " SV)\n";
        }

        cout << "\n    >> Nhap Ma Lop can xem diem (ESC de quay lai): ";
        string maLop = "";
        if (!ConsoleUI::InputCode(maLop, 15)) return;

        Lop* lop = DataController::TimLop(dsLop, maLop);
        if (lop == NULL) {
            ConsoleUI::ShowMessage("Ma lop khong ton tai trong he thong!", true, 20);
            return;
        }

        cout << "    >> Nhap Ma Mon Hoc can xem (VD: INT1154): ";
        string maMH = "";
        if (!ConsoleUI::InputCode(maMH, 15)) return;

        nodeMH* mh = DataController::TimMonHoc(dsMonHoc, maMH);
        if (mh == NULL) {
            ConsoleUI::ShowMessage("Mon hoc khong ton tai trong he thong!", true, 20);
            return;
        }

        // Ve bang diem
        DrawReportBanner("BANG DIEM THI TRAC NGHIEM THEO LOP");
        ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
        cout << "      Lop     : " << lop->MALOP << " - " << lop->TENLOP << "\n";
        cout << "      Mon hoc : " << mh->data.MAMH << " - " << mh->data.TENMH << "\n";
        cout << "      Si so   : " << lop->dssv.soLuong << " sinh vien\n";

        ConsoleUI::SetColor(BLACK, WHITE);
        cout << "\n    ┌──────┬───────────────┬──────────────────────────────────┬───────┬──────────┐\n";
        cout << "    │ STT  │ MA SINH VIEN  │ HO VA TEN                        │ PHAI  │ DIEM SO  │\n";
        cout << "    ├──────┼───────────────┼──────────────────────────────────┼───────┼──────────┤\n";

        nodeSV* pSV = lop->dssv.head;
        if (pSV == NULL) {
            cout << "    │ " << left << setw(78) << "Danh sach sinh vien cua lop nay hien dang rong!" << " │\n";
        } else {
            int stt = 1;
            while (pSV != NULL) {
                string hoTen = pSV->data.HO + " " + pSV->data.TEN;
                DiemThi* dt = DataController::TimDiemThi(&(pSV->data), maMH);

                cout << "    │ " << left << setw(4)  << stt++
                     << " │ " << left << setw(13) << pSV->data.MASV
                     << " │ " << left << setw(32) << hoTen
                     << " │ " << left << setw(5)  << pSV->data.PHAI
                     << " │ ";

                if (dt == NULL) {
                    ConsoleUI::SetColor(BLACK, GRAY);
                    cout << left << setw(8) << "Chua thi";
                    ConsoleUI::SetColor(BLACK, WHITE);
                } else {
                    stringstream stream;
                    stream << fixed << setprecision(1) << dt->Diem;
                    if (dt->Diem < 5.0f) ConsoleUI::SetColor(BLACK, LIGHT_RED);
                    else if (dt->Diem >= 8.0f) ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
                    else ConsoleUI::SetColor(BLACK, BRIGHT_WHITE);

                    cout << left << setw(8) << stream.str();
                    ConsoleUI::SetColor(BLACK, WHITE);
                }
                cout << " │\n";
                pSV = pSV->next;
            }
        }
        cout << "    └──────┴───────────────┴──────────────────────────────────┴───────┴──────────┘\n";

        ConsoleUI::ShowMessage("Nhan phim bat ky de quay lai Menu...", false, ConsoleUI::GetCursorY() + 1);
    }

    // Xem bang diem ca nhan cua 1 Sinh vien
    inline void XemBangDiemCaNhan(SinhVien* sv, TREE_MONHOC dsMonHoc) {
        DrawReportBanner("BANG DIEM CA NHAN SINH VIEN");
        ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
        cout << "      Sinh vien: " << sv->HO << " " << sv->TEN << "  |  MSSV: " << sv->MASV << "\n\n";
        ConsoleUI::SetColor(BLACK, WHITE);

        cout << "    ┌──────┬───────────────┬────────────────────────────────────────┬──────────┐\n";
        cout << "    │ STT  │ MA MON HOC    │ TEN MON HOC                            │ DIEM SO  │\n";
        cout << "    ├──────┼───────────────┼────────────────────────────────────────┼──────────┤\n";

        nodeDiem* p = sv->dsDiem.head;
        if (p == NULL) {
            cout << "    │ " << left << setw(72) << "Ban chua thi mon hoc nao!" << " │\n";
        } else {
            int stt = 1;
            while (p != NULL) {
                nodeMH* mh = DataController::TimMonHoc(dsMonHoc, p->data.MAMH);
                string tenMH = (mh != NULL) ? mh->data.TENMH : "N/A";
                stringstream ss;
                ss << fixed << setprecision(1) << p->data.Diem;

                cout << "    │ " << left << setw(4)  << stt++
                     << " │ " << left << setw(13) << p->data.MAMH
                     << " │ " << left << setw(38) << tenMH
                     << " │ ";
                if (p->data.Diem < 5.0f) ConsoleUI::SetColor(BLACK, LIGHT_RED);
                else if (p->data.Diem >= 8.0f) ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
                else ConsoleUI::SetColor(BLACK, BRIGHT_WHITE);

                cout << left << setw(8) << ss.str();
                ConsoleUI::SetColor(BLACK, WHITE);
                cout << " │\n";
                p = p->next;
            }
        }
        cout << "    └──────┴───────────────┴────────────────────────────────────────┴──────────┘\n";
        ConsoleUI::ShowMessage("Nhan phim bat ky de quay lai...", false, ConsoleUI::GetCursorY() + 1);
    }
}