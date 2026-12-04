#pragma once
#include <iostream>
#include <string>
#include <windows.h>
#include <conio.h>

using namespace std;

enum Key {
    KEY_BACKSPACE = 8,
    KEY_TAB = 9,
    KEY_ENTER = 13,
    KEY_ESC = 27,
    KEY_SPACE = 32,
    KEY_UP = 72,
    KEY_HOME = 71,
    KEY_PGUP = 73,
    KEY_LEFT = 75,
    KEY_RIGHT = 77,
    KEY_END = 79,
    KEY_DOWN = 80,
    KEY_PGDN = 81,
    KEY_INSERT = 82,
    KEY_DELETE = 83,
    KEY_F7 = 65,
    KEY_F8 = 66,
    KEY_F9 = 67,
    KEY_F10 = 68,
    KEY_F12 = 134
};

enum Color {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3, RED = 4, MAGENTA = 5, YELLOW = 6, WHITE = 7,
    GRAY = 8, LIGHT_BLUE = 9, LIGHT_GREEN = 10, LIGHT_CYAN = 11, LIGHT_RED = 12, LIGHT_MAGENTA = 13, LIGHT_YELLOW = 14, BRIGHT_WHITE = 15
};

namespace ConsoleUI {

    // Di chuyen con tro den toa do (x, y) tren Console
    inline void gotoXY(int x, int y) {
        COORD coord;
        coord.X = (SHORT)x;
        coord.Y = (SHORT)y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    }

    // Lay toa do X hien tai cua con tro
    inline int GetCursorX() {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
            return csbi.dwCursorPosition.X;
        return 0;
    }

