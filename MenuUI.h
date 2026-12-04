#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <conio.h>
#include "ConsoleUI.h"
#include "DataStruct.h"
#include "DataController.h"
#include "ReportUI.h"
#include "FileIO.h"

using namespace std;

namespace MenuUI {
    inline string ToUpperStr(string s) {
        string res = "";
        for (char c : s) res += (char)toupper(c);
        return res;
    }

    // Ve Header tieu chuan
    inline void DrawHeader(string title) {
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

    // Menu tuong tac bang phim mui ten Len/Xuong
    inline int InteractiveMenu(string options[], int numOptions, string title, string subInfo = "") {
        int currentSelect = 0;
        DrawHeader(title);
        if (!subInfo.empty()) {
            ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
            cout << "      " << subInfo << "\n\n";
            ConsoleUI::SetColor(BLACK, WHITE);
        }
        ConsoleUI::ShowCursor(false);

        int startY = subInfo.empty() ? 7 : 9;

        while (true) {
            for (int i = 0; i < numOptions; i++) {
                ConsoleUI::gotoXY(8, startY + i * 2);
                if (i == currentSelect) {
                    ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                    cout << "  ►  " << left << setw(58) << options[i] << "  ◄  ";
                } else {
                    ConsoleUI::SetColor(BLACK, WHITE);
                    cout << "     " << left << setw(58) << options[i] << "     ";
                }
            }

            ConsoleUI::gotoXY(8, startY + numOptions * 2 + 1);
            ConsoleUI::SetColor(BLACK, GRAY);
            cout << "[Phim Len/Xuong]: Di chuyen   |   [ENTER]: Chon   |   [ESC]: Thoat/Quay lai";
            ConsoleUI::SetColor(BLACK, WHITE);

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == KEY_UP) {
                    currentSelect = (currentSelect - 1 + numOptions) % numOptions;
                } else if (key == KEY_DOWN) {
                    currentSelect = (currentSelect + 1) % numOptions;
                }
            } else if (key == KEY_ENTER) {
                ConsoleUI::ShowCursor(true);
                return currentSelect;
            } else if (key == KEY_ESC) {
                ConsoleUI::ShowCursor(true);
                return numOptions - 1; // Mặc định chọn mục cuối (Thoát / Đăng xuất)
            }
        }
    }

    // =========================================================================
    // TRINH DUYET DEBUG 5 DATABASE TRUC QUAN (MO BANG PHIM [F7 / F12] TU LOGIN)
    // Ho tro: Xem cau truc RAM/Con tro, Kiem tra File, Dang nhap nhanh 1 cham
    // =========================================================================

    struct DebugSVItem {
        Lop* lop;
        nodeSV* node;
    };

    struct DebugMHItem {
        nodeMH* node;
        nodeMH* parent;
        int depth;
        string branch; // "ROOT", "LEFT", "RIGHT"
    };

    struct DebugCHTItem {
        nodeMH* mon;
        nodeCHT* node;
    };

    struct DebugDiemItem {
        Lop* lop;
        SinhVien* sv;
        nodeDiem* node;
    };

    inline void CollectBSTDebug(TREE_MONHOC root, nodeMH* parent, int depth, string branch, DebugMHItem arr[], int &idx) {
        if (root == NULL) return;
        CollectBSTDebug(root->left, root, depth + 1, "Con Trai (L)", arr, idx);
        arr[idx++] = {root, parent, depth, branch};
        CollectBSTDebug(root->right, root, depth + 1, "Con Phai (R)", arr, idx);
    }

    inline string PtrToHex(const void* ptr) {
        if (ptr == NULL) return "NULL (0x0)";
        stringstream ss;
        ss << "0x" << hex << uppercase << ((unsigned long long)ptr & 0xFFFFFF);
        return ss.str();
    }

    // Tra ve chuoi role ("GV" hoac "SV_...") neu user nhan ENTER de Dang nhap nhanh tu bang Debug
    inline string DebugDatabaseInspector(DS_LOP &dsLop, TREE_MONHOC &dsMonHoc, int &maCauHoiTuDong) {
        int activeTab = 0; // 0: LOP, 1: SV, 2: MONHOC, 3: CAUHOI, 4: DIEMTHI
        int current = 0;
        int pageSize = 8;

        const char* tabNames[5] = {
            "1.DS_LOP", "2.DS_SINHVIEN", "3.DS_MONHOC(BST)",
            "4.DS_CAUHOI", "5.DS_DIEMTHI"
        };
        const char* fileNames[5] = {
            "DS_LOP.txt", "DS_SINHVIEN.txt", "DS_MONHOC.txt",
            "DS_CAUHOI.txt", "DS_DIEMTHI.txt"
        };

        system("cls");
        ConsoleUI::ShowCursor(false);
        FileIO::DiffReport rep = FileIO::CompareRAMWithDatabase(dsLop, dsMonHoc);

        while (true) {
            ConsoleUI::gotoXY(0, 0);
            ConsoleUI::ShowCursor(false);

            // 1. HEADER & HEALTH BAR
            ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            cout << "\n    ╔══════════════════════════════════════════════════════════════════════════════════════════╗      \n";
            cout << "    ║             TRINH DUYET DEBUG & KIEM DINH CAU TRUC DU LIEU (5 DATABASES)                 ║      \n";
            cout << "    ╚══════════════════════════════════════════════════════════════════════════════════════════╝      \n";

            ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
            cout << "    Thu muc DB: " << left << setw(14) << FileIO::GetDBFolder()
                 << " | File: " << setw(16) << fileNames[activeTab]
                 << " | RAM: " << right << setw(3) << rep.ramCount[activeTab] << " dong / Disk: "
                 << left << setw(4) << (rep.diskCount[activeTab] >= 0 ? to_string(rep.diskCount[activeTab]) : "Loi!") << " dong ";
            if (rep.diskCount[activeTab] >= 0 && rep.ramCount[activeTab] == rep.diskCount[activeTab]) {
                ConsoleUI::SetColor(GREEN, BRIGHT_WHITE);
                cout << " [KHOP 100%] ";
            } else {
                ConsoleUI::SetColor(RED, BRIGHT_WHITE);
                cout << " [LECH FILE] ";
            }
            ConsoleUI::SetColor(BLACK, WHITE);
            cout << "      \n";

            // 2. THANH TAB CHUYEN DOI 5 DATABASE
            cout << "    ";
            for (int t = 0; t < 5; t++) {
                if (t == activeTab) {
                    ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                    cout << " [" << tabNames[t] << ":" << rep.ramCount[t] << "] ";
                } else {
                    ConsoleUI::SetColor(GRAY, BLACK);
                    cout << " " << tabNames[t] << ":" << rep.ramCount[t] << " ";
                }
                ConsoleUI::SetColor(BLACK, WHITE);
                if (t < 4) cout << " ";
            }
            cout << "        \n";
            cout << "    ────────────────────────────────────────────────────────────────────────────────────────────      \n";

            // 3. CHUAN BI DU LIEU THEO TAB DANG CHON
            int totalItems = rep.ramCount[activeTab];

            int totalPages = (totalItems + pageSize - 1) / pageSize;
            if (totalPages == 0) totalPages = 1;
            if (current >= totalItems && totalItems > 0) current = totalItems - 1;
            if (current < 0) current = 0;
            int page = current / pageSize;
            int start = page * pageSize;
            int end = (start + pageSize > totalItems) ? totalItems : (start + pageSize);

            // 4. HIEN THI BANG DU LIEU & INSPECTOR CHI TIET TUNG CAU TRUC
            if (activeTab == 0) {
                // TAB 1: MANG CON TRO LOP HANH CHINH
                cout << "    " << left << setw(104) << "Cau truc: Mang con tro (Lop* nodes[10000]) - Luon sap xep tang dan theo MALOP (Binary Search)" << "\n";
                cout << "    ┌──────┬──────────┬─────────────────┬──────────────────────────────────────┬────────┬────────────┐      \n";
                cout << "    │ STT  │ INDEX    │ MA LOP          │ TEN LOP                              │ SI SO  │ CON TRO SV │      \n";
                cout << "    ├──────┼──────────┼─────────────────┼──────────────────────────────────────┼────────┼────────────┤      \n";
                if (totalItems == 0) {
                    cout << "    │ " << left << setw(86) << "Chua nap duoc Lop nao! Nhan [F8] de nap lai tu thu muc database/." << " │      \n";
                } else {
                    for (int i = start; i < end; i++) {
                        Lop* l = dsLop.nodes[i];
                        cout << "    │ ";
                        if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                        cout << left << setw(4) << (i + 1) << " │ "
                             << left << setw(8) << ("nodes[" + to_string(i) + "]") << " │ "
                             << left << setw(15) << l->MALOP << " │ "
                             << left << setw(36) << l->TENLOP << " │ "
                             << right << setw(6) << l->dssv.soLuong << " │ "
                             << left << setw(10) << PtrToHex(l->dssv.head);
                        ConsoleUI::SetColor(BLACK, WHITE);
                        cout << " │      \n";
                    }
                }
                cout << "    └──────┴──────────┴─────────────────┴──────────────────────────────────────┴────────┴────────────┘      \n";
                if (totalItems > 0) {
                    Lop* sel = dsLop.nodes[current];
                    string info = "[Inspector Node] Dia chi Lop*: " + PtrToHex(sel)
                                + " | Head DSSV: " + PtrToHex(sel->dssv.head)
                                + " | Trang: " + to_string(page + 1) + "/" + to_string(totalPages);
                    ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
                    cout << "    " << left << setw(104) << info << "\n";
                }
            }
            else if (activeTab == 1) {
                // TAB 2: DANH SACH LIEN KET DON SINH VIEN
                DebugSVItem* arrSV = (totalItems > 0) ? new DebugSVItem[totalItems] : NULL;
                int idx = 0;
                for (int i = 0; i < dsLop.n; i++) {
                    nodeSV* p = dsLop.nodes[i]->dssv.head;
                    while (p != NULL && idx < totalItems) {
                        arrSV[idx++] = {dsLop.nodes[i], p};
                        p = p->next;
                    }
                }
                cout << "    " << left << setw(104) << "Cau truc: Danh sach lien ket don (nodeSV*) gan trong tung Lop  |  [ENTER]: Dang nhap nhanh SV nay!" << "\n";
                cout << "    ┌──────┬──────────────┬──────────────┬───────────────────────────┬──────┬──────────┬─────────┐          \n";
                cout << "    │ STT  │ MA SINH VIEN │ MA LOP       │ HO VA TEN                 │ PHAI │ MAT KHAU │ MON THI │          \n";
                cout << "    ├──────┼──────────────┼──────────────┼───────────────────────────┼──────┼──────────┼─────────┤          \n";
                if (totalItems == 0) {
                    cout << "    │ " << left << setw(83) << "Danh sach Sinh Vien rong! Kiem tra file DS_LOP.txt va DS_SINHVIEN.txt." << " │          \n";
                } else {
                    for (int i = start; i < end; i++) {
                        SinhVien &sv = arrSV[i].node->data;
                        cout << "    │ ";
                        if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                        cout << left << setw(4)  << (i + 1) << " │ "
                             << left << setw(12) << sv.MASV << " │ "
                             << left << setw(12) << arrSV[i].lop->MALOP << " │ "
                             << left << setw(25) << (sv.HO + " " + sv.TEN) << " │ "
                             << left << setw(4)  << sv.PHAI << " │ "
                             << left << setw(8)  << SV_DEFAULT_PASSWORD << " │ "
                             << right << setw(7) << sv.dsDiem.soLuong;
                        ConsoleUI::SetColor(BLACK, WHITE);
                        cout << " │          \n";
                    }
                }
                cout << "    └──────┴──────────────┴──────────────┴───────────────────────────┴──────┴──────────┴─────────┘          \n";
                if (totalItems > 0) {
                    nodeSV* sel = arrSV[current].node;
                    string line1 = "[DSLK Pointer] Node hien tai: " + PtrToHex(sel)
                                 + "  --->  Node->next: " + PtrToHex(sel->next)
                                 + "  |  Head DiemThi: " + PtrToHex(sel->data.dsDiem.head);
                    string line2 = ">> Nhan [ENTER] de Dang nhap ngay voi tai khoan Sinh vien [" + sel->data.MASV + " / " + SV_DEFAULT_PASSWORD + "]";
                    ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
                    cout << "    " << left << setw(104) << line1 << "\n";
                    ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
                    cout << "    " << left << setw(104) << line2 << "\n";
                }
                if (arrSV) delete[] arrSV;
            }
            else if (activeTab == 2) {
                // TAB 3: CAY NHI PHAN TIM KIEM MON HOC (BST)
                DebugMHItem* arrMH = (totalItems > 0) ? new DebugMHItem[totalItems] : NULL;
                int idx = 0;
                CollectBSTDebug(dsMonHoc, NULL, 0, "GOC (ROOT)", arrMH, idx);

                cout << "    " << left << setw(104) << "Cau truc: Cay Nhi Phan Tim Kiem (BST - TREE_MONHOC) duyet Trung tu LNR tang dan theo MAMH" << "\n";
                cout << "    ┌──────┬───────────┬───────────────────────────────┬───────────────┬────────────┬────────────┬────────┐ \n";
                cout << "    │ STT  │ MA MH     │ TEN MON HOC                   │ VI TRI CAY    │ CON TRAI   │ CON PHAI   │ SO CAU │ \n";
                cout << "    ├──────┼───────────┼───────────────────────────────┼───────────────┼────────────┼────────────┼────────┤ \n";
                if (totalItems == 0) {
                    cout << "    │ " << left << setw(84) << "Cay BST Mon Hoc dang rong!" << " │ \n";
                } else {
                    for (int i = start; i < end; i++) {
                        nodeMH* m = arrMH[i].node;
                        string vitri = "Lv" + to_string(arrMH[i].depth) + ":" + (arrMH[i].parent ? arrMH[i].parent->data.MAMH : "ROOT");
                        cout << "    │ ";
                        if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                        cout << left << setw(4)  << (i + 1) << " │ "
                             << left << setw(9)  << m->data.MAMH << " │ "
                             << left << setw(29) << m->data.TENMH << " │ "
                             << left << setw(13) << vitri << " │ "
                             << left << setw(10) << (m->left ? m->left->data.MAMH : "NULL") << " │ "
                             << left << setw(10) << (m->right ? m->right->data.MAMH : "NULL") << " │ "
                             << right << setw(6) << m->data.dsCHT.soLuong;
                        ConsoleUI::SetColor(BLACK, WHITE);
                        cout << " │ \n";
                    }
                }
                cout << "    └──────┴───────────┴───────────────────────────────┴───────────────┴────────────┴────────────┴────────┘ \n";
                if (totalItems > 0) {
                    DebugMHItem &sel = arrMH[current];
                    string info = "[BST Node Inspector] Node: " + PtrToHex(sel.node)
                                + " (" + sel.branch + ") | Left: " + PtrToHex(sel.node->left)
                                + " | Right: " + PtrToHex(sel.node->right)
                                + " | Head CHT: " + PtrToHex(sel.node->data.dsCHT.head);
                    ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
                    cout << "    " << left << setw(104) << info << "\n";
                }
                if (arrMH) delete[] arrMH;
            }
            else if (activeTab == 3) {
                // TAB 4: NGAN HANG CAU HOI THI (DSLK DON TRONG TUNG MON)
                int nMH = DataController::DemSoMonHoc(dsMonHoc);
                nodeMH** listMH = (nMH > 0) ? new nodeMH*[nMH] : NULL;
                int mIdx = 0;
                DataController::DuyetLNR_RaMang(dsMonHoc, listMH, mIdx);

                DebugCHTItem* arrCHT = (totalItems > 0) ? new DebugCHTItem[totalItems] : NULL;
                int cIdx = 0;
                for (int i = 0; i < nMH; i++) {
                    nodeCHT* p = listMH[i]->data.dsCHT.head;
                    while (p != NULL && cIdx < totalItems) {
                        arrCHT[cIdx++] = {listMH[i], p};
                        p = p->next;
                    }
                }

                string desc = "Cau truc: DSLK Don Cau Hoi Thi (nodeCHT*) | ID tu dong tiep theo: #" + to_string(maCauHoiTuDong)
                            + " | Trang: " + to_string(page + 1) + "/" + to_string(totalPages);
                cout << "    " << left << setw(104) << desc << "\n";
                cout << "    ┌──────┬────────┬──────────┬─────────────────────────────────────────────────┬────────┬───────────┐     \n";
                cout << "    │ STT  │ ID CAU │ MA MON   │ NOI DUNG CAU HOI                                │ DAP AN │ TRANG THAI│     \n";
                cout << "    ├──────┼────────┼──────────┼─────────────────────────────────────────────────┼────────┼───────────┤     \n";
                if (totalItems == 0) {
                    cout << "    │ " << left << setw(83) << "Chua co cau hoi thi nao trong ngan hang de!" << " │     \n";
                } else {
                    for (int i = start; i < end; i++) {
                        CauHoiThi &c = arrCHT[i].node->data;
                        string maMH = arrCHT[i].mon->data.MAMH;
                        bool daThi = c.daThi;
                        string nd = c.NoiDung;
                        if (nd.length() > 45) nd = nd.substr(0, 42) + "...";

                        cout << "    │ ";
                        if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                        cout << left << setw(4)  << (i + 1) << " │ "
                             << left << setw(6)  << ("#" + to_string(c.Id)) << " │ "
                             << left << setw(8)  << maMH << " │ "
                             << left << setw(47) << nd << " │   "
                             << c.DapAn << "    │ "
                             << left << setw(9)  << (daThi ? "Da thi" : "Chua thi");
                        ConsoleUI::SetColor(BLACK, WHITE);
                        cout << " │     \n";
                    }
                }
                cout << "    └──────┴────────┴──────────┴─────────────────────────────────────────────────┴────────┴───────────┘     \n";
                if (totalItems > 0) {
                    CauHoiThi &sel = arrCHT[current].node->data;
                    string qLine = "[Chi tiet ID #" + to_string(sel.Id) + "]: " + sel.NoiDung;
                    if (qLine.length() > 102) qLine = qLine.substr(0, 99) + "...";

                    stringstream ssAB, ssCD;
                    ssAB << "  A. " << left << setw(38) << sel.A << " B. " << sel.B;
                    ssCD << "  C. " << left << setw(38) << sel.C << " D. " << sel.D << "  => Dap an dung: [" << sel.DapAn << "]";

                    ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
                    cout << "    " << left << setw(104) << qLine << "\n";
                    ConsoleUI::SetColor(BLACK, WHITE);
                    cout << "    " << left << setw(104) << ssAB.str() << "\n";
                    cout << "    " << left << setw(104) << ssCD.str() << "\n";
                }
                if (listMH) delete[] listMH;
                if (arrCHT) delete[] arrCHT;
            }
            else if (activeTab == 4) {
                // TAB 5: DANH SACH DIEM THI & CHI TIET BAI LAM
                DebugDiemItem* arrD = (totalItems > 0) ? new DebugDiemItem[totalItems] : NULL;
                int dIdx = 0;
                for (int i = 0; i < dsLop.n; i++) {
                    nodeSV* pSV = dsLop.nodes[i]->dssv.head;
                    while (pSV != NULL) {
                        nodeDiem* pD = pSV->data.dsDiem.head;
                        while (pD != NULL && dIdx < totalItems) {
                            arrD[dIdx++] = {dsLop.nodes[i], &(pSV->data), pD};
                            pD = pD->next;
                        }
                        pSV = pSV->next;
                    }
                }
                string desc = "Cau truc: DSLK Don Diem Thi (nodeDiem*) + Mang dong ChiTietCauThi* | Trang: "
                            + to_string(page + 1) + "/" + to_string(totalPages);
                cout << "    " << left << setw(104) << desc << "\n";
                cout << "    ┌──────┬──────────────┬────────────────────────┬──────────┬────────┬────────┬─────────────────────────┐ \n";
                cout << "    │ STT  │ MA SINH VIEN │ HO TEN SINH VIEN       │ MA MON   │ DIEM   │ SO CAU │ CHI TIET (ID:DAP_AN)    │ \n";
                cout << "    ├──────┼──────────────┼────────────────────────┼──────────┼────────┼────────┼─────────────────────────┤ \n";
                if (totalItems == 0) {
                    cout << "    │ " << left << setw(87) << "Chua co du lieu diem thi nao!" << " │ \n";
                } else {
                    for (int i = start; i < end; i++) {
                        DiemThi &dt = arrD[i].node->data;
                        string ctStr = "";
                        for (int k = 0; k < dt.soCau; k++) {
                            if (k > 0) ctStr += "|";
                            ctStr += to_string(dt.dsChiTiet[k].idCauHoi) + ":" + dt.dsChiTiet[k].dapAnChon;
                        }
                        if (ctStr.length() > 23) ctStr = ctStr.substr(0, 20) + "...";

                        stringstream ssDiem;
                        ssDiem << fixed << setprecision(1) << dt.Diem;

                        cout << "    │ ";
                        if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                        cout << left << setw(4)  << (i + 1) << " │ "
                             << left << setw(12) << arrD[i].sv->MASV << " │ "
                             << left << setw(22) << (arrD[i].sv->HO + " " + arrD[i].sv->TEN) << " │ "
                             << left << setw(8)  << dt.MAMH << " │ "
                             << right << setw(6) << ssDiem.str() << " │ "
                             << right << setw(6) << dt.soCau << " │ "
                             << left << setw(23) << ctStr;
                        ConsoleUI::SetColor(BLACK, WHITE);
                        cout << " │ \n";
                    }
                }
                cout << "    └──────┴──────────────┴────────────────────────┴──────────┴────────┴────────┴─────────────────────────┘ \n";
                if (totalItems > 0) {
                    DiemThi &sel = arrD[current].node->data;
                    string info = "[Inspector Mang dong dsChiTiet*]: " + PtrToHex(sel.dsChiTiet) + " | Chi tiet day du: ";
                    for (int k = 0; k < sel.soCau; k++) {
                        info += "#" + to_string(sel.dsChiTiet[k].idCauHoi) + "[" + sel.dsChiTiet[k].dapAnChon + "] ";
                    }
                    ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
                    cout << "    " << left << setw(104) << info << "\n";
                }
                if (arrD) delete[] arrD;
            }

            // 5. THANH DIEU HUONG DUOI CUNG & XOA SACH CAC DONG DU THUA BEN DUOI
            ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            cout << "    " << left << setw(104) << "[Phim 1..6 / <- ->]: Chuyen DB  |  [Len/Xuong]: Chon dong  |  [F8]: Nap lai DB  |  [ESC]: Ve Login" << "\n";
            ConsoleUI::SetColor(BLACK, WHITE);

            int curY = ConsoleUI::GetCursorY();
            for (int y = curY; y <= 27; y++) {
                ConsoleUI::ClearLine(y, 0, 110);
            }

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == KEY_LEFT) { activeTab = (activeTab + 5) % 6; current = 0; }
                else if (key == KEY_RIGHT) { activeTab = (activeTab + 1) % 6; current = 0; }
                else if (key == KEY_UP && current > 0) current--;
                else if (key == KEY_DOWN && current < totalItems - 1) current++;
                else if (key == KEY_PGUP && current >= pageSize) current -= pageSize;
                else if (key == KEY_PGDN && current + pageSize < totalItems) current += pageSize;
                else if (key == KEY_F8) {
                    FileIO::LoadAll(dsLop, dsMonHoc, maCauHoiTuDong);
                    rep = FileIO::CompareRAMWithDatabase(dsLop, dsMonHoc);
                    ConsoleUI::ShowMessage("Da nap lai toan bo 6 file tu thu muc database/ thanh cong!", false, 26);
                }
            } else if (key >= '1' && key <= '6') {
                activeTab = key - '1';
                current = 0;
            } else if (key == KEY_ENTER) {
                // DANG NHAP NHANH (QUICK LOGIN) TU TAB SINH VIEN HOAC GIAO VIEN
                if (activeTab == 1 && totalItems > 0) {
                    int idx = 0;
                    for (int i = 0; i < dsLop.n; i++) {
                        nodeSV* p = dsLop.nodes[i]->dssv.head;
                        while (p != NULL) {
                            if (idx == current) {
                                return "SV_" + p->data.MASV;
                            }
                            idx++;
                            p = p->next;
                        }
                    }
                }
            } else if (key == KEY_ESC) {
                return "";
            }
        }
    }

    // =========================================================================
    // CAU A: MAN HINH DANG NHAP HE THONG (TICH HOP PHIM [F7 / F12] DEBUG 5 DATABASE)
    // =========================================================================
    inline string LoginScreen(DS_LOP &dsLop, TREE_MONHOC &dsMonHoc, int &maCauHoiTuDong) {
        DrawHeader("DANG NHAP HE THONG THI TRAC NGHIEM (CAU A)");

        int totalSV = DataController::DemTongSinhVien(dsLop);
        int totalMH = DataController::DemSoMonHoc(dsMonHoc);
        int totalCHT = DataController::DemTongCauHoi(dsMonHoc);
        int totalDiem = DataController::DemTongDiemThi(dsLop);

        ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
        cout << "    ┌─ TRANG THAI CO SO DU LIEU (" << FileIO::GetDBFolder() << ") ─────────────────────────────┐\n";
        cout << "    │  Lop: " << left << setw(4) << dsLop.n
             << "| Sinh vien: " << setw(4) << totalSV
             << "| Mon hoc: " << setw(4) << totalMH
             << "| Cau hoi: " << setw(4) << totalCHT
             << "| Diem: " << setw(4) << totalDiem << " │\n";
        cout << "    └───────────────────────────────────────────────────────────────────────┘\n";

        ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
        ConsoleUI::SetColor(BLACK, GRAY);
        cout << "    Tai khoan mau: Giao Vien (GV / GV) | Sinh Vien (N25DCCN098 / 123456)\n\n";
        ConsoleUI::SetColor(BLACK, WHITE);

        cout << "    ┌────────────────────────────────────────────────────────┐\n";
        cout << "    │  TAI KHOAN (MA SO) :                                   │\n";
        cout << "    │  MAT KHAU          :                                   │\n";
        cout << "    └────────────────────────────────────────────────────────┘\n";
        ConsoleUI::SetColor(BLACK, GRAY);
        cout << "\n    [UP/DOWN/TAB]: Chuyen o | [LEFT/RIGHT/HOME/END/DEL/BS]: Sua chu | [ENTER]: Dang nhap\n";
        cout << "    [F7 / F12]: Xem 5 Database (Debug) | [F8]: Tai Lai Database | [ESC]: Thoat";
        ConsoleUI::SetColor(BLACK, WHITE);

        string username = "";
        string password = "";
        int focusIdx = 0; // 0: username, 1: password
        int cursorPos = 0;
        const int inputX = 27;
        const int fieldW = 30;

        auto drawLoginField = [&](int idx) {
            int row = 12 + idx;
            string disp = (idx == 0) ? username : string(password.length(), '*');
            if ((int)disp.length() < fieldW) disp += string(fieldW - disp.length(), ' ');
            else disp = disp.substr(0, fieldW);
            ConsoleUI::gotoXY(inputX, row);
            if (idx == focusIdx) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
            else ConsoleUI::SetColor(BLACK, WHITE);
            cout << disp;
            ConsoleUI::SetColor(BLACK, WHITE);
        };

        auto syncLoginCursor = [&]() {
            int len = (focusIdx == 0) ? (int)username.length() : (int)password.length();
            if (cursorPos < 0) cursorPos = 0;
            if (cursorPos > len) cursorPos = len;
            ConsoleUI::gotoXY(inputX + cursorPos, 12 + focusIdx);
            ConsoleUI::ShowCursor(true);
        };

        auto switchLoginFocus = [&](int newIdx) {
            int prev = focusIdx;
            focusIdx = newIdx;
            cursorPos = (focusIdx == 0) ? (int)username.length() : (int)password.length();
            drawLoginField(prev);
            drawLoginField(focusIdx);
            syncLoginCursor();
        };

        drawLoginField(0);
        drawLoginField(1);
        syncLoginCursor();

        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                int k2 = _getch();
                if (k2 == KEY_F7 || k2 == KEY_F12 || k2 == KEY_INSERT) {
                    ConsoleUI::ShowCursor(false);
                    string quickRole = DebugDatabaseInspector(dsLop, dsMonHoc, maCauHoiTuDong);
                    return quickRole.empty() ? "RETRY" : quickRole;
                }
                if (k2 == KEY_F8) {
                    ConsoleUI::ShowCursor(false);
                    FileIO::LoadAll(dsLop, dsMonHoc, maCauHoiTuDong);
                    ConsoleUI::ShowMessage("Da nap lai toan bo du lieu tu database/ thanh cong!", false, 18);
                    return "RETRY";
                }
                if (k2 == KEY_UP || k2 == KEY_DOWN) {
                    switchLoginFocus(1 - focusIdx);
                    continue;
                }
                string &cur = (focusIdx == 0) ? username : password;
                if (k2 == KEY_LEFT && cursorPos > 0) {
                    cursorPos--;
                    syncLoginCursor();
                } else if (k2 == KEY_RIGHT && cursorPos < (int)cur.length()) {
                    cursorPos++;
                    syncLoginCursor();
                } else if (k2 == KEY_HOME) {
                    cursorPos = 0;
                    syncLoginCursor();
                } else if (k2 == KEY_END) {
                    cursorPos = (int)cur.length();
                    syncLoginCursor();
                } else if (k2 == KEY_DELETE && cursorPos < (int)cur.length()) {
                    cur.erase(cursorPos, 1);
                    drawLoginField(focusIdx);
                    syncLoginCursor();
                }
                continue;
            }

            if (ch == KEY_ESC) {
                ConsoleUI::ShowCursor(false);
                return "EXIT";
            }

            if (ch == KEY_TAB) {
                switchLoginFocus(1 - focusIdx);
                continue;
            }

            if (ch == KEY_ENTER) {
                if (username.empty()) {
                    switchLoginFocus(0);
                    continue;
                }
                if (password.empty()) {
                    switchLoginFocus(1);
                    continue;
                }
                ConsoleUI::ShowCursor(false);
                break;
            }

            string &cur = (focusIdx == 0) ? username : password;
            int maxLen = (focusIdx == 0) ? 15 : 20;

            if (ch == KEY_BACKSPACE) {
                if (cursorPos > 0) {
                    cur.erase(cursorPos - 1, 1);
                    cursorPos--;
                    drawLoginField(focusIdx);
                    syncLoginCursor();
                }
                continue;
            }

            if ((int)cur.length() >= maxLen) continue;

            if (focusIdx == 0) {
                bool isAlpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
                bool isDigit = (ch >= '0' && ch <= '9');
                bool isSym = (ch == '-' || ch == '_');
                if (isAlpha || isDigit || isSym) {
                    cur.insert(cursorPos, 1, isAlpha ? (char)toupper(ch) : (char)ch);
                    cursorPos++;
                    drawLoginField(0);
                    syncLoginCursor();
                }
            } else {
                if (ch >= 33 && ch <= 126 && ch != ',' && ch != '|') {
                    cur.insert(cursorPos, 1, (char)ch);
                    cursorPos++;
                    drawLoginField(1);
                    syncLoginCursor();
                }
            }
        }

        // 1. Kiem tra tai khoan GV Toan quyen
        if (username == "GV" && (password == "GV" || password == "gv")) {
            return "GV";
        }

        // 2. Kiem tra Sinh vien
        SinhVien* sv = DataController::TimSinhVien(dsLop, username);
        if (sv != NULL && password == SV_DEFAULT_PASSWORD) {
            return "SV_" + username;
        }

        return "ERROR";
    }

    // =========================================================================
    // VALIDATOR CHO CAC BANG PHU NHAP LIEU (SUB-PANEL FORMS)
    // =========================================================================
    inline string ValidateAddLop(ConsoleUI::FormField fields[], int, void* userData) {
        DS_LOP* dsLop = (DS_LOP*)userData;
        if (DataController::TimLop(*dsLop, fields[0].value) != NULL) {
            return "Loi: Ma lop '" + fields[0].value + "' da ton tai!";
        }
        return "";
    }

    inline string ValidateSinhVienForm(ConsoleUI::FormField fields[], int, void* userData) {
        DS_LOP* dsLop = (DS_LOP*)userData;
        if (!fields[0].readOnly) {
            Lop* lopTrung = NULL;
            if (DataController::TimSinhVien(*dsLop, fields[0].value, &lopTrung) != NULL) {
                return "Loi: Ma SV '" + fields[0].value + "' da ton tai o lop " + lopTrung->MALOP + "!";
            }
        }
        string phaiUp = ToUpperStr(fields[3].value);
        if (phaiUp == "NAM") fields[3].value = "Nam";
        else if (phaiUp == "NU") fields[3].value = "Nu";
        else return "Loi: Phai chi duoc la 'Nam' hoac 'Nu' (nhan Space/Mui ten de doi)!";
        return "";
    }

    inline string ValidateAddMonHoc(ConsoleUI::FormField fields[], int, void* userData) {
        TREE_MONHOC dsMonHoc = (TREE_MONHOC)userData;
        if (DataController::TimMonHoc(dsMonHoc, fields[0].value) != NULL) {
            return "Loi: Ma mon hoc '" + fields[0].value + "' da ton tai tren cay BST!";
        }
        return "";
    }

    struct CauHoiFormCtx {
        nodeMH* nodeMon;
        int editId; // -1 khi them moi
    };

    inline string ValidateCauHoiForm(ConsoleUI::FormField fields[], int, void* userData) {
        CauHoiFormCtx* ctx = (CauHoiFormCtx*)userData;
        string ndUp = ToUpperStr(fields[0].value);
        nodeCHT* pCheck = ctx->nodeMon->data.dsCHT.head;
        while (pCheck != NULL) {
            if (pCheck->data.Id != ctx->editId && ToUpperStr(pCheck->data.NoiDung) == ndUp) {
                return "Loi: Noi dung cau hoi da ton tai trong mon hoc nay!";
            }
            pCheck = pCheck->next;
        }
        string au = ToUpperStr(fields[1].value);
        string bu = ToUpperStr(fields[2].value);
        string cu = ToUpperStr(fields[3].value);
        string du = ToUpperStr(fields[4].value);
        if (au == bu || au == cu || au == du || bu == cu || bu == du || cu == du) {
            return "Loi: Cac phuong an A, B, C, D khong duoc trung nhau!";
        }
        return "";
    }

    // =========================================================================
    // CAU B, C: QUAN LY LOP HANH CHINH (NHAP LOP / IN DS LOP / XOA / SUA)
    // =========================================================================
    inline void QuanLyLop(DS_LOP &dsLop, TREE_MONHOC &dsMonHoc) {
        int current = 0;
        int pageSize = 10;

        while (true) {
            DrawHeader("QUAN LY DANH SACH LOP HANH CHINH (CAU B, C)");
            ConsoleUI::ShowCursor(false);

            int totalPages = (dsLop.n + pageSize - 1) / pageSize;
            if (totalPages == 0) totalPages = 1;
            if (current >= dsLop.n && dsLop.n > 0) current = dsLop.n - 1;
            if (current < 0) current = 0;
            int page = current / pageSize;

            cout << "    Tong so lop: " << dsLop.n << " / " << MAX_LOP << "   |   Trang: " << (page + 1) << "/" << totalPages << "\n";
            cout << "    ┌──────┬─────────────────┬──────────────────────────────────────────┬──────────┐\n";
            cout << "    │ STT  │ MA LOP          │ TEN LOP                                  │ SI SO SV │\n";
            cout << "    ├──────┼─────────────────┼──────────────────────────────────────────┼──────────┤\n";

            if (dsLop.n == 0) {
                cout << "    │ " << left << setw(76) << "Danh sach lop hien dang rong! Nhan [INSERT] hoac [F7] de them lop moi." << " │\n";
            } else {
                int start = page * pageSize;
                int end = start + pageSize;
                if (end > dsLop.n) end = dsLop.n;

                for (int i = start; i < end; i++) {
                    cout << "    │ ";
                    if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                    cout << left << setw(4)  << (i + 1) << " │ "
                         << left << setw(15) << dsLop.nodes[i]->MALOP << " │ "
                         << left << setw(40) << dsLop.nodes[i]->TENLOP << " │ "
                         << left << setw(8)  << dsLop.nodes[i]->dssv.soLuong;
                    ConsoleUI::SetColor(BLACK, WHITE);
                    cout << " │\n";
                }
            }
            cout << "    └──────┴─────────────────┴──────────────────────────────────────────┴──────────┘\n";
            // ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            // cout << "    [F7/I]: Them Lop  |  [F2]: Sua Ten Lop  |  [DEL / F3]: Xoa Lop  |  [ESC]: Quay lai\n";
            // cout << "    [F4]: Undo (" << DataController::g_UndoStack.count << ")  |  [F5]: Redo (" << DataController::g_RedoStack.count << ")\n";
            // ConsoleUI::SetColor(BLACK, WHITE);

            ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            cout << "    [INS/F7]: Them Lop | [F8]: Sua Ten Lop | [DEL/F9]: Xoa Lop | [F10]: Undo(" << DataController::g_UndoStack.count
                << ") | [F12]: Redo(" << DataController::g_RedoStack.count << ") | [ESC]: Quay lai\n";
            ConsoleUI::SetColor(BLACK, WHITE);

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == KEY_UP && current > 0) current--;
                else if (key == KEY_DOWN && current < dsLop.n - 1) current++;
                else if (key == KEY_PGUP && current >= pageSize) current -= pageSize;
                else if (key == KEY_PGDN && current + pageSize < dsLop.n) current += pageSize;
                else if (key == KEY_INSERT || key == KEY_F7) {
                    // THEM LOP MOI
                    if (dsLop.n >= MAX_LOP) {
                        ConsoleUI::ShowMessage("Danh sach lop da day (10000 lop)!", true, 22);
                        continue;
                    }
                    ConsoleUI::FormField fields[2] = {
                        {"Ma Lop (Toi da 15)", "", 15, ConsoleUI::FT_CODE, false},
                        {"Ten Lop", "", 40, ConsoleUI::FT_TEXT, false}
                    };
                    if (!ConsoleUI::RunFormDialog("THEM LOP HANH CHINH MOI",
                                                  "Dien day du cac truong ben duoi roi chon [LUU THONG TIN]",
                                                  fields, 2, ValidateAddLop, &dsLop)) {
                        continue;
                    }
                    string maLop = fields[0].value;
                    string tenLop = fields[1].value;

                    Lop* lopMoi = new Lop;
                    lopMoi->MALOP = maLop;
                    lopMoi->TENLOP = tenLop;
                    lopMoi->dssv.head = NULL;
                    lopMoi->dssv.soLuong = 0;

                    DataController::ThemLop(dsLop, lopMoi);

                    DataController::UndoAction act; act.type = DataController::ACT_ADD_LOP;
                    act.maLop = maLop; act.tenLopMoi = tenLop; act.desc = "Them lop " + maLop;
                    DataController::GhiNhanThaoTac(act);

                    current = DataController::TimViTriLop(dsLop, maLop);
                    ConsoleUI::ShowMessage("Da them lop " + maLop + " thanh cong!", false, 25);
                }
                else if (key == KEY_F8 && dsLop.n > 0) {
                    // HIEU CHINH TEN LOP
                    Lop* lop = dsLop.nodes[current];
                    ConsoleUI::FormField fields[2] = {
                        {"Ma Lop", lop->MALOP, 15, ConsoleUI::FT_CODE, true},
                        {"Ten Lop", lop->TENLOP, 40, ConsoleUI::FT_TEXT, false}
                    };
                    if (!ConsoleUI::RunFormDialog("HIEU CHINH THONG TIN LOP [" + lop->MALOP + "]",
                                                  "Chinh sua ten lop roi chon [LUU THONG TIN]",
                                                  fields, 2)) {
                        continue;
                    }
                    string tenMoi = fields[1].value;

                    DataController::UndoAction act; act.type = DataController::ACT_EDIT_LOP;
                    act.maLop = lop->MALOP; act.tenLopCu = lop->TENLOP; act.tenLopMoi = tenMoi;
                    act.desc = "Sua ten lop " + lop->MALOP;
                    DataController::GhiNhanThaoTac(act);

                    lop->TENLOP = tenMoi;
                    ConsoleUI::ShowMessage("Da cap nhat ten lop thanh cong!", false, 24);
                }
                else if ((key == KEY_DELETE || key == KEY_F9) && dsLop.n > 0) {
                    // XOA LOP
                    Lop* lop = dsLop.nodes[current];
                    if (lop->dssv.head != NULL) {
                        ConsoleUI::ShowMessage("Khong the xoa! Lop " + lop->MALOP + " dang co " + to_string(lop->dssv.soLuong) + " sinh vien.", true, 22);
                        continue;
                    }
                    if (ConsoleUI::ConfirmDialog("Ban co chac chan muon xoa lop " + lop->MALOP + " khong?", 22)) {
                        DataController::UndoAction act; act.type = DataController::ACT_DEL_LOP;
                        act.maLop = lop->MALOP; act.tenLopCu = lop->TENLOP; act.desc = "Xoa lop " + lop->MALOP;
                        DataController::GhiNhanThaoTac(act);

                        DataController::XoaLop(dsLop, lop->MALOP);
                        ConsoleUI::ShowMessage("Da xoa lop thanh cong!", false, 22);
                    }
                }
                else if (key == KEY_F10) {
                    string msg;
                    bool ok = DataController::ThucHienUndo(dsLop, dsMonHoc, msg);
                    ConsoleUI::ShowMessage(msg, !ok, 25);
                }
                else if (key == KEY_F12) {
                    string msg;
                    bool ok = DataController::ThucHienRedo(dsLop, dsMonHoc, msg);
                    ConsoleUI::ShowMessage(msg, !ok, 25);
                }
            } else if (key == KEY_ESC) {
                break;
            }
        }
    }

    // =========================================================================
    // CAU D: QUAN LY SINH VIEN CUA LOP (NHAP MA LOP TRUOC -> THEM/SUA/XOA SV)
    // =========================================================================
    inline void QuanLySinhVien(DS_LOP &dsLop, TREE_MONHOC &dsMonHoc) {
        DrawHeader("QUAN LY SINH VIEN THEO LOP (CAU D)");
        if (dsLop.n == 0) {
            ConsoleUI::ShowMessage("He thong chua co lop nao! Vui long tao lop truoc.", true, 10);
            return;
        }

        cout << "    Danh sach cac lop hien co:\n";
        for (int i = 0; i < dsLop.n; i++) {
            cout << "      - " << left << setw(15) << dsLop.nodes[i]->MALOP
                 << ": " << dsLop.nodes[i]->TENLOP << " (" << dsLop.nodes[i]->dssv.soLuong << " SV)\n";
        }

        cout << "\n    >> Nhap Ma Lop can quan ly sinh vien (ESC de quay lai): ";
        string maLop = "";
        if (!ConsoleUI::InputCode(maLop, 15)) return;

        Lop* lop = DataController::TimLop(dsLop, maLop);
        if (lop == NULL) {
            ConsoleUI::ShowMessage("Ma lop '" + maLop + "' khong ton tai!", true, 20);
            return;
        }

        int current = 0;
        int pageSize = 10;

        while (true) {
            DrawHeader("DANH SACH SINH VIEN LOP: " + lop->MALOP + " - " + lop->TENLOP);
            ConsoleUI::ShowCursor(false);

            int nSV = lop->dssv.soLuong;
            int totalPages = (nSV + pageSize - 1) / pageSize;
            if (totalPages == 0) totalPages = 1;
            if (current >= nSV && nSV > 0) current = nSV - 1;
            if (current < 0) current = 0;
            int page = current / pageSize;

            // Do danh sach lien ket ra mang tam de phan trang va chon dong muot ma
            nodeSV** arrSV = (nSV > 0) ? new nodeSV*[nSV] : NULL;
            nodeSV* p = lop->dssv.head;
            int idx = 0;
            while (p != NULL && idx < nSV) {
                arrSV[idx++] = p;
                p = p->next;
            }

            cout << "    Si so: " << nSV << " sinh vien   |   Trang: " << (page + 1) << "/" << totalPages << "\n";
            cout << "    ┌──────┬───────────────┬────────────────────────┬────────────┬───────┬────────────┐\n";
            cout << "    │ STT  │ MA SINH VIEN  │ HO VA TEN DEM          │ TEN        │ PHAI  │ MAT KHAU   │\n";
            cout << "    ├──────┼───────────────┼────────────────────────┼────────────┼───────┼────────────┤\n";

            if (nSV == 0) {
                cout << "    │ " << left << setw(80) << "Lop chua co sinh vien nao! Nhan [F1 / INSERT] de them sinh vien." << " │\n";
            } else {
                int start = page * pageSize;
                int end = start + pageSize;
                if (end > nSV) end = nSV;

                for (int i = start; i < end; i++) {
                    SinhVien &sv = arrSV[i]->data;
                    cout << "    │ ";
                    if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                    cout << left << setw(4)  << (i + 1) << " │ "
                         << left << setw(13) << sv.MASV << " │ "
                         << left << setw(22) << sv.HO << " │ "
                         << left << setw(10) << sv.TEN << " │ "
                         << left << setw(5)  << sv.PHAI << " │ "
                         << left << setw(10) << SV_DEFAULT_PASSWORD;
                    ConsoleUI::SetColor(BLACK, WHITE);
                    cout << " │\n";
                }
            }
            cout << "    └──────┴───────────────┴────────────────────────┴────────────┴───────┴────────────┘\n";
            // ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            // cout << "    [F1 / INS]: Them SV (Nhap lien tuc)  |  [F2]: Sua SV  |  [DEL / F3]: Xoa SV  |  [ESC]: Quay lai\n";
            // cout << "    [F4]: Undo (" << DataController::g_UndoStack.count << ")  |  [F5]: Redo (" << DataController::g_RedoStack.count << ")\n";
            // ConsoleUI::SetColor(BLACK, WHITE);

            ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            cout << "    [INS/F7]: Them SV | [F8]: Sua SV | [DEL/F9]: Xoa SV | [F10]: Undo(" << DataController::g_UndoStack.count
                << ") | [F12]: Redo(" << DataController::g_RedoStack.count << ") | [ESC]: Quay lai\n";
            ConsoleUI::SetColor(BLACK, WHITE);

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == KEY_UP && current > 0) current--;
                else if (key == KEY_DOWN && current < nSV - 1) current++;
                else if (key == KEY_PGUP && current >= pageSize) current -= pageSize;
                else if (key == KEY_PGDN && current + pageSize < nSV) current += pageSize;
                else if (key == KEY_INSERT || key == KEY_F7) {
                    // THEM SINH VIEN BANG FORM PHU DAY DU CAC FIELD
                    ConsoleUI::FormField fields[4] = {
                        {"Ma Sinh Vien (15 kt)", "", 15, ConsoleUI::FT_CODE, false},
                        {"Ho va Ten Lot", "", 22, ConsoleUI::FT_ALPHA_SPACE, false},
                        {"Ten Sinh Vien", "", 10, ConsoleUI::FT_ALPHA_SPACE, false},
                        {"Phai (Nam / Nu)", "Nam", 3, ConsoleUI::FT_GENDER, false}
                    };
                    if (ConsoleUI::RunFormDialog("THEM SINH VIEN VAO LOP " + lop->MALOP,
                                                 "Mat khau mac dinh: " + SV_DEFAULT_PASSWORD + " | Dung Mui ten / Space de chon Phai",
                                                 fields, 4, ValidateSinhVienForm, &dsLop)) {
                        SinhVien svMoi;
                        svMoi.MASV = fields[0].value;
                        svMoi.HO = fields[1].value;
                        svMoi.TEN = fields[2].value;
                        svMoi.PHAI = fields[3].value;

                        DataController::ThemSinhVienVaoLop(lop, svMoi);

                        DataController::UndoAction act; act.type = DataController::ACT_ADD_SV;
                        act.maLop = lop->MALOP; act.svMoi = svMoi; act.desc = "Them SV " + svMoi.MASV;
                        DataController::GhiNhanThaoTac(act);

                        ConsoleUI::ShowMessage("Da them sinh vien " + svMoi.MASV + " thanh cong!", false, 24);
                    }
                }
                else if (key == KEY_F8 && nSV > 0) {
                    // SUA SINH VIEN BANG FORM PHU DAY DU CAC FIELD
                    SinhVien &sv = arrSV[current]->data;
                    ConsoleUI::FormField fields[4] = {
                        {"Ma Sinh Vien", sv.MASV, 15, ConsoleUI::FT_CODE, true},
                        {"Ho va Ten Lot", sv.HO, 22, ConsoleUI::FT_ALPHA_SPACE, false},
                        {"Ten Sinh Vien", sv.TEN, 10, ConsoleUI::FT_ALPHA_SPACE, false},
                        {"Phai (Nam / Nu)", sv.PHAI, 3, ConsoleUI::FT_GENDER, false}
                    };
                    if (ConsoleUI::RunFormDialog("HIEU CHINH SINH VIEN [" + sv.MASV + "]",
                                                 "Chinh sua cac truong can thiet roi chon [LUU THONG TIN]",
                                                 fields, 4, ValidateSinhVienForm, &dsLop)) {
                        DataController::UndoAction act; act.type = DataController::ACT_EDIT_SV;
                        act.maLop = lop->MALOP; act.svCu = sv;
                        act.svMoi = sv;
                        act.svMoi.HO = fields[1].value;
                        act.svMoi.TEN = fields[2].value;
                        act.svMoi.PHAI = fields[3].value;
                        act.desc = "Sua SV " + sv.MASV;
                        DataController::GhiNhanThaoTac(act);

                        sv.HO = fields[1].value;
                        sv.TEN = fields[2].value;
                        sv.PHAI = fields[3].value;
                        ConsoleUI::ShowMessage("Da cap nhat thong tin sinh vien " + sv.MASV + "!", false, 24);
                    }
                }
                else if ((key == KEY_DELETE || key == KEY_F9) && nSV > 0) {
                    // XOA SINH VIEN
                    SinhVien &sv = arrSV[current]->data;
                    if (sv.dsDiem.head != NULL) {
                        ConsoleUI::ShowMessage("Khong the xoa! Sinh vien " + sv.MASV + " da co diem thi trong he thong.", true, 22);
                        if (arrSV) delete[] arrSV;
                        continue;
                    }
                    if (ConsoleUI::ConfirmDialog("Ban co chac chan muon xoa sinh vien " + sv.MASV + " khong?", 22)) {
                        DataController::UndoAction act; act.type = DataController::ACT_DEL_SV;
                        act.maLop = lop->MALOP; act.svCu = sv; act.desc = "Xoa SV " + sv.MASV;
                        DataController::GhiNhanThaoTac(act);

                        DataController::XoaSinhVien(lop, sv.MASV);
                        ConsoleUI::ShowMessage("Da xoa sinh vien thanh cong!", false, 22);
                    }
                }
                else if (key == KEY_F10) {
                    string msg;
                    bool ok = DataController::ThucHienUndo(dsLop, dsMonHoc, msg);
                    ConsoleUI::ShowMessage(msg, !ok, 25);
                }
                else if (key == KEY_F12) {
                    string msg;
                    bool ok = DataController::ThucHienRedo(dsLop, dsMonHoc, msg);
                    ConsoleUI::ShowMessage(msg, !ok, 25);
                }
            } else if (key == KEY_ESC) {
                if (arrSV != NULL) delete[] arrSV;
                break;
            }
            if (arrSV != NULL) delete[] arrSV;
        }
    }

    // =========================================================================
    // CAU E: QUAN LY MON HOC TREN CAY NHI PHAN TIM KIEM (THEM / XOA / SUA)
    // =========================================================================
    inline void QuanLyMonHoc(TREE_MONHOC &dsMonHoc, DS_LOP &dsLop) {
        int current = 0;
        int pageSize = 10;

        while (true) {
            DrawHeader("QUAN LY DANH SACH MON HOC - CAY BST (CAU E)");
            ConsoleUI::ShowCursor(false);

            int nMH = DataController::DemSoMonHoc(dsMonHoc);
            int totalPages = (nMH + pageSize - 1) / pageSize;
            if (totalPages == 0) totalPages = 1;
            if (current >= nMH && nMH > 0) current = nMH - 1;
            if (current < 0) current = 0;
            int page = current / pageSize;

            nodeMH** arrMH = (nMH > 0) ? new nodeMH*[nMH] : NULL;
            int idx = 0;
            DataController::DuyetLNR_RaMang(dsMonHoc, arrMH, idx);

            cout << "    Tong so mon hoc: " << nMH << "   |   Trang: " << (page + 1) << "/" << totalPages << "\n";
            cout << "    ┌──────┬─────────────────┬───────────────────────────────────────────────┬──────────────┐\n";
            cout << "    │ STT  │ MA MON HOC (C15)│ TEN MON HOC                                   │ SO CAU HOI   │\n";
            cout << "    ├──────┼─────────────────┼───────────────────────────────────────────────┼──────────────┤\n";

            if (nMH == 0) {
                cout << "    │ " << left << setw(80) << "Cay Mon Hoc hien dang rong! Nhan [F1 / INSERT] de them mon hoc moi." << " │\n";
            } else {
                int start = page * pageSize;
                int end = start + pageSize;
                if (end > nMH) end = nMH;

                for (int i = start; i < end; i++) {
                    MonHoc &mh = arrMH[i]->data;
                    cout << "    │ ";
                    if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                    cout << left << setw(4)  << (i + 1) << " │ "
                         << left << setw(15) << mh.MAMH << " │ "
                         << left << setw(45) << mh.TENMH << " │ "
                         << left << setw(12) << mh.dsCHT.soLuong;
                    ConsoleUI::SetColor(BLACK, WHITE);
                    cout << " │\n";
                }
            }
            cout << "    └──────┴─────────────────┴───────────────────────────────────────────────┴──────────────┘\n";
            ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            cout << "    [F7 / INS]: Them Mon Hoc  |  [F8]: Hieu Chinh Ten Mon  |  [F9 / DEL]: Xoa Mon  |  [ESC]: Quay lai\n";
            //cout << "    [F10]: Undo (" << DataController::g_UndoStack.count << ")  |  [F12]: Redo (" << DataController::g_RedoStack.count << ")\n";
            ConsoleUI::SetColor(BLACK, WHITE);

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == KEY_UP && current > 0) current--;
                else if (key == KEY_DOWN && current < nMH - 1) current++;
                else if (key == KEY_PGUP && current >= pageSize) current -= pageSize;
                else if (key == KEY_PGDN && current + pageSize < nMH) current += pageSize;
                else if (key == KEY_INSERT || key == KEY_F7) {
                    // THEM MON HOC VAO CAY BST BANG FORM PHU
                    ConsoleUI::FormField fields[2] = {
                        {"Ma Mon Hoc (15 kt)", "", 15, ConsoleUI::FT_CODE, false},
                        {"Ten Mon Hoc", "", 40, ConsoleUI::FT_TEXT, false}
                    };
                    if (ConsoleUI::RunFormDialog("THEM MON HOC MOI (CAY BST)",
                                                 "Dien Ma Mon Hoc va Ten Mon Hoc roi chon [LUU THONG TIN]",
                                                 fields, 2, ValidateAddMonHoc, dsMonHoc)) {
                        MonHoc mhMoi;
                        mhMoi.MAMH = fields[0].value;
                        mhMoi.TENMH = fields[1].value;
                        mhMoi.dsCHT.head = NULL;
                        mhMoi.dsCHT.soLuong = 0;

                        DataController::ThemMonHoc(dsMonHoc, mhMoi);

                        DataController::UndoAction act; act.type = DataController::ACT_ADD_MH;
                        act.maMH = mhMoi.MAMH; act.tenMHMoi = mhMoi.TENMH; act.desc = "Them mon " + mhMoi.MAMH;
                        DataController::GhiNhanThaoTac(act);

                        ConsoleUI::ShowMessage("Da them mon hoc " + mhMoi.MAMH + " thanh cong!", false, 24);
                    }
                }
                else if (key == KEY_F8 && nMH > 0) {
                    // HIEU CHINH TEN MON HOC BANG FORM PHU
                    MonHoc &mh = arrMH[current]->data;
                    ConsoleUI::FormField fields[2] = {
                        {"Ma Mon Hoc", mh.MAMH, 15, ConsoleUI::FT_CODE, true},
                        {"Ten Mon Hoc", mh.TENMH, 40, ConsoleUI::FT_TEXT, false}
                    };
                    if (ConsoleUI::RunFormDialog("HIEU CHINH MON HOC [" + mh.MAMH + "]",
                                                 "Chinh sua ten mon hoc roi chon [LUU THONG TIN]",
                                                 fields, 2)) {
                        string tenMoi = fields[1].value;
                        DataController::UndoAction act; act.type = DataController::ACT_EDIT_MH;
                        act.maMH = mh.MAMH; act.tenMHCu = mh.TENMH; act.tenMHMoi = tenMoi;
                        act.desc = "Sua mon " + mh.MAMH;
                        DataController::GhiNhanThaoTac(act);

                        mh.TENMH = tenMoi;
                        ConsoleUI::ShowMessage("Da cap nhat ten mon hoc thanh cong!", false, 24);
                    }
                }
                else if ((key == KEY_DELETE || key == KEY_F9) && nMH > 0) {
                    // XOA MON HOC TREN CAY BST
                    MonHoc &mh = arrMH[current]->data;
                    if (mh.dsCHT.head != NULL) {
                        ConsoleUI::ShowMessage("Khong the xoa! Mon " + mh.MAMH + " dang co " + to_string(mh.dsCHT.soLuong) + " cau hoi thi.", true, 22);
                        if (arrMH) delete[] arrMH;
                        continue;
                    }
                    if (DataController::KiemTraMonHocDaThi(dsLop, mh.MAMH)) {
                        ConsoleUI::ShowMessage("Khong the xoa! Da co sinh vien du thi mon " + mh.MAMH + ".", true, 22);
                        if (arrMH) delete[] arrMH;
                        continue;
                    }
                    if (ConsoleUI::ConfirmDialog("Ban co chac chan muon xoa mon hoc " + mh.MAMH + " khong?", 22)) {
                        DataController::UndoAction act; act.type = DataController::ACT_DEL_MH;
                        act.maMH = mh.MAMH; act.tenMHCu = mh.TENMH; act.desc = "Xoa mon " + mh.MAMH;
                        DataController::GhiNhanThaoTac(act);

                        bool deleted = false;
                        dsMonHoc = DataController::XoaMonHocBST(dsMonHoc, mh.MAMH, deleted);
                        if (deleted) ConsoleUI::ShowMessage("Da xoa mon hoc khoi cay BST thanh cong!", false, 22);
                    }
                }
            } else if (key == KEY_ESC) {
                if (arrMH != NULL) delete[] arrMH;
                break;
            }
            if (arrMH != NULL) delete[] arrMH;
        }
    }

    // =========================================================================
    // CAU F: QUAN LY CAU HOI THI (ID TU DONG TANG DUY NHAT TOAN HE THONG)
    // =========================================================================
    inline void QuanLyCauHoiThi(TREE_MONHOC dsMonHoc, int &maCauHoiTuDong) {
        DrawHeader("QUAN LY NGAN HANG CAU HOI THI (CAU F)");
        if (dsMonHoc == NULL) {
            ConsoleUI::ShowMessage("He thong chua co mon hoc nao! Vui long them mon hoc truoc.", true, 10);
            return;
        }

        string maMH = "";

        cout << "    >> Nhap Ma Mon Hoc can quan ly cau hoi (VD: INT1154): ";
        if (!ConsoleUI::InputCode(maMH, 15)) return;

        nodeMH* nodeMon = DataController::TimMonHoc(dsMonHoc, maMH);
        if (nodeMon == NULL) {
            ConsoleUI::ShowMessage("Ma mon hoc '" + maMH + "' khong ton tai!", true, 14);
            return;
        }

        int current = 0;
        int pageSize = 8;

        while (true) {
            DrawHeader("NGAN HANG CAU HOI MON: " + nodeMon->data.MAMH + " - " + nodeMon->data.TENMH);
            ConsoleUI::ShowCursor(false);

            int nCHT = nodeMon->data.dsCHT.soLuong;
            int totalPages = (nCHT + pageSize - 1) / pageSize;
            if (totalPages == 0) totalPages = 1;
            if (current >= nCHT && nCHT > 0) current = nCHT - 1;
            if (current < 0) current = 0;
            int page = current / pageSize;

            nodeCHT** arrCHT = (nCHT > 0) ? new nodeCHT*[nCHT] : NULL;
            nodeCHT* p = nodeMon->data.dsCHT.head;
            int idx = 0;
            while (p != NULL && idx < nCHT) {
                arrCHT[idx++] = p;
                p = p->next;
            }

            cout << "    Tong so cau hoi: " << nCHT << "   |   ID tu dong tiep theo: #" << maCauHoiTuDong
                 << "   |   Trang: " << (page + 1) << "/" << totalPages << "\n";
            cout << "    ┌──────┬────────┬──────────────────────────────────────────────────────────┬────────┐\n";
            cout << "    │ STT  │ ID CAU │ NOI DUNG CAU HOI                                         │ DAP AN │\n";
            cout << "    ├──────┼────────┼──────────────────────────────────────────────────────────┼────────┤\n";

            if (nCHT == 0) {
                cout << "    │ " << left << setw(82) << "Mon hoc chua co cau hoi nao! Nhan [F7 / INSERT] de them cau hoi moi." << " │\n";
            } else {
                int start = page * pageSize;
                int end = start + pageSize;
                if (end > nCHT) end = nCHT;

                for (int i = start; i < end; i++) {
                    CauHoiThi &c = arrCHT[i]->data;
                    string ndShort = c.NoiDung;
                    if (ndShort.length() > 54) ndShort = ndShort.substr(0, 51) + "...";

                    cout << "    │ ";
                    if (i == current) ConsoleUI::SetColor(BLUE, BRIGHT_WHITE);
                    cout << left << setw(4)  << (i + 1) << " │ "
                         << left << setw(6)  << c.Id << " │ "
                         << left << setw(56) << ndShort << " │   "
                         << c.DapAn << "   ";
                    ConsoleUI::SetColor(BLACK, WHITE);
                    cout << " │\n";
                }
            }
            cout << "    └──────┴────────┴──────────────────────────────────────────────────────────┴────────┘\n";

            // Hien thi chi tiet 4 dap an cua cau hoi dang duoc tro toi
            if (nCHT > 0) {
                CauHoiThi &sel = arrCHT[current]->data;
                ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
                cout << "    Chi tiet Cau [ID #" << sel.Id << "]: " << sel.NoiDung << "\n";
                ConsoleUI::SetColor(BLACK, WHITE);
                cout << "      A. " << left << setw(34) << sel.A << "  B. " << sel.B << "\n";
                cout << "      C. " << left << setw(34) << sel.C << "  D. " << sel.D << "   => Dap an dung: [" << sel.DapAn << "]\n";
            }

            ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            cout << "\n    [F7 / INS]: Them Cau Hoi  |  [F8]: Sua Cau Hoi  |  [F9 / DEL]: Xoa Cau Hoi  |  [ESC]: Quay lai\n";
            //cout << "    [F10]: Undo (" << DataController::g_UndoStack.count << ")  |  [F12]: Redo (" << DataController::g_RedoStack.count << ")\n";
            ConsoleUI::SetColor(BLACK, WHITE);

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == KEY_UP && current > 0) current--;
                else if (key == KEY_DOWN && current < nCHT - 1) current++;
                else if (key == KEY_PGUP && current >= pageSize) current -= pageSize;
                else if (key == KEY_PGDN && current + pageSize < nCHT) current += pageSize;
                else if (key == KEY_INSERT || key == KEY_F7) {
                    // THEM CAU HOI MOI BANG FORM PHU DAY DU CAC FIELD
                    ConsoleUI::FormField fields[6] = {
                        {"Noi dung cau hoi", "", 120, ConsoleUI::FT_TEXT, false},
                        {"Phuong an A", "", 60, ConsoleUI::FT_TEXT, false},
                        {"Phuong an B", "", 60, ConsoleUI::FT_TEXT, false},
                        {"Phuong an C", "", 60, ConsoleUI::FT_TEXT, false},
                        {"Phuong an D", "", 60, ConsoleUI::FT_TEXT, false},
                        {"Dap an dung (A/B/C/D)", "", 1, ConsoleUI::FT_ANSWER, false}
                    };
                    CauHoiFormCtx ctx = {nodeMon, -1};
                    if (ConsoleUI::RunFormDialog("THEM CAU HOI MOI - MON: " + nodeMon->data.MAMH + " (ID #" + to_string(maCauHoiTuDong) + ")",
                                                 "Dien day du noi dung, 4 phuong an va dap an dung (A/B/C/D)",
                                                 fields, 6, ValidateCauHoiForm, &ctx)) {
                        CauHoiThi chtMoi = {
                            maCauHoiTuDong++,
                            fields[0].value,
                            fields[1].value,
                            fields[2].value,
                            fields[3].value,
                            fields[4].value,
                            fields[5].value[0],
                            false
                        };
                        DataController::ThemCauHoiThi(&(nodeMon->data), chtMoi);

                        DataController::UndoAction act; act.type = DataController::ACT_ADD_CHT;
                        act.maMH = maMH; act.chtMoi = chtMoi; act.desc = "Them cau hoi #" + to_string(chtMoi.Id);
                        DataController::GhiNhanThaoTac(act);

                        ConsoleUI::ShowMessage("Da them cau hoi moi #" + to_string(chtMoi.Id) + " thanh cong!", false, 20);
                    }
                }
                else if (key == KEY_F8 && nCHT > 0) {
                    CauHoiThi &cht = arrCHT[current]->data;
                    if (cht.daThi) {
                        ConsoleUI::ShowMessage("Khong the sua! Cau hoi ID #" + to_string(cht.Id) + " da tung duoc thi.", true, 24);
                        if (arrCHT) delete[] arrCHT;
                        continue;
                    }

                    ConsoleUI::FormField fields[6] = {
                        {"Noi dung cau hoi", cht.NoiDung, 120, ConsoleUI::FT_TEXT, false},
                        {"Phuong an A", cht.A, 60, ConsoleUI::FT_TEXT, false},
                        {"Phuong an B", cht.B, 60, ConsoleUI::FT_TEXT, false},
                        {"Phuong an C", cht.C, 60, ConsoleUI::FT_TEXT, false},
                        {"Phuong an D", cht.D, 60, ConsoleUI::FT_TEXT, false},
                        {"Dap an dung (A/B/C/D)", string(1, cht.DapAn), 1, ConsoleUI::FT_ANSWER, false}
                    };
                    CauHoiFormCtx ctx = {nodeMon, cht.Id};
                    if (ConsoleUI::RunFormDialog("HIEU CHINH CAU HOI ID #" + to_string(cht.Id) + " - MON: " + nodeMon->data.MAMH,
                                                 "Chinh sua cac truong can thiet roi chon [LUU THONG TIN]",
                                                 fields, 6, ValidateCauHoiForm, &ctx)) {
                        string nd = fields[0].value;
                        string a = fields[1].value, b = fields[2].value, c = fields[3].value, d = fields[4].value;
                        char dapAn = fields[5].value[0];

                        DataController::UndoAction act; act.type = DataController::ACT_EDIT_CHT;
                        act.maMH = maMH; act.chtCu = cht;
                        act.chtMoi = {cht.Id, nd, a, b, c, d, dapAn, false};
                        act.desc = "Sua cau hoi #" + to_string(cht.Id);
                        DataController::GhiNhanThaoTac(act);

                        cht.NoiDung = nd;
                        cht.A = a; cht.B = b; cht.C = c; cht.D = d;
                        cht.DapAn = dapAn;
                        ConsoleUI::ShowMessage("Da cap nhat cau hoi ID #" + to_string(cht.Id) + " thanh cong!", false, 20);
                    }
                }
                else if ((key == KEY_DELETE || key == KEY_F9) && nCHT > 0) {
                    // XOA CAU HOI
                    CauHoiThi &cht = arrCHT[current]->data;
                    if (cht.daThi) {
                        ConsoleUI::ShowMessage("Khong the xoa/sua! Cau hoi ID #" + to_string(cht.Id) + " da tung duoc thi.", true, 24);
                        if (arrCHT) delete[] arrCHT;
                        continue;
                    }
                    if (ConsoleUI::ConfirmDialog("Ban co chac chan muon xoa cau hoi ID #" + to_string(cht.Id) + " khong?", 24)) {
                        DataController::UndoAction act; act.type = DataController::ACT_DEL_CHT;
                        act.maMH = maMH; act.chtCu = cht; act.desc = "Xoa cau hoi #" + to_string(cht.Id);
                        DataController::GhiNhanThaoTac(act);

                        DataController::XoaCauHoiThi(&(nodeMon->data), cht.Id);
                        ConsoleUI::ShowMessage("Da xoa cau hoi thanh cong!", false, 24);
                    }
                }
            } else if (key == KEY_ESC) {
                if (arrCHT != NULL) delete[] arrCHT;
                break;
            }
            if (arrCHT != NULL) delete[] arrCHT;
        }
    }


    // DONG BO DATABASE: IMPORT / EXPORT CO DOI CHIEU DU LIEU & CANH BAO
    
    inline void DongBoDatabaseUI(DS_LOP &dsLop, TREE_MONHOC &dsMonHoc, int &maCauHoiTuDong) {
        const char* names[5] = {
            "1. Danh sach Lop (DS_LOP.txt)",
            "2. Danh sach Sinh Vien (DS_SINHVIEN.txt)",
            "3. Cay Mon Hoc (DS_MONHOC.txt)",
            "4. Ngan hang Cau Hoi (DS_CAUHOI.txt)",
            "5. Ket qua Diem Thi (DS_DIEMTHI.txt)",
        };

        while (true) {
            DrawHeader("TRUNG TAM DONG BO & DOI CHIEU DATABASE (IMPORT / EXPORT)");
            ConsoleUI::ShowCursor(false);

            FileIO::DiffReport rep = FileIO::CompareRAMWithDatabase(dsLop, dsMonHoc);

            cout << "    Thu muc Database hien tai : " << FileIO::GetDBFolder() << "\n";
            cout << "    So thao tac chua luu      : " << DataController::g_UndoStack.count << " thao tac (Undo Stack)\n\n";

            cout << "    ┌───────────────────────────────────────────┬──────────────┬──────────────┬────────────────────┐\n";
            cout << "    │ BANG DU LIEU                              │ TRONG CMD    │ TRONG FILE   │ TRANG THAI         │\n";
            cout << "    ├───────────────────────────────────────────┼──────────────┼──────────────┼────────────────────┤\n";

            for (int i = 0; i < 5; i++) {
                cout << "    │ " << left << setw(41) << names[i] << " │ "
                     << right << setw(12) << rep.ramCount[i] << " │ "
                     << right << setw(12) << rep.diskCount[i] << " │ ";
                if (rep.ramCount[i] == rep.diskCount[i]) {
                    ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
                    cout << left << setw(18) << "Dong bo (Khop)";
                } else {
                    ConsoleUI::SetColor(BLACK, LIGHT_RED);
                    int diff = rep.ramCount[i] - rep.diskCount[i];
                    string sDiff = "Lech (" + string(diff > 0 ? "+" : "") + to_string(diff) + " dong)";
                    cout << left << setw(18) << sDiff;
                }
                ConsoleUI::SetColor(BLACK, WHITE);
                cout << " │\n";
            }
            cout << "    └───────────────────────────────────────────┴──────────────┴──────────────┴────────────────────┘\n\n";

            if (rep.hasAnyDiff) {
                ConsoleUI::SetColor(BLACK, LIGHT_YELLOW);
                cout << "    [!] CANH BAO: Du lieu trong CMD hien tai dang KHAC voi du lieu trong thu muc database/!\n\n";
            } else {
                ConsoleUI::SetColor(BLACK, LIGHT_GREEN);
                cout << "    [v] AN TOAN: Du lieu trong CMD va thu muc database/ dang khop nhau.\n\n";
            }

            ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
            cout << "    [F7]: IMPORT (Nap lai tu Database -> CMD)  |  [F8]: EXPORT (Xuat tu CMD -> Database)  |  [ESC]: Quay lai\n";
            ConsoleUI::SetColor(BLACK, WHITE);

            int key = _getch();
            if (key == 0 || key == 224) {
                key = _getch();
                if (key == KEY_F7) {
                    string prompt = rep.hasAnyDiff
                        ? "CANH BAO: Du lieu CMD khac File! Nap lai tu File se XOA thay doi tren CMD. Tiep tuc?"
                        : "Ban co muon nap lai toan bo du lieu tu thu muc database/ khong?";
                    if (ConsoleUI::ConfirmDialog(prompt, 24)) {
                        FileIO::LoadAll(dsLop, dsMonHoc, maCauHoiTuDong);
                        ConsoleUI::ShowMessage("Da IMPORT toan bo du lieu tu database/ thanh cong!", false, 24);
                    }
                } else if (key == KEY_F8) {
                    string prompt = rep.hasAnyDiff
                        ? "CANH BAO: Ghi de du lieu tu CMD xuong thu muc database/?"
                        : "Xac nhan xuat va luu dong bo toan bo du lieu xuong database/?";
                    if (ConsoleUI::ConfirmDialog(prompt, 24)) {
                        FileIO::SaveAll(dsLop, dsMonHoc);
                        DataController::XoaLichSuUndoRedo();
                        ConsoleUI::ShowMessage("Da EXPORT va cap nhat 5 file trong database/ thanh cong!", false, 24);
                    }
                }
            } else if (key == KEY_ESC) break;
        }
    }
}