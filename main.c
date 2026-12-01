#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "scheduler.h"

#define ID_LOAD       101
#define ID_DATA       102
#define ID_VALIDATE   103
#define ID_GREEDY     104
#define ID_BACKTRACK  105
#define ID_SHOW       106
#define ID_CLEAR      107

static HWND hOutput;
static HWND hStatus;
static HFONT hFont;
static char output_buffer[OUTPUT_LEN];

static void set_output(const char *text)
{
    SetWindowTextA(hOutput, text);
}

static void set_status(const char *text)
{
    SetWindowTextA(hStatus, text);
}

static HWND make_button(HWND parent, const char *label, int id,
                        int x, int y, int width, int height)
{
    HWND h = CreateWindowA("BUTTON", label,
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        x, y, width, height, parent, (HMENU)(INT_PTR)id,
        GetModuleHandleA(NULL), NULL);
    SendMessageA(h, WM_SETFONT, (WPARAM)hFont, TRUE);
    return h;
}

static void apply_font(HWND h)
{
    SendMessageA(h, WM_SETFONT, (WPARAM)hFont, TRUE);
}

static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg,
                                   WPARAM wParam, LPARAM lParam)
{
    char message[500];

    switch (msg) {
    case WM_CREATE:
        hFont = CreateFontA(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, "Segoe UI");

        {
            HWND title = CreateWindowA("STATIC", "UniPlan - University Timetable Manager",
                WS_CHILD | WS_VISIBLE, 22, 14, 720, 34,
                hwnd, NULL, GetModuleHandleA(NULL), NULL);
            apply_font(title);
        }

        make_button(hwnd, "Load Sample Data", ID_LOAD, 22, 62, 150, 38);
        make_button(hwnd, "View Data", ID_DATA, 182, 62, 110, 38);
        make_button(hwnd, "Validate Data", ID_VALIDATE, 302, 62, 120, 38);
        make_button(hwnd, "Generate Greedy", ID_GREEDY, 432, 62, 135, 38);
        make_button(hwnd, "Backtracking", ID_BACKTRACK, 577, 62, 125, 38);
        make_button(hwnd, "Show Timetable", ID_SHOW, 712, 62, 130, 38);
        make_button(hwnd, "Clear", ID_CLEAR, 852, 62, 80, 38);

        hOutput = CreateWindowExA(WS_EX_CLIENTEDGE, "EDIT", "",
            WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_LEFT | ES_MULTILINE |
            ES_AUTOVSCROLL | ES_READONLY,
            22, 116, 910, 480, hwnd, NULL, GetModuleHandleA(NULL), NULL);
        apply_font(hOutput);

        hStatus = CreateWindowA("STATIC", "Welcome! Click Load Sample Data to begin.",
            WS_CHILD | WS_VISIBLE, 22, 610, 900, 28,
            hwnd, NULL, GetModuleHandleA(NULL), NULL);
        apply_font(hStatus);

        set_output(
            "Welcome to UniPlan!\r\n\r\n"
            "This simple desktop project demonstrates university timetable scheduling.\r\n\r\n"
            "1. Click Load Sample Data.\r\n"
            "2. Click Validate Data.\r\n"
            "3. Try Generate Greedy or Backtracking.\r\n"
            "4. Click Show Timetable to view the current allocation.\r\n\r\n"
            "Rules checked by the scheduler:\r\n"
            "- A teacher cannot teach two classes in the same time slot.\r\n"
            "- A student group cannot attend two classes in the same time slot.\r\n"
            "- A classroom cannot host two classes in the same time slot.\r\n"
            "- The classroom must have enough seats.");
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_LOAD:
            load_sample_data();
            show_data(output_buffer, sizeof(output_buffer));
            set_output(output_buffer);
            set_status("Sample data loaded. You can now validate and generate a timetable.");
            break;

        case ID_DATA:
            show_data(output_buffer, sizeof(output_buffer));
            set_output(output_buffer);
            set_status("Showing the sample university data.");
            break;

        case ID_VALIDATE:
            if (validate_data(message, sizeof(message)))
                set_status("Validation passed.");
            else
                set_status("Validation found a problem.");
            set_output(message);
            break;

        case ID_GREEDY:
            if (generate_greedy(output_buffer, sizeof(output_buffer)))
                set_status("Greedy algorithm scheduled every course.");
            else
                set_status("Greedy could not schedule every course. See unscheduled items.");
            set_output(output_buffer);
            break;

        case ID_BACKTRACK:
            if (generate_backtracking(output_buffer, sizeof(output_buffer)))
                set_status("Backtracking found a complete timetable.");
            else
                set_status("Backtracking could not find a complete timetable.");
            set_output(output_buffer);
            break;

        case ID_SHOW:
            show_timetable(output_buffer, sizeof(output_buffer));
            set_output(output_buffer);
            set_status("Showing the current timetable.");
            break;

        case ID_CLEAR:
            set_output("");
            set_status("Output cleared.");
            break;
        }
        return 0;

    case WM_DESTROY:
        if (hFont) DeleteObject(hFont);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previous,
                   LPSTR command_line, int show_command)
{
    const char CLASS_NAME[] = "UniPlanWindow";
    WNDCLASSA wc;
    HWND hwnd;
    MSG msg;

    (void)previous;
    (void)command_line;

    ZeroMemory(&wc, sizeof(wc));
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    if (!RegisterClassA(&wc)) {
        MessageBoxA(NULL, "Could not register the application window.",
                    "UniPlan Error", MB_ICONERROR);
        return 1;
    }

    hwnd = CreateWindowExA(0, CLASS_NAME,
        "UniPlan - Timetable Manager",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 980, 710,
        NULL, NULL, instance, NULL);

    if (!hwnd) {
        MessageBoxA(NULL, "Could not create the application window.",
                    "UniPlan Error", MB_ICONERROR);
        return 1;
    }

    ShowWindow(hwnd, show_command);
    UpdateWindow(hwnd);

    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return (int)msg.wParam;
}
