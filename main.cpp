#include "matrix.h"
#include <windows.h>
#include <commctrl.h>
#include <string>
#include <algorithm>

#pragma comment(lib, "comctl32.lib")

// Идентификаторы элементов
constexpr int ID_EDIT_ROWS1 = 111;  // Изменено для Edit матрицы 1
constexpr int ID_EDIT_COLS1 = 112;
constexpr int ID_EDIT_ROWS2 = 113;  // Изменено для Edit матрицы 2
constexpr int ID_EDIT_COLS2 = 114;
constexpr int ID_EDIT_MATRIX1 = 104;
constexpr int ID_EDIT_MATRIX2 = 105;
constexpr int ID_BUTTON_ADD = 106;
constexpr int ID_BUTTON_MUL = 107;
constexpr int ID_EDIT_RESULT = 108;
constexpr int ID_TEXT_SIZE1 = 109;
constexpr int ID_TEXT_SIZE2 = 110;


// Константы интерфейса
constexpr int MATRIX_EDIT_WIDTH = 200;
constexpr int MATRIX_EDIT_HEIGHT = 150;
constexpr int CONTROL_HEIGHT = 20;
constexpr int CONTROL_MARGIN = 10;

// Глобальные переменные
int g_matrix1Rows = 2;
int g_matrix1Cols = 2;
int g_matrix2Rows = 2;
int g_matrix2Cols = 2;

// Функция создания элементов
HWND CreateControl(LPCWSTR className, LPCWSTR text, DWORD style, 
                  int x, int y, int width, int height, 
                  HWND parent, int id) {
    return CreateWindowW(
        className, text,
        WS_CHILD | WS_VISIBLE | style,
        x, y, width, height,
        parent, reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        nullptr, nullptr
    );
}

// Создание Spin Control
HWND CreateSpinControl(HWND hwnd, int x, int y, int editId, int current, int min, int max) {
    // Создаем Edit с указанным ID
    HWND hEdit = CreateControl(L"EDIT", std::to_wstring(current).c_str(), 
                              WS_BORDER | ES_NUMBER | ES_CENTER | WS_CHILD | WS_VISIBLE,
                              x, y, 40, CONTROL_HEIGHT, hwnd, editId);
    
    // Создаем спиннер (без ID)
    HWND hSpin = CreateWindowW(
        UPDOWN_CLASSW, nullptr,
        WS_CHILD | WS_VISIBLE | UDS_SETBUDDYINT | UDS_ALIGNRIGHT | UDS_ARROWKEYS | UDS_HOTTRACK,
        x + 40, y, 15, CONTROL_HEIGHT,
        hwnd, nullptr, nullptr, nullptr
    );
    
    // Связываем спиннер с Edit
    SendMessageW(hSpin, UDM_SETBUDDY, (WPARAM)hEdit, 0);
    SendMessageW(hSpin, UDM_SETRANGE32, min, max);
    SendMessageW(hSpin, UDM_SETPOS32, 0, current);
    
    return hSpin;
}

// Функция для получения значения из Edit
int GetSpinValue(HWND hwnd, int editId) {
    wchar_t buf[32];
    GetDlgItemTextW(hwnd, editId, buf, 32);
    try {
        return std::stoi(buf);
    } catch (...) {
        return 0;
    }
}

// Функция для получения текста из Edit
std::wstring GetWindowTextAsString(HWND hwnd) {
    int len = GetWindowTextLengthW(hwnd) + 1;
    wchar_t* buf = new wchar_t[len];
    GetWindowTextW(hwnd, buf, len);
    std::wstring text(buf);
    delete[] buf;
    return text;
}

// Обновление подписей размеров матриц
void UpdateSizeLabels(HWND hwnd) {
    SetWindowTextW(GetDlgItem(hwnd, ID_TEXT_SIZE1), 
        (L"Rows: " + std::to_wstring(g_matrix1Rows) + L" Cols: " + std::to_wstring(g_matrix1Cols)).c_str());
    SetWindowTextW(GetDlgItem(hwnd, ID_TEXT_SIZE2), 
        (L"Rows: " + std::to_wstring(g_matrix2Rows) + L" Cols: " + std::to_wstring(g_matrix2Cols)).c_str());
}

