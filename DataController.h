#pragma once
#include "DataStruct.h"
#include <iostream>

using namespace std;

namespace DataController {

    // 1. THAO TAC VOI LOP HANH CHINH (Mang con tro luon sap xep tang theo MALOP)

    // Tim vi tri cua Lop bang Thuat toan Tim kiem Nhi phan (Binary Search) - O(log n)
    inline int TimViTriLop(DS_LOP &ds, string maLop) {
        int left = 0;
        int right = ds.n - 1;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if (ds.nodes[mid]->MALOP == maLop) return mid;
            if (ds.nodes[mid]->MALOP < maLop) left = mid + 1;
            else right = mid - 1;
        }
        return -1;
    }

    inline Lop* TimLop(DS_LOP &ds, string maLop) {
        int idx = TimViTriLop(ds, maLop);
        return (idx != -1) ? ds.nodes[idx] : NULL;
    }

    // Them Lop moi va duy tri thu tu tang dan theo MALOP (Insertion Sort)
    inline bool ThemLop(DS_LOP &ds, Lop* lopMoi) {
        if (ds.n >= MAX_LOP) return false;
        if (TimViTriLop(ds, lopMoi->MALOP) != -1) return false;

        int i = ds.n - 1;
        while (i >= 0 && ds.nodes[i]->MALOP > lopMoi->MALOP) {
            ds.nodes[i + 1] = ds.nodes[i];
            i--;
        }
        ds.nodes[i + 1] = lopMoi;
        ds.n++;
        return true;
    }

    // Xoa Lop (Chi cho phep xoa khi lop chua co sinh vien nao)
    inline bool XoaLop(DS_LOP &ds, string maLop) {
        int idx = TimViTriLop(ds, maLop);
        if (idx == -1) return false;
        if (ds.nodes[idx]->dssv.head != NULL) return false; // Rang buoc khoa ngoai

        delete ds.nodes[idx];
        for (int i = idx; i < ds.n - 1; i++) {
            ds.nodes[i] = ds.nodes[i + 1];
        }
        ds.n--;
        return true;
    }

    // 2. THAO TAC VOI MON HOC (Cay Nhi Phan Tim Kiem - BST theo MAMH)

    inline nodeMH* TimMonHoc(TREE_MONHOC root, string maMH) {
        nodeMH* p = root;
        while (p != NULL) {
            if (maMH == p->data.MAMH) return p;
            if (maMH < p->data.MAMH) p = p->left;
            else p = p->right;
        }
        return NULL;
    }

    inline nodeMH* ThemMonHoc(TREE_MONHOC &root, const MonHoc &mh) {
        if (root == NULL) {
            root = new nodeMH(mh);
            return root;
        }
        if (mh.MAMH < root->data.MAMH)
            root->left = ThemMonHoc(root->left, mh);
        else if (mh.MAMH > root->data.MAMH)
            root->right = ThemMonHoc(root->right, mh);
        return root;
    }

    // Kiem tra xem mon hoc da co sinh vien nao thi hay chua
    inline bool KiemTraMonHocDaThi(DS_LOP &dsLop, string maMH) {
        for (int i = 0; i < dsLop.n; i++) {
            nodeSV* pSV = dsLop.nodes[i]->dssv.head;
            while (pSV != NULL) {
                nodeDiem* pDiem = pSV->data.dsDiem.head;
                while (pDiem != NULL) {
                    if (pDiem->data.MAMH == maMH) return true;
                    pDiem = pDiem->next;
                }
                pSV = pSV->next;
            }
        }
        return false;
    }

    // Tim node cuc trai cua cay con phai (Phan tu the mang khi xoa node BST co 2 con)
    inline nodeMH* TimNodeTheMang(nodeMH* p) {
        while (p != NULL && p->left != NULL) {
            p = p->left;
        }
        return p;
    }

    // Xoa 1 node Mon Hoc tren Cay BST (Chi xoa khi dsCHT rong va chua co SV thi)
    inline nodeMH* XoaMonHocBST(TREE_MONHOC root, string maMH, bool &deleted) {
        if (root == NULL) return NULL;

        if (maMH < root->data.MAMH) {
            root->left = XoaMonHocBST(root->left, maMH, deleted);
        } else if (maMH > root->data.MAMH) {
            root->right = XoaMonHocBST(root->right, maMH, deleted);
        } else {
            // Khong cho xoa neu mon hoc da co cau hoi thi
            if (root->data.dsCHT.head != NULL) {
                deleted = false;
                return root;
            }
            deleted = true;
            // TH1 & TH2: Node la hoac chi co 1 cay con
            if (root->left == NULL) {
                nodeMH* temp = root->right;
                delete root;
                return temp;
            } else if (root->right == NULL) {
                nodeMH* temp = root->left;
                delete root;
                return temp;
            }

            // TH3: Node co du 2 cay con -> Tim node nho nhat ben cay con phai the mang
            nodeMH* temp = TimNodeTheMang(root->right);
            root->data.MAMH = temp->data.MAMH;
            root->data.TENMH = temp->data.TENMH;
            root->data.dsCHT = temp->data.dsCHT;
            // Ngat lien ket dsCHT o node the mang truoc khi de quy xoa node the mang
            temp->data.dsCHT.head = NULL;
            temp->data.dsCHT.soLuong = 0;

            bool dummy = false;
            root->right = XoaMonHocBST(root->right, temp->data.MAMH, dummy);
        }
        return root;
    }

    // Dem tong so node tren cay BST
    inline int DemSoMonHoc(TREE_MONHOC root) {
        if (root == NULL) return 0;
        return 1 + DemSoMonHoc(root->left) + DemSoMonHoc(root->right);
    }

    // Duyet Trung tu (LNR) do cac node cua cay BST ra mang con tro theo thu tu MAMH tang dan
    inline void DuyetLNR_RaMang(TREE_MONHOC root, nodeMH* arr[], int &idx) {
        if (root == NULL) return;
        DuyetLNR_RaMang(root->left, arr, idx);
        arr[idx++] = root;
        DuyetLNR_RaMang(root->right, arr, idx);
    }

    // 3. THAO TAC VOI SINH VIEN (Danh sach lien ket don)

    // Them Sinh Vien vao cuoi DSLK cua Lop de bao toan thu tu
    inline void ThemSinhVienVaoLop(Lop* lop, const SinhVien &sv) {
        nodeSV* p = new nodeSV(sv);
        if (lop->dssv.head == NULL) {
            lop->dssv.head = p;
        } else {
            nodeSV* last = lop->dssv.head;
            while (last->next != NULL) last = last->next;
            last->next = p;
        }
        lop->dssv.soLuong++;
    }

    // Quet toan bo cac lop de tim Sinh Vien theo MASV (Dam bao MASV la duy nhat toan truong)
    inline SinhVien* TimSinhVien(DS_LOP &dsLop, string maSV, Lop** outLop = NULL) {
        for (int i = 0; i < dsLop.n; i++) {
            nodeSV* p = dsLop.nodes[i]->dssv.head;
            while (p != NULL) {
                if (p->data.MASV == maSV) {
                    if (outLop != NULL) *outLop = dsLop.nodes[i];
                    return &(p->data);
                }
                p = p->next;
            }
        }
        return NULL;
    }

    // Xoa Sinh Vien khoi Lop (Chi cho phep xoa khi SV chua thi mon nao)
    inline bool XoaSinhVien(Lop* lop, string maSV) {
        nodeSV* p = lop->dssv.head;
        nodeSV* prev = NULL;

        while (p != NULL && p->data.MASV != maSV) {
            prev = p;
            p = p->next;
        }
        if (p == NULL) return false;
        if (p->data.dsDiem.head != NULL) return false; // Da co diem thi -> khong duoc xoa

        if (prev == NULL) lop->dssv.head = p->next;
        else prev->next = p->next;

        delete p;
        lop->dssv.soLuong--;
        return true;
    }

    // 4. THAO TAC VOI CAU HOI THI & DIEM THI (DSLK Don)

    // Them Cau Hoi Thi vao cuoi danh sach cau hoi cua Mon Hoc
    inline void ThemCauHoiThi(MonHoc* mh, const CauHoiThi &cht) {
        nodeCHT* p = new nodeCHT(cht);
        if (mh->dsCHT.head == NULL) {
            mh->dsCHT.head = p;
        } else {
            nodeCHT* last = mh->dsCHT.head;
            while (last->next != NULL) last = last->next;
            last->next = p;
        }
        mh->dsCHT.soLuong++;
    }

    inline CauHoiThi* TimCauHoiTheoID(MonHoc* mh, int id) {
        nodeCHT* p = mh->dsCHT.head;
        while (p != NULL) {
            if (p->data.Id == id) return &(p->data);
            p = p->next;
        }
        return NULL;
    }

    inline bool XoaCauHoiThi(MonHoc* mh, int idCauHoi) {
        nodeCHT* p = mh->dsCHT.head;
        nodeCHT* prev = NULL;

        while (p != NULL && p->data.Id != idCauHoi) {
            prev = p;
            p = p->next;
        }
        if (p == NULL) return false;

        if (prev == NULL) mh->dsCHT.head = p->next;
        else prev->next = p->next;

        delete p;
        mh->dsCHT.soLuong--;
        return true;
    }

    // Them Diem Thi vao cuoi danh sach diem cua Sinh Vien
    inline void ThemDiemThi(SinhVien* sv, const DiemThi &dt) {
        nodeDiem* p = new nodeDiem(dt);
        if (sv->dsDiem.head == NULL) {
            sv->dsDiem.head = p;
        } else {
            nodeDiem* last = sv->dsDiem.head;
            while (last->next != NULL) last = last->next;
            last->next = p;
        }
        sv->dsDiem.soLuong++;
    }

    inline DiemThi* TimDiemThi(SinhVien* sv, string maMH) {
        nodeDiem* p = sv->dsDiem.head;
        while (p != NULL) {
            if (p->data.MAMH == maMH) return &(p->data);
            p = p->next;
        }
        return NULL;
    }

    // 5. GIAI PHONG BO NHO

    inline void GiaiPhongCayMonHoc(TREE_MONHOC &root) {
        if (root == NULL) return;
        GiaiPhongCayMonHoc(root->left);
        GiaiPhongCayMonHoc(root->right);

        nodeCHT* pCHT = root->data.dsCHT.head;
        while (pCHT != NULL) {
            nodeCHT* temp = pCHT;
            pCHT = pCHT->next;
            delete temp;
        }
        delete root;
        root = NULL;
    }

    inline void GiaiPhongDanhSachLop(DS_LOP &dsLop) {
        for (int i = 0; i < dsLop.n; i++) {
            nodeSV* pSV = dsLop.nodes[i]->dssv.head;
            while (pSV != NULL) {
                nodeDiem* pDiem = pSV->data.dsDiem.head;
                while (pDiem != NULL) {
                    nodeDiem* tempD = pDiem;
                    pDiem = pDiem->next;
                    delete tempD;
                }
                nodeSV* tempSV = pSV;
                pSV = pSV->next;
                delete tempSV;
            }
            delete dsLop.nodes[i];
        }
        dsLop.n = 0;
    }

    // 6. THONG KE DU LIEU

    inline int DemTongSinhVien(DS_LOP &dsLop) {
        int total = 0;
        for (int i = 0; i < dsLop.n; i++) total += dsLop.nodes[i]->dssv.soLuong;
        return total;
    }

    inline int DemTongCauHoi(TREE_MONHOC root) {
        if (root == NULL) return 0;
        return root->data.dsCHT.soLuong + DemTongCauHoi(root->left) + DemTongCauHoi(root->right);
    }

    inline int DemTongDiemThi(DS_LOP &dsLop) {
        int total = 0;
        for (int i = 0; i < dsLop.n; i++) {
            nodeSV* p = dsLop.nodes[i]->dssv.head;
            while (p != NULL) {
                total += p->data.dsDiem.soLuong;
                p = p->next;
            }
        }
        return total;
    }

    // 7. UNDO / REDO

    enum ActionType {
        ACT_ADD_LOP, ACT_EDIT_LOP, ACT_DEL_LOP,
        ACT_ADD_SV,  ACT_EDIT_SV,  ACT_DEL_SV,
        ACT_ADD_MH,  ACT_EDIT_MH,  ACT_DEL_MH,
        ACT_ADD_CHT, ACT_EDIT_CHT, ACT_DEL_CHT
    };

    struct UndoAction {
        ActionType type;
        string desc;
        string maLop;
        string tenLopCu, tenLopMoi;
        SinhVien svCu, svMoi;
        string maMH;
        string tenMHCu, tenMHMoi;
        CauHoiThi chtCu, chtMoi;
    };

    struct NodeUndo {
        UndoAction data;
        NodeUndo* next;
        NodeUndo(const UndoAction &act) : data(act), next(NULL) {}
    };

    struct StackUndo {
        NodeUndo* top = NULL;
        int count = 0;

        void Push(const UndoAction &act) {
            NodeUndo* p = new NodeUndo(act);
            p->next = top;
            top = p;
            count++;
        }

        bool Pop(UndoAction &outAct) {
            if (top == NULL) return false;
            NodeUndo* temp = top;
            outAct = temp->data;
            top = top->next;
            delete temp;
            count--;
            return true;
        }

        void Clear() {
            UndoAction dummy;
            while (Pop(dummy));
        }

        bool IsEmpty() { return top == NULL; }
    };

    // Hai ngan xep Undo va Redo toan cuc trong DataController
    static StackUndo g_UndoStack;
    static StackUndo g_RedoStack;

    inline void GhiNhanThaoTac(const UndoAction &act) {
        g_UndoStack.Push(act);
        g_RedoStack.Clear(); // Moi thao tac moi se xoa nhanh Redo cu
    }

    inline void XoaLichSuUndoRedo() {
        g_UndoStack.Clear();
        g_RedoStack.Clear();
    }

    // Ham thuc thi dao nguoc (isUndo = true) hoac lam lai (isUndo = false)
    inline bool ThucThiAction(const UndoAction &act, bool isUndo, DS_LOP &dsLop, TREE_MONHOC &dsMonHoc) {
        switch (act.type) {
            case ACT_ADD_LOP:
                if (isUndo) return XoaLop(dsLop, act.maLop);
                else {
                    Lop* l = new Lop{act.maLop, act.tenLopMoi, {NULL, 0}};
                    return ThemLop(dsLop, l);
                }
            case ACT_DEL_LOP:
                if (isUndo) {
                    Lop* l = new Lop{act.maLop, act.tenLopCu, {NULL, 0}};
                    return ThemLop(dsLop, l);
                } else return XoaLop(dsLop, act.maLop);
            case ACT_EDIT_LOP: {
                Lop* l = TimLop(dsLop, act.maLop);
                if (l == NULL) return false;
                l->TENLOP = isUndo ? act.tenLopCu : act.tenLopMoi;
                return true;
            }
            case ACT_ADD_SV: {
                Lop* l = TimLop(dsLop, act.maLop);
                if (l == NULL) return false;
                if (isUndo) return XoaSinhVien(l, act.svMoi.MASV);
                else { ThemSinhVienVaoLop(l, act.svMoi); return true; }
            }
            case ACT_DEL_SV: {
                Lop* l = TimLop(dsLop, act.maLop);
                if (l == NULL) return false;
                if (isUndo) { ThemSinhVienVaoLop(l, act.svCu); return true; }
                else return XoaSinhVien(l, act.svCu.MASV);
            }
            case ACT_EDIT_SV: {
                SinhVien* sv = TimSinhVien(dsLop, act.svCu.MASV);
                if (sv == NULL) return false;
                SinhVien target = isUndo ? act.svCu : act.svMoi;
                sv->HO = target.HO; sv->TEN = target.TEN;
                sv->PHAI = target.PHAI;
                return true;
            }
            case ACT_ADD_MH:
                if (isUndo) {
                    bool del = false;
                    dsMonHoc = XoaMonHocBST(dsMonHoc, act.maMH, del);
                    return del;
                } else {
                    MonHoc mh = {act.maMH, act.tenMHMoi, {NULL, 0}};
                    ThemMonHoc(dsMonHoc, mh);
                    return true;
                }
            case ACT_DEL_MH:
                if (isUndo) {
                    MonHoc mh = {act.maMH, act.tenMHCu, {NULL, 0}};
                    ThemMonHoc(dsMonHoc, mh);
                    return true;
                } else {
                    bool del = false;
                    dsMonHoc = XoaMonHocBST(dsMonHoc, act.maMH, del);
                    return del;
                }
            case ACT_EDIT_MH: {
                nodeMH* p = TimMonHoc(dsMonHoc, act.maMH);
                if (p == NULL) return false;
                p->data.TENMH = isUndo ? act.tenMHCu : act.tenMHMoi;
                return true;
            }
            case ACT_ADD_CHT: {
                nodeMH* p = TimMonHoc(dsMonHoc, act.maMH);
                if (p == NULL) return false;
                if (isUndo) return XoaCauHoiThi(&(p->data), act.chtMoi.Id);
                else { ThemCauHoiThi(&(p->data), act.chtMoi); return true; }
            }
            case ACT_DEL_CHT: {
                nodeMH* p = TimMonHoc(dsMonHoc, act.maMH);
                if (p == NULL) return false;
                if (isUndo) { ThemCauHoiThi(&(p->data), act.chtCu); return true; }
                else return XoaCauHoiThi(&(p->data), act.chtCu.Id);
            }
            case ACT_EDIT_CHT: {
                nodeMH* p = TimMonHoc(dsMonHoc, act.maMH);
                if (p == NULL) return false;
                CauHoiThi* c = TimCauHoiTheoID(&(p->data), act.chtCu.Id);
                if (c == NULL) return false;
                *c = isUndo ? act.chtCu : act.chtMoi;
                return true;
            }
        }
        return false;
    }

    inline bool ThucHienUndo(DS_LOP &dsLop, TREE_MONHOC &dsMonHoc, string &outMsg) {
        UndoAction act;
        if (!g_UndoStack.Pop(act)) {
            outMsg = "Khong co thao tac nao de Hoan tac (Undo)!";
            return false;
        }
        if (ThucThiAction(act, true, dsLop, dsMonHoc)) {
            g_RedoStack.Push(act);
            outMsg = "UNDO thanh cong: " + act.desc;
            return true;
        }
        outMsg = "Khong the Undo thao tac nay do rang buoc du lieu!";
        return false;
    }

    inline bool ThucHienRedo(DS_LOP &dsLop, TREE_MONHOC &dsMonHoc, string &outMsg) {
        UndoAction act;
        if (!g_RedoStack.Pop(act)) {
            outMsg = "Khong co thao tac nao de Lam lai (Redo)!";
            return false;
        }
        if (ThucThiAction(act, false, dsLop, dsMonHoc)) {
            g_UndoStack.Push(act);
            outMsg = "REDO thanh cong: " + act.desc;
            return true;
        }
        outMsg = "Khong the Redo thao tac nay!";
        return false;
    }
}