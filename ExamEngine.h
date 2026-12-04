#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <ctime>
#include <cstdlib>
#include "DataStruct.h"
#include "DataController.h"
#include "ConsoleUI.h"
#include "ReportUI.h"

using namespace std;

namespace ExamEngine {

    inline void SwapPointer(CauHoiThi* &a, CauHoiThi* &b) {
        CauHoiThi* temp = a;
        a = b;
        b = temp;
    }

    // Ve khung cau hoi hien tai trong phong thi
    inline void RenderQuestionScreen(nodeMH* nodeMon, CauHoiThi* cht, int idx, int soCauThi, char* baiLam) {
        system("cls");
        ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
        cout << "\n    ╔══════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "    ║                           PHONG THI TRAC NGHIEM                              ║\n";
        cout << "    ╚══════════════════════════════════════════════════════════════════════════════╝\n";

        ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
        cout << "    Mon thi: " << left << setw(38) << (nodeMon->data.TENMH + " (" + nodeMon->data.MAMH + ")")
             << " | Cau hoi: " << (idx + 1) << " / " << soCauThi << "\n";
        ConsoleUI::SetColor(BLACK, GRAY);
        cout << "    ────────────────────────────────────────────────────────────────────────────────\n";

        ConsoleUI::SetColor(BLACK, BRIGHT_WHITE);
        cout << "\n    Cau " << (idx + 1) << " [ID #" << cht->Id << "]: " << cht->NoiDung << "\n\n";

        char opts[4] = {'A', 'B', 'C', 'D'};
        string content[4] = {cht->A, cht->B, cht->C, cht->D};

        for (int k = 0; k < 4; k++) {
            if (baiLam[idx] == opts[k]) {
                ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                cout << "      [ " << opts[k] << " ] " << content[k] << "   \n\n";
            } else {
                ConsoleUI::SetColor(BLACK, WHITE);
                cout << "        " << opts[k] << ".  " << content[k] << "\n\n";
            }
        }

        ConsoleUI::SetColor(BLACK, GRAY);
        cout << "    ────────────────────────────────────────────────────────────────────────────────\n";

        // Thanh tien do cac cau da chon dap an
        ConsoleUI::SetColor(BLACK, WHITE);
        cout << "    Tien do: ";
        int maxShow = (soCauThi > 20) ? 20 : soCauThi;
        for (int i = 0; i < maxShow; i++) {
            if (i == idx) ConsoleUI::SetColor(YELLOW, BLACK);
            else if (baiLam[i] != '?') ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
            else ConsoleUI::SetColor(BLACK, GRAY);
            cout << (i + 1) << ":" << baiLam[i] << " ";
        }
        if (soCauThi > 20) cout << "...";

        ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
        cout << "\n\n    [A/B/C/D]: Chon dap an  |  [<- / ->]: Chuyen cau  |  [ENTER]: Nop bai som";
        ConsoleUI::SetColor(BLACK, WHITE);
    }

    // Cap nhat dong ho dem nguoc tai goc tren ma khong can ve lai toan man hinh
    inline void UpdateTimerDisplay(int remainingSec) {
        int mins = remainingSec / 60;
        int secs = remainingSec % 60;
        ConsoleUI::gotoXY(56, 2);
        if (remainingSec <= 30) ConsoleUI::SetColor(RED, BRIGHT_WHITE);
        else ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
        cout << " THOI GIAN: " << right << setfill('0') << setw(2) << mins << ":"
             << setw(2) << secs << setfill(' ') << " ";
        ConsoleUI::SetColor(BLACK, WHITE);
    }