    // Lay toa do Y hien tai cua con tro
    inline int GetCursorY() {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))
            return csbi.dwCursorPosition.Y;
        return 0;
    }

    // Thiet lap mau nen va mau chu
    inline void SetColor(Color background_color, Color text_color) {
        HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
        int color_code = (int)background_color * 16 + (int)text_color;
        SetConsoleTextAttribute(hStdout, color_code);
    }

    // An hoac hien con tro nhap nhay tren man hinh
    inline void ShowCursor(bool show) {
        HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO info;
        info.dwSize = 20;
        info.bVisible = show;
        SetConsoleCursorInfo(consoleHandle, &info);
    }

    // Khoi tao cua so Console ho tro bang ma UTF-8 de ve khung vien khong bi loi font
    inline void InitConsole(int width, int height, const char* title) {
        SetConsoleOutputCP(65001);
        SetConsoleCP(65001);
        SetConsoleTitleA(title);

        HWND console = GetConsoleWindow();
        RECT r;
        GetWindowRect(console, &r);
        MoveWindow(console, r.left, r.top, width, height, TRUE);
    }

    // Xoa trang 1 dong tai toa do Y
    inline void ClearLine(int y, int startX = 0, int length = 100) {
        gotoXY(startX, y);
        SetColor(BLACK, WHITE);
        for (int i = 0; i < length; i++) cout << " ";
        gotoXY(startX, y);
    }

    // Hien thi thong bao nhanh o dong trang thai (Status Bar)
    inline void ShowMessage(string msg, bool isError = true, int y = 26) {
        ClearLine(y, 4, 95);
        gotoXY(4, y);
        if (isError) SetColor(BLACK, LIGHT_RED);
        else SetColor(BLACK, LIGHT_GREEN);
        cout << (isError ? "[!] " : "[v] ") << msg << " (Nhan phim bat ky...)";
        SetColor(BLACK, WHITE);
        int k = _getch();
        if (k == 0 || k == 224) _getch();
        ClearLine(y, 4, 95);
    }

    // Hop thoai xac nhan Yes/No (Dung khi Xoa hoac Nop bai)
    inline bool ConfirmDialog(string prompt, int y = 26) {
        ClearLine(y, 4, 95);
        gotoXY(4, y);
        SetColor(BLACK, LIGHT_YELLOW);
        cout << "[?] " << prompt << " (Y = Dong y / N = Huy): ";
        SetColor(BLACK, WHITE);
        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) { _getch(); continue; }
            if (ch == 'y' || ch == 'Y' || ch == KEY_ENTER) {
                ClearLine(y, 4, 95);
                return true;
            }
            if (ch == 'n' || ch == 'N' || ch == KEY_ESC) {
                ClearLine(y, 4, 95);
                return false;
            }
        }
    }

    // =========================================================================
    // BO 3 CHUONG TRINH CON (CTC) NHAP LIEU BAT PHIM THEO YEU CAU CUA GIANG VIEN
    // Tra ve true neu nhan ENTER hop le, tra ve false neu nhan ESC de huy
    // =========================================================================

    // Helper ve lai chuoi dang nhap tren 1 dong va dat dung vi tri con tro
    inline void RedrawLineInput(int startX, int y, const string &str, int cursorPos, int prevLen, bool mask = false) {
        gotoXY(startX, y);
        if (mask) cout << string(str.length(), '*');
        else cout << str;
        if (prevLen > (int)str.length()) {
            cout << string(prevLen - str.length(), ' ');
        }
        gotoXY(startX + cursorPos, y);
    }

    // Helper chuan hoa Title Case cho chuoi ten rieng
    inline void NormalizeTitleCase(string &str) {
        for (size_t i = 0; i < str.length(); i++) {
            if (str[i] == ' ') continue;
            if (i == 0 || str[i - 1] == ' ') str[i] = (char)toupper(str[i]);
            else str[i] = (char)tolower(str[i]);
        }
    }

    // CTC 1: Nhap so duoi dang nhap tung ky so (Ho tro Left/Right/Home/End/Backspace/Delete)
    inline bool InputNumber(int &outValue, int maxDigits, int minVal, int maxVal, bool allowEmpty = false) {
        string str = "";
        int startX = GetCursorX();
        int startY = GetCursorY();
        int cursorPos = 0;
        ShowCursor(true);

        while (true) {
            int ch = _getch();

            if (ch == 0 || ch == 224) {
                int k2 = _getch();
                if (k2 == KEY_LEFT && cursorPos > 0) {
                    cursorPos--;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_RIGHT && cursorPos < (int)str.length()) {
                    cursorPos++;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_HOME) {
                    cursorPos = 0;
                    gotoXY(startX, startY);
                } else if (k2 == KEY_END) {
                    cursorPos = (int)str.length();
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_DELETE && cursorPos < (int)str.length()) {
                    int prevLen = (int)str.length();
                    str.erase(cursorPos, 1);
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if (ch == KEY_ESC) {
                ShowCursor(false);
                return false;
            }

            if (ch == KEY_ENTER) {
                if (str.empty()) {
                    if (allowEmpty) {
                        ShowCursor(false);
                        return true;
                    }
                    continue;
                }
                int val = 0;
                for (size_t i = 0; i < str.length(); i++) {
                    val = val * 10 + (str[i] - '0');
                }
                if (val >= minVal && val <= maxVal) {
                    outValue = val;
                    ShowCursor(false);
                    cout << endl;
                    return true;
                }
                continue;
            }

            if (ch == KEY_BACKSPACE) {
                if (cursorPos > 0) {
                    int prevLen = (int)str.length();
                    str.erase(cursorPos - 1, 1);
                    cursorPos--;
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            // Chi chap nhan ky so tu '0' den '9' va khong vuot qua maxDigits
            if (ch >= '0' && ch <= '9' && (int)str.length() < maxDigits) {
                if (str.empty() && ch == '0' && minVal > 0) continue;
                int prevLen = (int)str.length();
                str.insert(cursorPos, 1, (char)ch);
                cursorPos++;
                RedrawLineInput(startX, startY, str, cursorPos, prevLen);
            }
        }
    }

    // CTC 2: Nhap chuoi chi nhan chu cai va khoang trang (Ho tro Left/Right/Home/End/Backspace/Delete)
    inline bool InputAlphaSpace(string &outStr, int maxLen, bool allowEmpty = false) {
        string str = outStr;
        int startX = GetCursorX();
        int startY = GetCursorY();
        int cursorPos = (int)str.length();
        cout << str;
        ShowCursor(true);

        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                int k2 = _getch();
                if (k2 == KEY_LEFT && cursorPos > 0) {
                    cursorPos--;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_RIGHT && cursorPos < (int)str.length()) {
                    cursorPos++;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_HOME) {
                    cursorPos = 0;
                    gotoXY(startX, startY);
                } else if (k2 == KEY_END) {
                    cursorPos = (int)str.length();
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_DELETE && cursorPos < (int)str.length()) {
                    int prevLen = (int)str.length();
                    str.erase(cursorPos, 1);
                    NormalizeTitleCase(str);
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if (ch == KEY_ESC) {
                ShowCursor(false);
                return false;
            }

            if (ch == KEY_ENTER) {
                while (!str.empty() && str.back() == ' ') str.pop_back();
                while (!str.empty() && str.front() == ' ') str.erase(0, 1);
                if (str.empty() && !allowEmpty) continue;
                NormalizeTitleCase(str);
                outStr = str;
                ShowCursor(false);
                cout << endl;
                return true;
            }

            if (ch == KEY_BACKSPACE) {
                if (cursorPos > 0) {
                    int prevLen = (int)str.length();
                    str.erase(cursorPos - 1, 1);
                    cursorPos--;
                    NormalizeTitleCase(str);
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if ((int)str.length() >= maxLen) continue;

            if (ch == ' ') {
                bool prevSpace = (cursorPos == 0) || (str[cursorPos - 1] == ' ');
                bool nextSpace = (cursorPos < (int)str.length() && str[cursorPos] == ' ');
                if (!prevSpace && !nextSpace) {
                    int prevLen = (int)str.length();
                    str.insert(cursorPos, 1, ' ');
                    cursorPos++;
                    NormalizeTitleCase(str);
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
                int prevLen = (int)str.length();
                str.insert(cursorPos, 1, (char)ch);
                cursorPos++;
                NormalizeTitleCase(str);
                RedrawLineInput(startX, startY, str, cursorPos, prevLen);
            }
        }
    }

    // CTC 3: Nhap Ma (Ho tro Left/Right/Home/End/Backspace/Delete; Tu dong IN HOA)
    inline bool InputCode(string &outStr, int maxLen, bool allowEmpty = false, int* outFuncKey = NULL) {
        string str = outStr;
        int startX = GetCursorX();
        int startY = GetCursorY();
        int cursorPos = (int)str.length();
        cout << str;
        ShowCursor(true);

        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                int k2 = _getch();
                if (outFuncKey != NULL && (k2 == KEY_F7 || k2 == KEY_F8 || k2 == KEY_F9 ||
                                           k2 == KEY_F10 || k2 == KEY_F12 ||
                                           k2 == KEY_INSERT)) {
                    *outFuncKey = k2;
                    ShowCursor(false);
                    return false;
                }
                if (k2 == KEY_LEFT && cursorPos > 0) {
                    cursorPos--;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_RIGHT && cursorPos < (int)str.length()) {
                    cursorPos++;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_HOME) {
                    cursorPos = 0;
                    gotoXY(startX, startY);
                } else if (k2 == KEY_END) {
                    cursorPos = (int)str.length();
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_DELETE && cursorPos < (int)str.length()) {
                    int prevLen = (int)str.length();
                    str.erase(cursorPos, 1);
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if (ch == KEY_ESC) {
                ShowCursor(false);
                return false;
            }

            if (ch == KEY_ENTER) {
                if (str.empty() && !allowEmpty) continue;
                outStr = str;
                ShowCursor(false);
                cout << endl;
                return true;
            }

            if (ch == KEY_BACKSPACE) {
                if (cursorPos > 0) {
                    int prevLen = (int)str.length();
                    str.erase(cursorPos - 1, 1);
                    cursorPos--;
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if ((int)str.length() >= maxLen) continue;

            bool isAlpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
            bool isDigit = (ch >= '0' && ch <= '9');
            bool isSymbol = (ch == '-' || ch == '_');

            if (isAlpha || isDigit || isSymbol) {
                char upperCh = isAlpha ? (char)toupper(ch) : (char)ch;
                int prevLen = (int)str.length();
                str.insert(cursorPos, 1, upperCh);
                cursorPos++;
                RedrawLineInput(startX, startY, str, cursorPos, prevLen);
            }
        }
    }

    // CTC Bo tro 4: Nhap van ban chung (Ho tro Left/Right/Home/End/Backspace/Delete)
    inline bool InputText(string &outStr, int maxLen, bool allowEmpty = false) {
        string str = outStr;
        int startX = GetCursorX();
        int startY = GetCursorY();
        int cursorPos = (int)str.length();
        cout << str;
        ShowCursor(true);

        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                int k2 = _getch();
                if (k2 == KEY_LEFT && cursorPos > 0) {
                    cursorPos--;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_RIGHT && cursorPos < (int)str.length()) {
                    cursorPos++;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_HOME) {
                    cursorPos = 0;
                    gotoXY(startX, startY);
                } else if (k2 == KEY_END) {
                    cursorPos = (int)str.length();
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_DELETE && cursorPos < (int)str.length()) {
                    int prevLen = (int)str.length();
                    str.erase(cursorPos, 1);
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if (ch == KEY_ESC) {
                ShowCursor(false);
                return false;
            }

            if (ch == KEY_ENTER) {
                while (!str.empty() && str.back() == ' ') str.pop_back();
                if (str.empty() && !allowEmpty) continue;
                outStr = str;
                ShowCursor(false);
                cout << endl;
                return true;
            }

            if (ch == KEY_BACKSPACE) {
                if (cursorPos > 0) {
                    int prevLen = (int)str.length();
                    str.erase(cursorPos - 1, 1);
                    cursorPos--;
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if ((int)str.length() >= maxLen) continue;

            if (ch == ' ') {
                bool prevSpace = (cursorPos == 0) || (str[cursorPos - 1] == ' ');
                bool nextSpace = (cursorPos < (int)str.length() && str[cursorPos] == ' ');
                if (!prevSpace && !nextSpace) {
                    int prevLen = (int)str.length();
                    str.insert(cursorPos, 1, ' ');
                    cursorPos++;
                    RedrawLineInput(startX, startY, str, cursorPos, prevLen);
                }
                continue;
            }

            if (ch >= 33 && ch <= 126 && ch != ',' && ch != '|') {
                int prevLen = (int)str.length();
                str.insert(cursorPos, 1, (char)ch);
                cursorPos++;
                RedrawLineInput(startX, startY, str, cursorPos, prevLen);
            }
        }
    }

    // CTC Bo tro 5: Nhap Mat khau (Ho tro Left/Right/Home/End/Backspace/Delete, hien thi '*')
    inline bool InputPassword(string &outPass, int maxLen, bool allowEmpty = false, int* outFuncKey = NULL) {
        string pass = outPass;
        int startX = GetCursorX();
        int startY = GetCursorY();
        int cursorPos = (int)pass.length();
        cout << string(pass.length(), '*');
        ShowCursor(true);

        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                int k2 = _getch();
                if (outFuncKey != NULL && (k2 == KEY_F7 || k2 == KEY_F8 || k2 == KEY_F9 ||
                                           k2 == KEY_F10 || k2 == KEY_F12 ||
                                           k2 == KEY_INSERT)) {
                    *outFuncKey = k2;
                    ShowCursor(false);
                    return false;
                }
                if (k2 == KEY_LEFT && cursorPos > 0) {
                    cursorPos--;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_RIGHT && cursorPos < (int)pass.length()) {
                    cursorPos++;
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_HOME) {
                    cursorPos = 0;
                    gotoXY(startX, startY);
                } else if (k2 == KEY_END) {
                    cursorPos = (int)pass.length();
                    gotoXY(startX + cursorPos, startY);
                } else if (k2 == KEY_DELETE && cursorPos < (int)pass.length()) {
                    int prevLen = (int)pass.length();
                    pass.erase(cursorPos, 1);
                    RedrawLineInput(startX, startY, pass, cursorPos, prevLen, true);
                }
                continue;
            }

            if (ch == KEY_ESC) {
                ShowCursor(false);
                return false;
            }

            if (ch == KEY_ENTER) {
                if (pass.empty() && !allowEmpty) continue;
                outPass = pass;
                ShowCursor(false);
                cout << endl;
                return true;
            }

            if (ch == KEY_BACKSPACE) {
                if (cursorPos > 0) {
                    int prevLen = (int)pass.length();
                    pass.erase(cursorPos - 1, 1);
                    cursorPos--;
                    RedrawLineInput(startX, startY, pass, cursorPos, prevLen, true);
                }
                continue;
            }

            if ((int)pass.length() < maxLen && ch >= 33 && ch <= 126 && ch != ',' && ch != '|') {
                int prevLen = (int)pass.length();
                pass.insert(cursorPos, 1, (char)ch);
                cursorPos++;
                RedrawLineInput(startX, startY, pass, cursorPos, prevLen, true);
            }
        }
    }

    // CTC Bo tro 6: Nhap Dap an Trac nghiem (Chi nhan duy nhat A, B, C, D)
    inline bool InputAnswerChoice(char &outAns) {
        char current = (outAns >= 'A' && outAns <= 'D') ? outAns : ' ';
        if (current != ' ') cout << current;
        ShowCursor(true);

        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                _getch();
                continue;
            }

            if (ch == KEY_ESC) {
                ShowCursor(false);
                return false;
            }

            if (ch == KEY_ENTER) {
                if (current >= 'A' && current <= 'D') {
                    outAns = current;
                    ShowCursor(false);
                    cout << endl;
                    return true;
                }
                continue;
            }

            if (ch == KEY_BACKSPACE) {
                if (current != ' ') {
                    current = ' ';
                    cout << "\b \b";
                }
                continue;
            }

            char upper = (char)toupper(ch);
            if (upper >= 'A' && upper <= 'D') {
                if (current != ' ') cout << "\b \b";
                current = upper;
                cout << current;
            }
        }
    }

    // =========================================================================
    // BANG PHU NHAP LIEU DA TRUONG (SUB-PANEL FORM DIALOG)
    // =========================================================================
    enum FormFieldType {
        FT_CODE,        // A-Z, 0-9, '-', '_' (tu dong IN HOA)
        FT_ALPHA_SPACE, // Chu cai va khoang trang (tu dong Viet Hoa dau tu)
        FT_TEXT,        // Van ban chung (chan ',' va '|')
        FT_GENDER,      // "Nam" hoac "Nu"
        FT_ANSWER       // 'A', 'B', 'C', 'D'
    };

    struct FormField {
        string label;
        string value;
        int maxLen;
        FormFieldType type;
        bool readOnly;
    };

    typedef string (*FormValidator)(FormField fields[], int nFields, void* userData);

    inline bool RunFormDialog(const string &title, const string &subtitle,
                              FormField fields[], int nFields,
                              FormValidator validator = NULL, void* userData = NULL) {
        const int boxX = 6;
        const int boxY = 4;
        const int innerW = 92;
        const int labelW = 24;
        const int inputX = boxX + 2 + labelW + 3; // boxX + 29
        const int inputW = 60;

        auto firstEditable = [&]() -> int {
            for (int i = 0; i < nFields; i++) {
                if (!fields[i].readOnly) return i;
            }
            return nFields;
        };

        auto prevEditable = [&](int cur) -> int {
            for (int i = cur - 1; i >= 0; i--) {
                if (!fields[i].readOnly) return i;
            }
            return nFields;
        };

        auto nextEditable = [&](int cur) -> int {
            for (int i = cur + 1; i < nFields; i++) {
                if (!fields[i].readOnly) return i;
            }
            return nFields;
        };

        int focusIdx = firstEditable();
        int cursorPos = (focusIdx < nFields) ? (int)fields[focusIdx].value.length() : 0;
        int scrollOffset = 0;
        string statusMsg = "";
        bool statusIsErr = false;

        auto repeatStr = [](const string &s, int count) -> string {
            string res = "";
            for (int i = 0; i < count; i++) res += s;
            return res;
        };

        auto padRight = [](const string &s, int w) -> string {
            if ((int)s.length() >= w) return s.substr(0, w);
            return s + string(w - s.length(), ' ');
        };

        auto drawFrame = [&]() {
            system("cls");
            ShowCursor(false);

            SetColor(BLACK, LIGHT_CYAN);
            gotoXY(boxX, boxY);
            cout << "╔" << repeatStr("═", innerW) << "╗";

            gotoXY(boxX, boxY + 1);
            cout << "║";
            SetColor(BLACK, LIGHT_YELLOW);
            int padL = (innerW - (int)title.length()) / 2;
            if (padL < 0) padL = 0;
            cout << string(padL, ' ') << padRight(title, innerW - padL);
            SetColor(BLACK, LIGHT_CYAN);
            cout << "║";

            gotoXY(boxX, boxY + 2);
            cout << "║";
            SetColor(BLACK, GRAY);
            cout << "  " << padRight(subtitle, innerW - 2);
            SetColor(BLACK, LIGHT_CYAN);
            cout << "║";

            gotoXY(boxX, boxY + 3);
            cout << "╠" << repeatStr("═", innerW) << "╣";

            for (int i = 0; i < nFields; i++) {
                gotoXY(boxX, boxY + 4 + i);
                SetColor(BLACK, LIGHT_CYAN);
                cout << "║ ";
                SetColor(BLACK, fields[i].readOnly ? GRAY : WHITE);
                cout << padRight(fields[i].label, labelW) << " : ";
                gotoXY(boxX + innerW + 1, boxY + 4 + i);
                SetColor(BLACK, LIGHT_CYAN);
                cout << "║";
            }

            gotoXY(boxX, boxY + 4 + nFields);
            cout << "╠" << repeatStr("═", innerW) << "╣";

            gotoXY(boxX, boxY + 5 + nFields);
            cout << "║" << string(innerW, ' ') << "║";

            gotoXY(boxX, boxY + 6 + nFields);
            cout << "║" << string(innerW, ' ') << "║";

            gotoXY(boxX, boxY + 7 + nFields);
            cout << "╚" << repeatStr("═", innerW) << "╝";

            gotoXY(boxX, boxY + 8 + nFields);
            SetColor(BLACK, GRAY);
            cout << "  [UP/DOWN/TAB]: Chuyen truong | [LEFT/RIGHT/HOME/END/DEL/BS]: Sua chu | [F10]: Luu | [ESC]: Huy";
            SetColor(BLACK, WHITE);
        };

        auto syncScroll = [&]() {
            if (focusIdx >= nFields) { scrollOffset = 0; return; }
            int len = (int)fields[focusIdx].value.length();
            if (cursorPos < 0) cursorPos = 0;
            if (cursorPos > len) cursorPos = len;
            int visW = inputW - 1;
            if (cursorPos < scrollOffset) scrollOffset = cursorPos;
            if (cursorPos > scrollOffset + visW) scrollOffset = cursorPos - visW;
            if (scrollOffset < 0) scrollOffset = 0;
        };

        auto drawFieldValue = [&](int i) {
            int row = boxY + 4 + i;
            string val = fields[i].value;
            string disp = "";
            if (i == focusIdx) {
                syncScroll();
                if (scrollOffset < (int)val.length()) {
                    disp = val.substr(scrollOffset, inputW);
                }
            } else {
                if ((int)val.length() > inputW - 1) {
                    disp = val.substr(0, inputW - 3) + "...";
                } else {
                    disp = val;
                }
            }

            gotoXY(inputX, row);
            if (i == focusIdx) {
                SetColor(BLUE, BRIGHT_WHITE);
            } else if (fields[i].readOnly) {
                SetColor(BLACK, GRAY);
            } else {
                SetColor(BLACK, LIGHT_GREEN);
            }
            cout << padRight(disp, inputW);
            SetColor(BLACK, WHITE);
        };

        auto drawButtonsAndStatus = [&]() {
            int btnRow = boxY + 5 + nFields;
            gotoXY(boxX + 3, btnRow);
            if (focusIdx == nFields) SetColor(GREEN, BRIGHT_WHITE);
            else SetColor(GRAY, BLACK);
            cout << " [ LUU THONG TIN (F10) ] ";

            SetColor(BLACK, WHITE);
            cout << "    ";
            SetColor(GRAY, BLACK);
            cout << " [ HUY BO (ESC) ] ";
            SetColor(BLACK, WHITE);

            int stRow = boxY + 6 + nFields;
            gotoXY(boxX + 2, stRow);
            if (statusMsg.empty()) {
                SetColor(BLACK, GRAY);
                cout << padRight("  Nhap day du cac truong tren bang phu roi chon [LUU THONG TIN].", innerW - 2);
            } else {
                SetColor(BLACK, statusIsErr ? LIGHT_RED : LIGHT_GREEN);
                cout << padRight("  [!] " + statusMsg, innerW - 2);
            }
            SetColor(BLACK, WHITE);
        };

        auto updateCursor = [&]() {
            if (focusIdx < nFields && !fields[focusIdx].readOnly) {
                syncScroll();
                gotoXY(inputX + (cursorPos - scrollOffset), boxY + 4 + focusIdx);
                ShowCursor(true);
            } else {
                ShowCursor(false);
            }
        };

        auto switchFocus = [&](int newIdx) {
            int prev = focusIdx;
            focusIdx = newIdx;
            scrollOffset = 0;
            cursorPos = (focusIdx < nFields) ? (int)fields[focusIdx].value.length() : 0;
            if (prev < nFields) drawFieldValue(prev);
            if (focusIdx < nFields) drawFieldValue(focusIdx);
            drawButtonsAndStatus();
            updateCursor();
        };

        drawFrame();
        for (int i = 0; i < nFields; i++) drawFieldValue(i);
        drawButtonsAndStatus();
        updateCursor();

        auto trySave = [&]() -> bool {
            for (int i = 0; i < nFields; i++) {
                while (!fields[i].value.empty() && fields[i].value.back() == ' ') {
                    fields[i].value.pop_back();
                }
                if (!fields[i].readOnly && fields[i].value.empty()) {
                    statusMsg = "Truong '" + fields[i].label + "' khong duoc de trong!";
                    statusIsErr = true;
                    switchFocus(i);
                    return false;
                }
            }
            if (validator != NULL) {
                string err = validator(fields, nFields, userData);
                if (!err.empty()) {
                    statusMsg = err;
                    statusIsErr = true;
                    drawButtonsAndStatus();
                    updateCursor();
                    return false;
                }
            }
            ShowCursor(false);
            return true;
        };

        while (true) {
            int ch = _getch();
            if (ch == 0 || ch == 224) {
                int k2 = _getch();
                if (k2 == KEY_UP) {
                    int next = (focusIdx == nFields) ? prevEditable(nFields) : prevEditable(focusIdx);
                    if (next == nFields && focusIdx == nFields) next = firstEditable();
                    switchFocus(next);
                } else if (k2 == KEY_DOWN) {
                    int next = (focusIdx == nFields) ? firstEditable() : nextEditable(focusIdx);
                    switchFocus(next);
                } else if (k2 == KEY_F10) {
                    if (trySave()) return true;
                } else if (focusIdx < nFields && !fields[focusIdx].readOnly) {
                    FormField &f = fields[focusIdx];
                    if (k2 == KEY_LEFT) {
                        if (f.type == FT_GENDER) {
                            f.value = (f.value == "Nam") ? "Nu" : "Nam";
                            cursorPos = (int)f.value.length();
                            drawFieldValue(focusIdx);
                            updateCursor();
                        } else if (cursorPos > 0) {
                            cursorPos--;
                            drawFieldValue(focusIdx);
                            updateCursor();
                        }
                    } else if (k2 == KEY_RIGHT) {
                        if (f.type == FT_GENDER) {
                            f.value = (f.value == "Nam") ? "Nu" : "Nam";
                            cursorPos = (int)f.value.length();
                            drawFieldValue(focusIdx);
                            updateCursor();
                        } else if (cursorPos < (int)f.value.length()) {
                            cursorPos++;
                            drawFieldValue(focusIdx);
                            updateCursor();
                        }
                    } else if (k2 == KEY_HOME) {
                        cursorPos = 0;
                        drawFieldValue(focusIdx);
                        updateCursor();
                    } else if (k2 == KEY_END) {
                        cursorPos = (int)f.value.length();
                        drawFieldValue(focusIdx);
                        updateCursor();
                    } else if (k2 == KEY_DELETE && cursorPos < (int)f.value.length()) {
                        f.value.erase(cursorPos, 1);
                        if (f.type == FT_ALPHA_SPACE || f.type == FT_GENDER) NormalizeTitleCase(f.value);
                        drawFieldValue(focusIdx);
                        updateCursor();
                    }
                }
                continue;
            }

            if (ch == KEY_ESC) {
                ShowCursor(false);
                return false;
            }

            if (ch == KEY_TAB) {
                int next = (focusIdx == nFields) ? firstEditable() : nextEditable(focusIdx);
                switchFocus(next);
                continue;
            }

            if (ch == KEY_ENTER) {
                if (focusIdx == nFields) {
                    if (trySave()) return true;
                } else {
                    switchFocus(nextEditable(focusIdx));
                }
                continue;
            }

            if (focusIdx >= nFields || fields[focusIdx].readOnly) continue;

            FormField &f = fields[focusIdx];
            if (ch == KEY_BACKSPACE) {
                if (cursorPos > 0) {
                    f.value.erase(cursorPos - 1, 1);
                    cursorPos--;
                    if (f.type == FT_ALPHA_SPACE || f.type == FT_GENDER) NormalizeTitleCase(f.value);
                    drawFieldValue(focusIdx);
                    updateCursor();
                }
                continue;
            }

            if (f.type == FT_GENDER && ch == ' ') {
                f.value = (f.value == "Nam") ? "Nu" : "Nam";
                cursorPos = (int)f.value.length();
                drawFieldValue(focusIdx);
                updateCursor();
                continue;
            }

            if (f.type == FT_ANSWER) {
                char u = (char)toupper(ch);
                if (u >= 'A' && u <= 'D') {
                    f.value = string(1, u);
                    cursorPos = 1;
                    drawFieldValue(focusIdx);
                    updateCursor();
                }
                continue;
            }

            if ((int)f.value.length() >= f.maxLen) continue;

            if (f.type == FT_CODE) {
                bool isAlpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
                bool isDigit = (ch >= '0' && ch <= '9');
                bool isSym = (ch == '-' || ch == '_');
                if (isAlpha || isDigit || isSym) {
                    char uc = isAlpha ? (char)toupper(ch) : (char)ch;
                    f.value.insert(cursorPos, 1, uc);
                    cursorPos++;
                    drawFieldValue(focusIdx);
                    updateCursor();
                }
            } else if (f.type == FT_ALPHA_SPACE || f.type == FT_GENDER) {
                if (ch == ' ') {
                    bool prevSp = (cursorPos == 0) || (f.value[cursorPos - 1] == ' ');
                    bool nextSp = (cursorPos < (int)f.value.length() && f.value[cursorPos] == ' ');
                    if (!prevSp && !nextSp) {
                        f.value.insert(cursorPos, 1, ' ');
                        cursorPos++;
                        NormalizeTitleCase(f.value);
                        drawFieldValue(focusIdx);
                        updateCursor();
                    }
                } else if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
                    f.value.insert(cursorPos, 1, (char)ch);
                    cursorPos++;
                    NormalizeTitleCase(f.value);
                    drawFieldValue(focusIdx);
                    updateCursor();
                }
            } else if (f.type == FT_TEXT) {
                if (ch == ' ') {
                    bool prevSp = (cursorPos == 0) || (f.value[cursorPos - 1] == ' ');
                    bool nextSp = (cursorPos < (int)f.value.length() && f.value[cursorPos] == ' ');
                    if (!prevSp && !nextSp) {
                        f.value.insert(cursorPos, 1, ' ');
                        cursorPos++;
                        drawFieldValue(focusIdx);
                        updateCursor();
                    }
                } else if (ch >= 33 && ch <= 126 && ch != ',' && ch != '|') {
                    f.value.insert(cursorPos, 1, (char)ch);
                    cursorPos++;
                    drawFieldValue(focusIdx);
                    updateCursor();
                }
            }
        }
    }
}