// Оконная процедура
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        INITCOMMONCONTROLSEX icc;
        icc.dwSize = sizeof(icc);
        icc.dwICC = ICC_UPDOWN_CLASS;
        InitCommonControlsEx(&icc);

        int yPos = CONTROL_MARGIN;
        
        // Элементы управления размерностью матрицы 1
        CreateControl(L"STATIC", L"Rows:", 0, 
                     CONTROL_MARGIN, yPos, 40, CONTROL_HEIGHT, hwnd, 0);
        CreateSpinControl(hwnd, CONTROL_MARGIN + 45, yPos, ID_EDIT_ROWS1, g_matrix1Rows, 1, 10);
        
        CreateControl(L"STATIC", L"Cols:", 0, 
                     CONTROL_MARGIN + 90, yPos, 40, CONTROL_HEIGHT, hwnd, 0);
        CreateSpinControl(hwnd, CONTROL_MARGIN + 135, yPos, ID_EDIT_COLS1, g_matrix1Cols, 1, 10);

        // Элементы управления размерностью матрицы 2
        CreateControl(L"STATIC", L"Rows:", 0, 
                     CONTROL_MARGIN + 190, yPos, 40, CONTROL_HEIGHT, hwnd, 0);
        CreateSpinControl(hwnd, CONTROL_MARGIN + 235, yPos, ID_EDIT_ROWS2, g_matrix2Rows, 1, 10);
        
        CreateControl(L"STATIC", L"Cols:", 0, 
                     CONTROL_MARGIN + 280, yPos, 40, CONTROL_HEIGHT, hwnd, 0);
        CreateSpinControl(hwnd, CONTROL_MARGIN + 325, yPos, ID_EDIT_COLS2, g_matrix2Cols, 1, 10);


        yPos += CONTROL_HEIGHT + CONTROL_MARGIN;
        
        // Поля для матриц и результата (новая компоновка)
        int matrixAreaWidth = MATRIX_EDIT_WIDTH * 2 + CONTROL_MARGIN * 3;
        int resultX = CONTROL_MARGIN + MATRIX_EDIT_WIDTH * 2 + CONTROL_MARGIN;
        
        // Результат теперь сверху
        CreateControl(L"STATIC", L"Result:", 0, 
                     resultX, yPos, 80, CONTROL_HEIGHT, hwnd, 0);
        CreateControl(L"EDIT", L"", ES_MULTILINE | WS_BORDER | WS_VSCROLL | ES_READONLY, 
                     resultX, yPos + CONTROL_HEIGHT, 
                     MATRIX_EDIT_WIDTH, MATRIX_EDIT_HEIGHT, hwnd, ID_EDIT_RESULT);

        // Кнопки операций под результатом
        int buttonsY = yPos + CONTROL_HEIGHT + MATRIX_EDIT_HEIGHT + CONTROL_MARGIN;
        CreateControl(L"BUTTON", L"Add", 0, 
                     resultX, buttonsY, 
                     80, CONTROL_HEIGHT * 2, hwnd, ID_BUTTON_ADD);
        
        CreateControl(L"BUTTON", L"Multiply", 0, 
                     resultX + 90, buttonsY, 
                     80, CONTROL_HEIGHT * 2, hwnd, ID_BUTTON_MUL);

        // Поля для матриц 1 и 2
        CreateControl(L"STATIC", L"Matrix 1:", 0, 
                     CONTROL_MARGIN, yPos, 80, CONTROL_HEIGHT, hwnd, 0);
        CreateControl(L"EDIT", L"", ES_MULTILINE | WS_BORDER | WS_VSCROLL, 
                     CONTROL_MARGIN, yPos + CONTROL_HEIGHT, 
                     MATRIX_EDIT_WIDTH, MATRIX_EDIT_HEIGHT, hwnd, ID_EDIT_MATRIX1);
        
        // Текст размера матрицы 1
        CreateControl(L"STATIC", L"Rows: 2 Cols: 2", SS_LEFT, 
                     CONTROL_MARGIN, yPos + CONTROL_HEIGHT + MATRIX_EDIT_HEIGHT + 5, 
                     200, CONTROL_HEIGHT, hwnd, ID_TEXT_SIZE1);

        CreateControl(L"STATIC", L"Matrix 2:", 0, 
                     CONTROL_MARGIN + MATRIX_EDIT_WIDTH + CONTROL_MARGIN, yPos, 80, CONTROL_HEIGHT, hwnd, 0);
        CreateControl(L"EDIT", L"", ES_MULTILINE | WS_BORDER | WS_VSCROLL, 
                     CONTROL_MARGIN + MATRIX_EDIT_WIDTH + CONTROL_MARGIN, yPos + CONTROL_HEIGHT, 
                     MATRIX_EDIT_WIDTH, MATRIX_EDIT_HEIGHT, hwnd, ID_EDIT_MATRIX2);
        
        // Текст размера матрицы 2
        CreateControl(L"STATIC", L"Rows: 2 Cols: 2", SS_LEFT, 
                     CONTROL_MARGIN + MATRIX_EDIT_WIDTH + CONTROL_MARGIN, 
                     yPos + CONTROL_HEIGHT + MATRIX_EDIT_HEIGHT + 5, 
                     200, CONTROL_HEIGHT, hwnd, ID_TEXT_SIZE2);

        // Инициализация подписей
        UpdateSizeLabels(hwnd);
        break;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        int code = HIWORD(wParam);
        
        // Обработка изменений в полях размеров матриц
        if (code == EN_CHANGE) {
            if (id == ID_EDIT_ROWS1 || id == ID_EDIT_COLS1 || 
                id == ID_EDIT_ROWS2 || id == ID_EDIT_COLS2) {
                
                // Обновляем глобальные переменные
                g_matrix1Rows = GetSpinValue(hwnd, ID_EDIT_ROWS1);
                g_matrix1Cols = GetSpinValue(hwnd, ID_EDIT_COLS1);
                g_matrix2Rows = GetSpinValue(hwnd, ID_EDIT_ROWS2);
                g_matrix2Cols = GetSpinValue(hwnd, ID_EDIT_COLS2);
                
                // Обновляем подписи
                UpdateSizeLabels(hwnd);
            }
        }
        
        // Обработка кнопок операций
        if (id == ID_BUTTON_ADD || id == ID_BUTTON_MUL) {
            // Получаем актуальные значения размеров
            g_matrix1Rows = GetSpinValue(hwnd, ID_EDIT_ROWS1);
            g_matrix1Cols = GetSpinValue(hwnd, ID_EDIT_COLS1);
            g_matrix2Rows = GetSpinValue(hwnd, ID_EDIT_ROWS2);
            g_matrix2Cols = GetSpinValue(hwnd, ID_EDIT_COLS2);
            UpdateSizeLabels(hwnd);
            
            try {
                // Чтение матрицы 1
                Matrix mat1 = Matrix::fromString(
                    GetWindowTextAsString(GetDlgItem(hwnd, ID_EDIT_MATRIX1)), 
                    g_matrix1Rows, g_matrix1Cols);
                
                // Чтение матрицы 2
                Matrix mat2 = Matrix::fromString(
                    GetWindowTextAsString(GetDlgItem(hwnd, ID_EDIT_MATRIX2)), 
                    g_matrix2Rows, g_matrix2Cols);
                
                if (id == ID_BUTTON_ADD) {
                    // Сложение матриц
                    if (mat1.getRows() != mat2.getRows() || mat1.getCols() != mat2.getCols()) {
                        throw std::runtime_error("Matrix dimensions must match for addition");
                    }
                    Matrix result = mat1 + mat2;
                    SetWindowTextW(GetDlgItem(hwnd, ID_EDIT_RESULT), result.toString().c_str());
                } 
                else {
                    // Умножение матриц
                    if (g_matrix2Rows == 1 && g_matrix2Cols == 1) {
                        // Умножение на скаляр
                        Matrix result = mat1 * mat2(0, 0);
                        SetWindowTextW(GetDlgItem(hwnd, ID_EDIT_RESULT), result.toString().c_str());
                    } else {
                        // Умножение матриц
                        if (mat1.getCols() != mat2.getRows()) {
                            throw std::runtime_error(
                                "Columns of first matrix must match rows of second matrix");
                        }
                        Matrix result = mat1 * mat2;
                        SetWindowTextW(GetDlgItem(hwnd, ID_EDIT_RESULT), result.toString().c_str());
                    }
                }
            } catch (const std::exception& e) {
                MessageBoxW(hwnd, 
                    (L"Error: " + std::wstring(e.what(), e.what() + strlen(e.what()))).c_str(), 
                    L"Error", MB_OK | MB_ICONERROR);
            }
        }
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

// WinMain остаётся без изменений

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"MatrixCalculatorClass";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);
    wc.style = CS_HREDRAW | CS_VREDRAW;

    if (!RegisterClassW(&wc)) {
        MessageBoxW(nullptr, L"Window Registration Failed!", L"Error", MB_ICONERROR);
        return 0;
    }

    HWND hwnd = CreateWindowW(
        wc.lpszClassName,
        L"Matrix Calculator",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT, 700, 400,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!hwnd) {
        MessageBoxW(nullptr, L"Window Creation Failed!", L"Error", MB_ICONERROR);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}