    // Bat dau ca thi (Neu sv == NULL thi chay o che do Giao Vien Thi Thu)
    inline void BatDauThi(SinhVien* sv, TREE_MONHOC dsMonHoc) {
        ReportUI::DrawReportBanner(sv != NULL ? "PHONG THI TRAC NGHIEM SINH VIEN (CAU G)" : "CHE DO THI THU (DANH CHO GIAO VIEN)");

        if (dsMonHoc == NULL) {
            ConsoleUI::ShowMessage("He thong chua co mon hoc nao!", true, 12);
            return;
        }

        cout << "    (Nhan ESC bat ky luc nao de huy va quay lai)\n\n";
        cout << "    >> Nhap Ma Mon Hoc muon thi (VD: INT1154): ";
        string maMH = "";
        if (!ConsoleUI::InputCode(maMH, 15)) return;

        nodeMH* nodeMon = DataController::TimMonHoc(dsMonHoc, maMH);
        if (nodeMon == NULL) {
            ConsoleUI::ShowMessage("Mon hoc khong ton tai trong he thong!", true, 14);
            return;
        }

        // Kiem tra sinh vien da thi mon nay chua
        if (sv != NULL) {
            DiemThi* daThi = DataController::TimDiemThi(sv, maMH);
            if (daThi != NULL) {
                stringstream ss;
                ss << fixed << setprecision(1) << daThi->Diem;
                ConsoleUI::ShowMessage("Ban da thi mon nay roi! Diem hien tai: " + ss.str(), true, 14);
                return;
            }
        }

        int tongSoCau = 0;
        nodeCHT* pDem = nodeMon->data.dsCHT.head;
        while (pDem != NULL) {
            // Chi chon nhung cau hoi CHUA TUNG DUOC THI
            if (!pDem->data.daThi) tongSoCau++;
            pDem = pDem->next;
        }

        if (tongSoCau == 0) {
            ConsoleUI::ShowMessage("Ngan hang de mon nay da het cau hoi hop le (da thi het)!", true, 14);
            return;
        }

        cout << "    Mon hoc   : " << nodeMon->data.TENMH << " (Hien co " << tongSoCau << " cau chua thi)\n\n";

        // Su dung CTC 1 (InputNumber) de nhap so cau hoi va so phut thi
        int soCauThi = 0;
        cout << "    >> Nhap so cau hoi thi (Tu 1 den " << tongSoCau << "): ";
        if (!ConsoleUI::InputNumber(soCauThi, 4, 1, tongSoCau)) return;

        int soPhutThi = 0;
        cout << "    >> Nhap thoi gian thi (So phut, tu 1 den 180): ";
        if (!ConsoleUI::InputNumber(soPhutThi, 3, 1, 180)) return;

        // Thuat toan tron de ngau nhien Fisher-Yates Shuffle tren mang con tro tam
        CauHoiThi** arrCHT = new CauHoiThi*[tongSoCau];
        nodeCHT* pCHT = nodeMon->data.dsCHT.head;
        int idx = 0;
        while (pCHT != NULL) {
            if (!pCHT->data.daThi) {
                arrCHT[idx++] = &(pCHT->data);
            }
            pCHT = pCHT->next;
        }

        srand((unsigned int)time(NULL));
        for (int i = tongSoCau - 1; i > 0; i--) {
            int j = rand() % (i + 1);
            SwapPointer(arrCHT[i], arrCHT[j]);
        }

        // Khoi tao mang dap an cua thi sinh bang '?' (Tranh loi vung nho rac khi het gio)
        char* baiLam = new char[soCauThi];
        for (int i = 0; i < soCauThi; i++) baiLam[i] = '?';

        int timeLimit = soPhutThi * 60;
        time_t startTime = time(NULL);
        int lastRemaining = -1;
        int currentQ = 0;
        bool hetGio = false;
        bool dangThi = true;

        ConsoleUI::ShowCursor(false);
        RenderQuestionScreen(nodeMon, arrCHT[currentQ], currentQ, soCauThi, baiLam);

        // Vong lap thi thoi gian thuc (Non-blocking loop)
        while (dangThi) {
            int elapsed = (int)(time(NULL) - startTime);
            int remaining = timeLimit - elapsed;

            if (remaining <= 0) {
                UpdateTimerDisplay(0);
                hetGio = true;
                break;
            }

            if (remaining != lastRemaining) {
                UpdateTimerDisplay(remaining);
                lastRemaining = remaining;
            }

            if (_kbhit()) {
                int key = _getch();
                if (key == 0 || key == 224) {
                    key = _getch();
                    if (key == KEY_LEFT && currentQ > 0) {
                        currentQ--;
                        RenderQuestionScreen(nodeMon, arrCHT[currentQ], currentQ, soCauThi, baiLam);
                        UpdateTimerDisplay(remaining);
                    } else if (key == KEY_RIGHT && currentQ < soCauThi - 1) {
                        currentQ++;
                        RenderQuestionScreen(nodeMon, arrCHT[currentQ], currentQ, soCauThi, baiLam);
                        UpdateTimerDisplay(remaining);
                    }
                } else if (key == KEY_ENTER) {
                    if (ConsoleUI::ConfirmDialog("Ban co chac chan muon nop bai som khong?", 24)) {
                        dangThi = false;
                    } else {
                        RenderQuestionScreen(nodeMon, arrCHT[currentQ], currentQ, soCauThi, baiLam);
                        UpdateTimerDisplay(remaining);
                    }
                } else {
                    char ans = (char)toupper(key);
                    if (ans >= 'A' && ans <= 'D') {
                        baiLam[currentQ] = ans;
                        if (currentQ < soCauThi - 1) currentQ++;
                        RenderQuestionScreen(nodeMon, arrCHT[currentQ], currentQ, soCauThi, baiLam);
                        UpdateTimerDisplay(remaining);
                    }
                }
            }
            Sleep(50);
        }

        // Cham diem va dong goi chi tiet bai thi
        int soCauDung = 0;
        ChiTietCauThi* dsChiTiet = new ChiTietCauThi[soCauThi];
        for (int i = 0; i < soCauThi; i++) {
            dsChiTiet[i].idCauHoi = arrCHT[i]->Id;
            dsChiTiet[i].dapAnChon = baiLam[i];

            arrCHT[i]->daThi = true;

            if (baiLam[i] == arrCHT[i]->DapAn) {
                soCauDung++;
            }
        }

        float diem = ((float)soCauDung / soCauThi) * 10.0f;
        // Lam tron 1 chu so thap phan
        diem = (int)(diem * 10.0f + 0.5f) / 10.0f;

        DiemThi ketQua(maMH, diem, soCauThi, dsChiTiet);
        if (sv != NULL) {
            DataController::ThemDiemThi(sv, ketQua);
        }

        // Hien thi man hinh ket qua tong ket
        ReportUI::DrawReportBanner("KET QUA BAI THI TRAC NGHIEM");
        if (hetGio) {
            ConsoleUI::SetColor(BLACK, LIGHT_RED);
            cout << "    [!] DA HET THOI GIAN LAM BAI! HE THONG TU DONG THU BAI.\n\n";
        }

        ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
        cout << "    ┌──────────────────────────────────────────────────────────────┐\n";
        if (sv != NULL) {
            cout << "    │  Thi sinh    : " << left << setw(45) << (sv->HO + " " + sv->TEN + " (" + sv->MASV + ")") << "│\n";
        } else {
            cout << "    │  Thi sinh    : " << left << setw(45) << "GIAO VIEN (Thi thu nghiem)" << "│\n";
        }
        cout << "    │  Mon thi     : " << left << setw(45) << (nodeMon->data.TENMH + " (" + maMH + ")") << "│\n";
        cout << "    │  So cau dung : " << left << setw(45) << (to_string(soCauDung) + " / " + to_string(soCauThi) + " cau") << "│\n";
        stringstream ssDiem;
        ssDiem << fixed << setprecision(1) << diem << " / 10.0 diem";
        cout << "    │  DIEM SO     : " << left << setw(45) << ssDiem.str() << "│\n";
        cout << "    └──────────────────────────────────────────────────────────────┘\n";
        ConsoleUI::SetColor(BLACK, WHITE);

        if (ConsoleUI::ConfirmDialog("Ban co muon xem lai chi tiet tung cau da lam khong?", 18)) {
            SinhVien tempSV;
            if (sv != NULL) tempSV = *sv;
            else { tempSV.MASV = "GV"; tempSV.HO = "Giao"; tempSV.TEN = "Vien"; }
            ReportUI::HienThiChiTietBaiThi(&tempSV, nodeMon, &ketQua);
        }

        delete[] dsChiTiet;
        delete[] arrCHT;
        delete[] baiLam;
    }
}