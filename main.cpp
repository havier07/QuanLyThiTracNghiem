#include <iostream>
#include <cstdlib>
#include <string>

#include "DataStruct.h"
#include "DataController.h"
#include "FileIO.h"
#include "ConsoleUI.h"
#include "ReportUI.h"
#include "ExamEngine.h"
#include "MenuUI.h"

using namespace std;

int main() {
    // 1. KHOI TAO CUA SO CONSOLE CHUAN UTF-8
    ConsoleUI::InitConsole(1050, 700, "He Thong Thi Trac Nghiem PTIT - De Tai 4");

    // 2. KHOI TAO CAC CAU TRUC DU LIEU VAO BO NHO
    DS_LOP dsLop;
    dsLop.n = 0;

    TREE_MONHOC dsMonHoc = NULL;

    int maCauHoiIDTuDong = 1;

    // 3. NAP DU LIEU TU CAC FILE TXT
    FileIO::LoadLop(dsLop);
    FileIO::LoadSinhVien(dsLop);
    FileIO::LoadMonHoc(dsMonHoc);
    FileIO::LoadCauHoiThi(dsMonHoc, maCauHoiIDTuDong);
    FileIO::LoadDiemThi(dsLop, dsMonHoc);

    // 4. VONG LAP DIEU HUONG CHINH
    bool isAppRunning = true;

    while (isAppRunning) {
        string role = MenuUI::LoginScreen(dsLop, dsMonHoc, maCauHoiIDTuDong);

        if (role == "RETRY") {
            continue;
        }

        if (role == "ERROR") {
            ConsoleUI::ShowMessage("Dang nhap that bai! Vui long kiem tra lai Tai khoan hoac Mat khau.", true, 14);
            continue;
        }

        if (role == "EXIT") {
            if (dsLop.n > 0 || dsMonHoc != NULL) {
                FileIO::SaveAll(dsLop, dsMonHoc);
            }
            isAppRunning = false;
            break;
        }

        // =====================================================================
        // PHAN HE 1: GIAO VIEN (TOAN QUYEN QUAN TRI)
        // =====================================================================
        if (role == "GV") {
            bool isGVSession = true;
            string gvInfo = "Tai khoan: ADMIN (GV) - Toan quyen he thong";

            string gvOptions[] = {
                "1. Quan ly Lop Hanh Chinh (Them/Sua/Xoa/Undo/Redo)             [Cau b, c]",
                "2. Quan ly Sinh Vien theo Lop (Nhap Ma Lop -> Cap nhat SV)     [Cau d]",
                "3. Quan ly Mon Hoc tren Cay NPTK (Them/Xoa/Hieu chinh)         [Cau e]",
                "4. Quan ly Ngan Hang Cau Hoi Thi (ID tu dong tang duy nhat)    [Cau f]",
                "5. Thi Thu Nghiem Trac Nghiem                                  [Cau g]",
                "6. In Chi Tiet Cac Cau Hoi Da Thi cua 1 Sinh Vien              [Cau h]",
                "7. In Bang Diem Thi Trac Nghiem Mon Hoc cua 1 Lop              [Cau i]",
                "8. Dong Bo Database (Import / Export co doi chieu canh bao)",
                "0. Dang Xuat & Luu Dong Bo Du Lieu Xuong File TXT"
            };

            while (isGVSession) {
                int luaChon = MenuUI::InteractiveMenu(gvOptions, 10, "PHAN HE QUAN TRI GIAO VIEN", gvInfo);

                switch (luaChon) {
                    case 0:
                        MenuUI::QuanLyLop(dsLop, dsMonHoc);
                        break;
                    case 1:
                        MenuUI::QuanLySinhVien(dsLop, dsMonHoc);
                        break;
                    case 2:
                        MenuUI::QuanLyMonHoc(dsMonHoc, dsLop);
                        break;
                    case 3:
                        MenuUI::QuanLyCauHoiThi(dsMonHoc, maCauHoiIDTuDong);
                        break;
                    case 4:
                        ExamEngine::BatDauThi(NULL, dsMonHoc);
                        break;
                    case 5:
                        ReportUI::XemChiTietCauHoiDaThi(dsLop, dsMonHoc, NULL);
                        break;
                    case 6:
                        ReportUI::InBangDiemLop(dsLop, dsMonHoc);
                        break;
                    case 7:
                        MenuUI::DongBoDatabaseUI(dsLop, dsMonHoc, maCauHoiIDTuDong);
                        break;
                    case 8:
                        FileIO::SaveAll(dsLop, dsMonHoc);
                        ConsoleUI::ShowMessage("Da luu va dong bo toan bo du lieu xuong file TXT thanh cong!", false, 28);
                        isGVSession = false;
                        break;
                }
            }
        }
        // PHAN HE 2: SINH VIEN (THI TRAC NGHIEM & XEM KET QUA)
        else if (role.substr(0, 3) == "SV_") {
            string masv = role.substr(3);
            Lop* lopSV = NULL;
            SinhVien* currentSV = DataController::TimSinhVien(dsLop, masv, &lopSV);

            bool isSVSession = true;
            string svInfo = "Sinh vien: " + currentSV->HO + " " + currentSV->TEN
                          + "  |  MSSV: " + currentSV->MASV
                          + "  |  Lop: " + (lopSV ? lopSV->MALOP : "N/A");

            string svOptions[] = {
                "1. Vao Phong Thi Trac Nghiem                                   [Cau g]",
                "2. Xem Chi Tiet Cac Cau Hoi Da Thi Theo Mon Hoc                [Cau h]",
                "3. Xem Bang Diem Ca Nhan Cac Mon Da Thi",
                "0. Dang Xuat & Luu Ket Qua"
            };

            while (isSVSession) {
                int luaChon = MenuUI::InteractiveMenu(svOptions, 4, "PHAN HE THI SINH - SINH VIEN", svInfo);

                switch (luaChon) {
                    case 0:
                        ExamEngine::BatDauThi(currentSV, dsMonHoc);
                        FileIO::SaveDiemThi(dsLop); // Luu ngay diem va chi tiet bai thi sau khi nop bai
                        break;
                    case 1:
                        ReportUI::XemChiTietCauHoiDaThi(dsLop, dsMonHoc, currentSV);
                        break;
                    case 2:
                        ReportUI::XemBangDiemCaNhan(currentSV, dsMonHoc);
                        break;
                    case 3:
                        FileIO::SaveAll(dsLop, dsMonHoc);
                        isSVSession = false;
                        break;
                }
            }
        }
    }

    // 5. GIAI PHONG TOAN BO VUNG NHO CAP PHAT DONG TREN HEAP TRUOC KHI DONG APP
    DataController::GiaiPhongCayMonHoc(dsMonHoc);
    DataController::GiaiPhongDanhSachLop(dsLop);

    ConsoleUI::SetColor(BLACK, LIGHT_CYAN);
    system("cls");
    cout << "\n    ════════════════════════════════════════════════════════════════════";
    cout << "\n       CAM ON BAN DA SU DUNG HE THONG THI TRAC NGHIEM - PTIT!";
    cout << "\n    ════════════════════════════════════════════════════════════════════\n\n";
    ConsoleUI::SetColor(BLACK, WHITE);

    return 0;
}