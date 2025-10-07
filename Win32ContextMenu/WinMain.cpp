#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <Windowsx.h>
#include <stdlib.h>

constexpr BYTE  ID_OPT1 = 1;
constexpr BYTE  ID_OPT2 = 2;
constexpr BYTE  ID_EXIT = 3;
constexpr DWORD WND_WIDTH   = 800;
constexpr DWORD WND_HEIGHT  = 600;
constexpr DWORD LINE_HEIGHT = 30;

LRESULT CALLBACK WndProc(
    _In_ HWND, 
	_In_ UINT, 
	_In_ WPARAM, 
	_In_ LPARAM);

int APIENTRY wWinMain(
    _In_	   HINSTANCE hInstance, 
    _In_opt_   HINSTANCE hPrevInstance, 
    _In_	   LPWSTR	 lpCmdLine, 
    _In_	   int	     nCmdShow) {
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	WNDCLASSEX wc;
    ZeroMemory(&wc, sizeof(wc));
    wc.cbSize        = sizeof(wc);
	wc.lpszClassName = L"54";
	wc.hInstance	 = hInstance;
	wc.lpfnWndProc	 = WndProc;
	wc.style		 = CS_HREDRAW | CS_VREDRAW;
	wc.lpszMenuName  = nullptr;
	wc.hCursor		 = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
	ATOM atom = RegisterClassExW(&wc);
    if (!atom) {
        wchar_t error[MAX_PATH];
        wsprintfW(error, L"Registration failed %lu", GetLastError());
        MessageBoxW(nullptr, (LPCWSTR)error, 0, MB_OK | MB_ICONERROR);
    }

    RECT rc = {0, 0, WND_WIDTH, WND_HEIGHT};
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
	HWND hWnd = CreateWindowExW(
		0, 
		L"54", 
		wc.lpszClassName, 
		WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 
		rc.right - rc.left, 
		rc.bottom - rc. top, 
		nullptr, 
		nullptr, 
		hInstance, 
		nullptr);
	ShowWindow(hWnd, SW_SHOW);
	UpdateWindow(hWnd);

	MSG msg{};
	while (GetMessageW(&msg, nullptr, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	return EXIT_SUCCESS;
}

LRESULT CALLBACK WndProc(
    _In_ HWND	hWnd,
    _In_ UINT	uMsg,
    _In_ WPARAM wParam,
    _In_ LPARAM lParam) {

    switch (uMsg) {
    case WM_CREATE:
    SetWindowLongPtrW(hWnd, GWLP_USERDATA, -1);  // storage given by window as tmp ptr, GLWP_USERDATA is a constant that tells Windows whether we storing or getting a stored value via calling GetWindowLongPtrW
    break;

    case WM_MOUSEMOVE: {
        int mouseY = GET_Y_LPARAM(lParam);
        int line = mouseY / LINE_HEIGHT;
        if (line != GetWindowLongPtrW(hWnd, GWLP_USERDATA)) {
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, line);
            InvalidateRect(hWnd, NULL, TRUE);      // send WM_PAINT msg to redraw this region
        }
    }
        break;

    case WM_LBUTTONDOWN: {
        int mouseY = GET_Y_LPARAM(lParam);
        int line = mouseY / LINE_HEIGHT;
        if (line >= 0 && line < 3) {
            const char* text =
                line == 0 ? "1stLn" :
                line == 1 ? "2ndLn" :
                            "3rdLn";
            MessageBoxA(hWnd, text, "clicked:", MB_OK);
        }
    }
        break;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);

        RECT clientRect;
        GetClientRect(hWnd, &clientRect);
        int width = clientRect.right;

        for (int i = 0; i < 3; i++) {
            RECT rect = { 0, i * LINE_HEIGHT, width, (i + 1) * LINE_HEIGHT };

            HBRUSH brush = CreateSolidBrush(
                (COLORREF)i == GetWindowLongPtr(hWnd, GWLP_USERDATA)
                ? RGB(200, 200, 200) : RGB(255, 255, 255));
            FillRect(hdc, &rect, brush);
            DeleteObject(brush);

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(0, 0, 0));

            const char* text =
                i == 0 ? "1st" :
                i == 1 ? "2nd" :
                         "3rd";

            RECT textRect = rect;
            textRect.left = 10;

            DrawTextA(hdc, text, -1, &textRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        }

        EndPaint(hWnd, &ps);
    }
        break;

	case WM_RBUTTONUP: {
        HMENU hPopupMenu = CreatePopupMenu();
        if (hPopupMenu) {
            AppendMenuW(hPopupMenu, MF_OWNERDRAW, ID_OPT1, L"");
            AppendMenuW(hPopupMenu, MF_OWNERDRAW, ID_OPT2, L"");
            AppendMenuW(hPopupMenu, MF_SEPARATOR, 0, NULL);
            AppendMenuW(hPopupMenu, MF_OWNERDRAW, ID_EXIT, L"");

            POINT pt;
            GetCursorPos(&pt);
            SetForegroundWindow(hWnd);
            TrackPopupMenu(hPopupMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hWnd, nullptr);
            PostMessage(hWnd, WM_NULL, 0, 0);
            DestroyMenu(hPopupMenu);
        }
    }
        break;

    case WM_MEASUREITEM: {
        LPMEASUREITEMSTRUCT mis = (LPMEASUREITEMSTRUCT)lParam;
    
        if (mis->CtlType == ODT_MENU) {
            LPCWSTR text = L"";
            switch (mis->itemID) {
            case ID_OPT1: text = L"Option 1"; break;
            case ID_OPT2: text = L"Option 2"; break;
            case ID_EXIT: text = L"Exit"; break;
            }

            HDC hDC = GetDC(nullptr);
            HFONT hFont = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
            HFONT hOldFont = (HFONT)SelectObject(hDC, hFont);
    
            SIZE textSize;
            GetTextExtentPoint32W(hDC, text, lstrlenW(text), &textSize);
    
            SelectObject(hDC, hOldFont);
            ReleaseDC(nullptr, hDC);
    
            mis->itemWidth  = textSize.cx + 80;
            mis->itemHeight = LINE_HEIGHT;     
        }
    }
        break;

    case WM_DRAWITEM: {
        LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;

        if (dis->CtlType == ODT_MENU) {
            COLORREF bgColor = (dis->itemState & ODS_SELECTED) ? RGB(200, 200, 200) : GetSysColor(COLOR_MENU);
            HBRUSH hBrush = CreateSolidBrush(bgColor);
            FillRect(dis->hDC, &dis->rcItem, hBrush);
            DeleteObject(hBrush);

            LPCWSTR text = L"";
            switch (dis->itemID) {
                case ID_OPT1: text = L"Option 1"; break;
                case ID_OPT2: text = L"Option 2"; break;
                case ID_EXIT: text = L"Exit";     break;
            }

            SetTextColor(dis->hDC, GetSysColor(COLOR_MENUTEXT));
            SetBkMode(dis->hDC, TRANSPARENT);
            DrawTextW(dis->hDC, text, -1, &dis->rcItem, DT_SINGLELINE | DT_VCENTER | DT_LEFT | DT_NOPREFIX);
        }
    }
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
            case ID_OPT1:
                MessageBoxW(hWnd, L"Option 1", L"Opt1", MB_OK | MB_ICONWARNING);
                break;
            case ID_OPT2:
                MessageBoxW(hWnd, L"Option 2", L"Opt2", MB_OK | MB_ICONERROR);
                break;
            case ID_EXIT:
                PostQuitMessage(0);
                break;
        }
        break;

	case WM_KEYUP:
		if (wParam == VK_F4) {
			PostQuitMessage(0);
			return EXIT_SUCCESS;
		}
        break;

	case WM_DESTROY:
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProcW(hWnd, uMsg, wParam, lParam);
	}
    return EXIT_SUCCESS;
}