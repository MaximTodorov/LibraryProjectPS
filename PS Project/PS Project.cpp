// PS Project.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "PS Project.h"
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

#define MAX_LOADSTRING 100


INT_PTR CALLBACK LibraryDialog(HWND, UINT, WPARAM, LPARAM);
// Global Variables:
HINSTANCE hInst;                                // current instance
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_PSPROJECT, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_PSPROJECT));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_PSPROJECT));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_PSPROJECT);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   DialogBox(
       hInst,
       MAKEINTRESOURCE(IDD_LIBRARY),
       nullptr,
       LibraryDialog);

   return FALSE;
}

//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {

    case IDM_LIBRARY:
        DialogBox(hInst, MAKEINTRESOURCE(IDD_LIBRARY), hWnd, LibraryDialog);
        break;
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            BeginPaint(hWnd, &ps);
            // TODO: Add any drawing code here...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}


std::wstring GetBookField(const std::wstring& book, int field)
{
    std::wstring cleanBook = book;

    if (cleanBook.rfind(L"[FAVORITE] ", 0) == 0)
        cleanBook = cleanBook.substr(11);

    std::vector<std::wstring> parts;
    size_t start = 0;
    size_t pos;

    while ((pos = cleanBook.find(L" | ", start)) != std::wstring::npos)
    {
        parts.push_back(cleanBook.substr(start, pos - start));
        start = pos + 3;
    }

    parts.push_back(cleanBook.substr(start));

    if (field == 4 && parts.size() > 4)
    {
        std::wstring isbn = parts[4];
        size_t isbnPos = isbn.find(L"ISBN: ");
        if (isbnPos != std::wstring::npos)
            isbn = isbn.substr(isbnPos + 6);

        return isbn;
    }

    if (field >= 0 && field < (int)parts.size())
        return parts[field];

    return L"";
}

void SortBooks(HWND hDlg, int sortType)
{
    int count = (int)SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETCOUNT, 0, 0);

    std::vector<std::wstring> books;

    for (int i = 0; i < count; i++)
    {
        wchar_t book[400];
        SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETTEXT, i, (LPARAM)book);
        books.push_back(book);
    }

    std::sort(books.begin(), books.end(), [sortType](const std::wstring& a, const std::wstring& b)
        {
            if (sortType == 2) // Year
            {
                return _wtoi(GetBookField(a, 2).c_str()) < _wtoi(GetBookField(b, 2).c_str());
            }

            return GetBookField(a, sortType) < GetBookField(b, sortType);
        });

    SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_RESETCONTENT, 0, 0);

    for (const auto& book : books)
    {
        SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_ADDSTRING, 0, (LPARAM)book.c_str());
    }
}

HBITMAP hBookImage = NULL;


