#pragma once
#include <windows.h>
#include <commctrl.h>
#include "../oberengine/sheet.h"

namespace BoardWindow
{
struct Style
{
    const wchar_t* name;
    const wchar_t* thumbnail;
};

struct StyleList
{
    const wchar_t* caption;
    const Style* styles;
    int count;
    int width, height;
};

class Appearance
{
    struct Dialog
    {
        Appearance& current;
        HMODULE data;
        StyleList pieces, boards;
    };

    static bool Populate(HWND dialog, int id, HMODULE data, const StyleList& group, int selected)
    {
        SetDlgItemTextW(dialog, id + 2, group.caption);
        HWND list = GetDlgItem(dialog, id);
        HIMAGELIST images = ImageList_Create(group.width, group.height, ILC_COLOR32, group.count, 1);
        if (!images)
            return false;
        ListView_SetImageList(list, images, LVSIL_NORMAL);
        ListView_SetIconSpacing(list, group.width + 18, group.height + 28);
        for (int i = 0; i < group.count; ++i)
        {
            const Style& style = group.styles[i];
            HBITMAP bitmap = OberEngine::LoadBoardBitmap(data, style.thumbnail, 0);
            if (!bitmap)
                return false;
            LVITEMW item = {};
            item.mask = LVIF_TEXT | LVIF_IMAGE;
            item.iItem = i;
            item.pszText = const_cast<wchar_t*>(style.name);
            item.iImage = ImageList_Add(images, bitmap, 0);
            DeleteObject(bitmap);
            if (item.iImage < 0 || SendMessageW(list, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item)) < 0)
                return false;
        }
        ListView_SetItemState(list, selected, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
        ListView_EnsureVisible(list, selected, FALSE);
        return true;
    }

    static INT_PTR CALLBACK Procedure(HWND hwnd, UINT msg, WPARAM key, LPARAM param)
    {
        if (msg == WM_INITDIALOG)
        {
            Dialog* dialog = reinterpret_cast<Dialog*>(param);
            SetWindowLongPtrW(hwnd, DWLP_USER, param);
            SetDlgItemTextW(hwnd, 5004, L"&Randomly choose appearance");
            CheckDlgButton(hwnd, 5004, dialog->current.random ? BST_CHECKED : BST_UNCHECKED);
            if (!Populate(hwnd, 5000, dialog->data, dialog->pieces, dialog->current.pieces) ||
                !Populate(hwnd, 5001, dialog->data, dialog->boards, dialog->current.board))
                EndDialog(hwnd, IDCANCEL);
            return TRUE;
        }
        if (msg != WM_COMMAND)
            return FALSE;
        Dialog* dialog = reinterpret_cast<Dialog*>(GetWindowLongPtrW(hwnd, DWLP_USER));
        if (LOWORD(key) == IDOK && dialog)
        {
            int piece = ListView_GetNextItem(GetDlgItem(hwnd, 5000), -1, LVNI_SELECTED);
            int board = ListView_GetNextItem(GetDlgItem(hwnd, 5001), -1, LVNI_SELECTED);
            if (piece < 0 || board < 0)
                return TRUE;
            dialog->current.random = IsDlgButtonChecked(hwnd, 5004) == BST_CHECKED;
            dialog->current.pieces = piece;
            dialog->current.board = board;
            dialog->current.Randomize(dialog->pieces.count, dialog->boards.count);
            EndDialog(hwnd, IDOK);
            return TRUE;
        }
        if (LOWORD(key) != IDCANCEL)
            return FALSE;
        EndDialog(hwnd, IDCANCEL);
        return TRUE;
    }

  public:
    int pieces, board;
    bool random;
    Appearance() : pieces(0), board(0), random(false) {}

    void Randomize(int pieceCount, int boardCount)
    {
        if (!random)
            return;
        pieces = rand() % pieceCount;
        board = rand() % boardCount;
    }

    void Show(HWND owner, HMODULE language, HMODULE data, StyleList pieces, StyleList boards)
    {
        INITCOMMONCONTROLSEX controls = {sizeof controls, ICC_LISTVIEW_CLASSES};
        if (!InitCommonControlsEx(&controls))
            return;
        Dialog dialog = {*this, data, pieces, boards};
        DialogBoxParamW(language, MAKEINTRESOURCEW(500), owner, Procedure, reinterpret_cast<LPARAM>(&dialog));
    }
};
}