INT_PTR CALLBACK LibraryDialog(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_INITDIALOG:
    {
        SendDlgItemMessage(hDlg, IDC_COMBO_SORT, CB_ADDSTRING, 0, (LPARAM)L"Title");
        SendDlgItemMessage(hDlg, IDC_COMBO_SORT, CB_ADDSTRING, 0, (LPARAM)L"Author");
        SendDlgItemMessage(hDlg, IDC_COMBO_SORT, CB_ADDSTRING, 0, (LPARAM)L"Year");
        SendDlgItemMessage(hDlg, IDC_COMBO_SORT, CB_SETCURSEL, 0, 0);

        SendDlgItemMessage(hDlg, IDC_COMBO_FILTER_GENRE, CB_ADDSTRING, 0, (LPARAM)L"All");
        SendDlgItemMessage(hDlg, IDC_COMBO_FILTER_GENRE, CB_ADDSTRING, 0, (LPARAM)L"Novel");
        SendDlgItemMessage(hDlg, IDC_COMBO_FILTER_GENRE, CB_ADDSTRING, 0, (LPARAM)L"Fantasy");
        SendDlgItemMessage(hDlg, IDC_COMBO_FILTER_GENRE, CB_ADDSTRING, 0, (LPARAM)L"History");
        SendDlgItemMessage(hDlg, IDC_COMBO_FILTER_GENRE, CB_ADDSTRING, 0, (LPARAM)L"Science");
        SendDlgItemMessage(hDlg, IDC_COMBO_FILTER_GENRE, CB_SETCURSEL, 0, 0);

        hBookImage = (HBITMAP)LoadImageW(
            NULL,
            L"C:\\Users\\daily\\OneDrive\\Desktop\\PS project\\PS Project\\x64\\Debug\\book.bmp",
            IMAGE_BITMAP,
            0,
            0,
            LR_LOADFROMFILE | LR_CREATEDIBSECTION
        );

        if (hBookImage != NULL)
        {
            SendDlgItemMessage(
                hDlg,
                IDC_PICTURE_BOOK,
                STM_SETIMAGE,
                IMAGE_BITMAP,
                (LPARAM)hBookImage);
        }
        else
        {
            DWORD error = GetLastError();

            wchar_t msg[200];
            wsprintf(msg, L"book.bmp was not loaded! Error code: %lu", error);

            MessageBox(hDlg, msg, L"Image error", MB_OK | MB_ICONERROR);
        }

        return TRUE;
    }


    case WM_COMMAND:

        switch (LOWORD(wParam))
        {
        case IDC_LIST_BOOKS:
        {
            if (HIWORD(wParam) == LBN_SELCHANGE)
            {
                int selected = (int)SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETCURSEL, 0, 0);

                if (selected != LB_ERR)
                {
                    wchar_t book[400];
                    SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETTEXT, selected, (LPARAM)book);

                    wchar_t title[100], author[100], year[20], genre[50], isbn[50];

                    // Ако книгата е маркирана като favorite, махаме префикса временно
                    wchar_t* cleanBook = book;
                    if (wcsncmp(book, L"[FAVORITE] ", 11) == 0)
                    {
                        cleanBook = book + 11;
                    }

                    int result = swscanf_s(
                        cleanBook,
                        L"%99[^|] | %99[^|] | %19[^|] | %49[^|] | ISBN: %49[^\n]",
                        title, (unsigned)_countof(title),
                        author, (unsigned)_countof(author),
                        year, (unsigned)_countof(year),
                        genre, (unsigned)_countof(genre),
                        isbn, (unsigned)_countof(isbn)
                    );

                    if (result == 5)
                    {
                        SetDlgItemText(hDlg, IDC_EDIT_TITLE, title);
                        SetDlgItemText(hDlg, IDC_EDIT_AUTHOR, author);
                        SetDlgItemText(hDlg, IDC_EDIT_YEAR, year);
                        SetDlgItemText(hDlg, IDC_EDIT_GENRE, genre);
                        SetDlgItemText(hDlg, IDC_EDIT_ISBN, isbn);
                    }
                }
            }

            return TRUE;
        }

        case IDC_BTN_ADD:
        {
            wchar_t title[100], author[100], year[20], genre[50], isbn[50];

            GetDlgItemText(hDlg, IDC_EDIT_TITLE, title, 100);
            GetDlgItemText(hDlg, IDC_EDIT_AUTHOR, author, 100);
            GetDlgItemText(hDlg, IDC_EDIT_YEAR, year, 20);
            GetDlgItemText(hDlg, IDC_EDIT_GENRE, genre, 50);
            GetDlgItemText(hDlg, IDC_EDIT_ISBN, isbn, 50);

            if (wcslen(title) == 0 || wcslen(author) == 0 || wcslen(year) == 0 ||
                wcslen(genre) == 0 || wcslen(isbn) == 0)
            {
                MessageBox(hDlg, L"Моля, попълнете всички полета!", L"Грешка", MB_OK | MB_ICONERROR);
                return TRUE;
            }

            wchar_t book[400];
            wsprintf(book, L"%s | %s | %s | %s | ISBN: %s",
                title, author, year, genre, isbn);

            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_ADDSTRING, 0, (LPARAM)book);

            return TRUE;
        }

        case IDC_BTN_EDIT:
        {
            int selected = (int)SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETCURSEL, 0, 0);

            if (selected == LB_ERR)
            {
                MessageBox(hDlg, L"Select a book first!", L"Error", MB_OK | MB_ICONERROR);
                return TRUE;
            }

            wchar_t title[100], author[100], year[20], genre[50], isbn[50];

            GetDlgItemText(hDlg, IDC_EDIT_TITLE, title, 100);
            GetDlgItemText(hDlg, IDC_EDIT_AUTHOR, author, 100);
            GetDlgItemText(hDlg, IDC_EDIT_YEAR, year, 20);
            GetDlgItemText(hDlg, IDC_EDIT_GENRE, genre, 50);
            GetDlgItemText(hDlg, IDC_EDIT_ISBN, isbn, 50);

            wchar_t book[400];
            wsprintf(book, L"%s | %s | %s | %s | ISBN: %s",
                title, author, year, genre, isbn);

            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_DELETESTRING, selected, 0);
            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_INSERTSTRING, selected, (LPARAM)book);
            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_SETCURSEL, selected, 0);

            return TRUE;
        }

        case IDC_BTN_DELETE:
        {
            int selected = (int)SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETCURSEL, 0, 0);

            if (selected == LB_ERR)
            {
                MessageBox(hDlg, L"Изберете книга от списъка!", L"Грешка", MB_OK | MB_ICONERROR);
                return TRUE;
            }

            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_DELETESTRING, selected, 0);
            return TRUE;
        }

        case IDC_BTN_CLEAR:
        {
            SetDlgItemText(hDlg, IDC_EDIT_TITLE, L"");
            SetDlgItemText(hDlg, IDC_EDIT_AUTHOR, L"");
            SetDlgItemText(hDlg, IDC_EDIT_YEAR, L"");
            SetDlgItemText(hDlg, IDC_EDIT_GENRE, L"");
            SetDlgItemText(hDlg, IDC_EDIT_ISBN, L"");
            return TRUE;
        }

        case IDC_BTN_IMPORT:
        {
            std::wifstream file(L"books.txt");

            if (!file)
            {
                MessageBox(hDlg, L"books.txt was not found!", L"Error", MB_OK | MB_ICONERROR);
                return TRUE;
            }

            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_RESETCONTENT, 0, 0);

            std::wstring line;

            while (std::getline(file, line))
            {
                if (!line.empty())
                {
                    SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_ADDSTRING, 0, (LPARAM)line.c_str());
                }
            }

            file.close();

            MessageBox(hDlg, L"Books imported from books.txt", L"Import", MB_OK);
            return TRUE;
        }

        case IDC_BTN_EXPORT:
        {
            std::wofstream file(L"books.txt");

            if (!file)
            {
                MessageBox(hDlg, L"Cannot create file!", L"Error", MB_OK | MB_ICONERROR);
                return TRUE;
            }

            int count = (int)SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETCOUNT, 0, 0);

            for (int i = 0; i < count; i++)
            {
                wchar_t book[400];
                SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETTEXT, i, (LPARAM)book);
                file << book << std::endl;
            }

            file.close();

            MessageBox(hDlg, L"Books exported to books.txt", L"Export", MB_OK);
            return TRUE;
        }

        case IDC_BTN_FAVORITE:
        {
            int selected = (int)SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETCURSEL, 0, 0);

            if (selected == LB_ERR)
            {
                MessageBox(hDlg, L"Select a book first!", L"Error", MB_OK | MB_ICONERROR);
                return TRUE;
            }

            wchar_t book[400];
            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_GETTEXT, selected, (LPARAM)book);

            wchar_t favoriteBook[450];

            if (wcsncmp(book, L"[FAVORITE] ", 11) == 0)
            {
                wcscpy_s(favoriteBook, book + 11);
            }
            else
            {
                wsprintf(favoriteBook, L"[FAVORITE] %s", book);
            }

            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_DELETESTRING, selected, 0);
            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_INSERTSTRING, selected, (LPARAM)favoriteBook);
            SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_SETCURSEL, selected, 0);

            return TRUE;
        }

        case IDC_COMBO_SORT:
        {
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                int selectedSort = (int)SendDlgItemMessage(hDlg, IDC_COMBO_SORT, CB_GETCURSEL, 0, 0);

                // 0 = Title, 1 = Author, 2 = Year
                SortBooks(hDlg, selectedSort);
            }

            return TRUE;
        }

        case IDC_COMBO_FILTER_GENRE:
        {
            if (HIWORD(wParam) == CBN_SELCHANGE)
            {
                wchar_t selectedGenre[50];
                SendDlgItemMessage(hDlg, IDC_COMBO_FILTER_GENRE, CB_GETLBTEXT,
                    SendDlgItemMessage(hDlg, IDC_COMBO_FILTER_GENRE, CB_GETCURSEL, 0, 0),
                    (LPARAM)selectedGenre);

                SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_RESETCONTENT, 0, 0);

                std::wifstream file(L"books.txt");
                std::wstring line;

                while (std::getline(file, line))
                {
                    if (line.empty())
                        continue;

                    std::wstring genre = GetBookField(line, 3);

                    if (wcscmp(selectedGenre, L"All") == 0 || genre == selectedGenre)
                    {
                        SendDlgItemMessage(hDlg, IDC_LIST_BOOKS, LB_ADDSTRING, 0, (LPARAM)line.c_str());
                    }
                }

                file.close();
            }

            return TRUE;
        }

        case IDCANCEL:
            if (hBookImage != NULL)
            {
                DeleteObject(hBookImage);
                hBookImage = NULL;
            }

            EndDialog(hDlg, IDCANCEL);
            return TRUE;
        }
        break;
    }
    return FALSE;
}