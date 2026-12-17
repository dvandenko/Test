#include <windows.h>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>

using namespace std;

enum ControlId {
    ID_BTN_TASK1 = 101,
    ID_BTN_TASK2 = 102,
    ID_BTN_TASK3 = 103,
    ID_BTN_TASK4 = 104,
    ID_BTN_ALL = 105,
    ID_BTN_CLEAR = 106,
    ID_EDIT_OUT = 201
};

class University {
protected:
    wstring name;
    wstring city;
public:
    University(wstring n, wstring c) : name(n), city(c) {}
    virtual wstring getInfo() const {
        return L"[Університет] " + name + L", м. " + city;
    }
    virtual ~University() = default;
};

class Faculty : public University {
protected:
    wstring facultyName;
    int studentsCount;
public:
    Faculty(wstring n, wstring c, wstring f, int s)
        : University(n, c), facultyName(f), studentsCount(s) {
    }
    wstring getInfo() const override {
        return L"[Факультет] " + facultyName + L" (" + name + L", м. " + city +
            L"), студентів: " + to_wstring(studentsCount);
    }
};

class Department : public Faculty {
    wstring deptName;
    int teachersCount;
public:
    Department(wstring n, wstring c, wstring f, int s, wstring d, int t)
        : Faculty(n, c, f, s), deptName(d), teachersCount(t) {
    }
    wstring getInfo() const override {
        return L"[Кафедра] " + deptName + L" | Факультет: " + facultyName +
            L" (" + name + L"), викладачів: " + to_wstring(teachersCount);
    }
};

class SolidOfRevolution {
protected:
    double height;
    double radius;
public:
    SolidOfRevolution(double h, double r) : height(h), radius(r) {}
    virtual double volume() const {
        return 3.14159265358979 * radius * radius * height;
    }
    virtual wstring getInfo() const {
        wostringstream ss;
        ss << fixed << setprecision(2)
            << L"[Фігура обертання] r = " << radius
            << L", h = " << height
            << L", об'єм = " << volume();
        return ss.str();
    }
    virtual ~SolidOfRevolution() = default;
};

class Cone : public SolidOfRevolution {
public:
    Cone(double h, double r) : SolidOfRevolution(h, r) {}
    double volume() const override {
        return (1.0 / 3.0) * 3.14159265358979 * radius * radius * height;
    }
    double slantHeight() const {
        return sqrt(radius * radius + height * height);
    }
    wstring getInfo() const override {
        wostringstream ss;
        ss << fixed << setprecision(2)
            << L"[Конус] r = " << radius
            << L", h = " << height
            << L", твірна l = " << slantHeight()
            << L", об'єм = " << volume();
        return ss.str();
    }
};

template <typename T>
wstring findInRange(const T* arr, int size, T minVal, T maxVal) {
    wostringstream ss;
    ss << L"Елементи в діапазоні [" << minVal << L"; " << maxVal << L"]: ";
    bool found = false;
    for (int i = 0; i < size; ++i) {
        if (arr[i] >= minVal && arr[i] <= maxVal) {
            ss << arr[i] << L" ";
            found = true;
        }
    }
    if (!found) {
        ss << L"не знайдено";
    }
    return ss.str();
}

template <typename T1, typename T2>
class NumberPair {
    T1 first;
    T2 second;
public:
    NumberPair(T1 f, T2 s) : first(f), second(s) {}
    wstring toString() const {
        wostringstream ss;
        ss << L"Пара: (" << first << L", " << second
            << L") | Сума = " << (static_cast<double>(first) + static_cast<double>(second));
        return ss.str();
    }
};

wstring runTask1() {
    wostringstream out;
    out << L"=== Завдання 1: Університет – Факультет – Кафедра ===\r\n";
    University* arr[3];
    arr[0] = new University(L"МНТУ", L"Київ");
    arr[1] = new Faculty(L"МНТУ", L"Київ", L"Комп'ютерних наук", 450);
    arr[2] = new Department(L"МНТУ", L"Київ", L"Комп'ютерних наук", 450, L"Інженерії ПЗ", 18);
    for (int i = 0; i < 3; ++i) {
        out << arr[i]->getInfo() << L"\r\n";
        delete arr[i];
    }
    return out.str();
}

wstring runTask2() {
    wostringstream out;
    out << L"=== Завдання 2: Фігури обертання – Конус ===\r\n";
    SolidOfRevolution* arr[3];
    arr[0] = new SolidOfRevolution(10.0, 3.0);
    arr[1] = new Cone(10.0, 3.0);
    arr[2] = new Cone(6.0, 4.0);
    for (int i = 0; i < 3; ++i) {
        out << arr[i]->getInfo() << L"\r\n";
        delete arr[i];
    }
    return out.str();
}

wstring runTask3() {
    wostringstream out;
    out << L"=== Завдання 3: Шаблонна функція пошуку в діапазоні ===\r\n";
    int intArr[] = { -5, 2, 7, 12, 18, 25, 30 };
    double dblArr[] = { 1.1, 2.5, 4.8, 7.2, 9.9, 12.3 };
    wchar_t charArr[] = { L'a', L'd', L'g', L'm', L'p', L'z' };

    out << L"int:    " << findInRange(intArr, 7, 5, 20) << L"\r\n";
    out << L"double: " << findInRange(dblArr, 6, 2.0, 10.0) << L"\r\n";
    out << L"char:   " << findInRange(charArr, 6, L'c', L'o') << L"\r\n";
    return out.str();
}

wstring runTask4() {
    wostringstream out;
    out << L"=== Завдання 4: Шаблон класу для пари чисел ===\r\n";
    NumberPair<int, double> p1(10, 3.14);
    NumberPair<double, long> p2(7.5, 100000L);
    NumberPair<float, int> p3(2.25f, 8);

    out << p1.toString() << L"\r\n";
    out << p2.toString() << L"\r\n";
    out << p3.toString() << L"\r\n";
    return out.str();
}

HWND hEditOut = nullptr;
HFONT hFontMain = nullptr;
HFONT hFontMono = nullptr;

void setOutput(const wstring& text) {
    SetWindowTextW(hEditOut, text.c_str());
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        hFontMain = CreateFontW(17, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        hFontMono = CreateFontW(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, L"Consolas");

        HWND b1 = CreateWindowW(L"BUTTON", L"Завдання 1: Університет",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            15, 15, 220, 36, hwnd, (HMENU)(INT_PTR)ID_BTN_TASK1, nullptr, nullptr);
        HWND b2 = CreateWindowW(L"BUTTON", L"Завдання 2: Фігури / Конус",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            245, 15, 220, 36, hwnd, (HMENU)(INT_PTR)ID_BTN_TASK2, nullptr, nullptr);
        HWND b3 = CreateWindowW(L"BUTTON", L"Завдання 3: Пошук у діапазоні",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            15, 58, 220, 36, hwnd, (HMENU)(INT_PTR)ID_BTN_TASK3, nullptr, nullptr);
        HWND b4 = CreateWindowW(L"BUTTON", L"Завдання 4: Пара чисел",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            245, 58, 220, 36, hwnd, (HMENU)(INT_PTR)ID_BTN_TASK4, nullptr, nullptr);
        HWND bAll = CreateWindowW(L"BUTTON", L"Виконати всі 4 завдання",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            480, 15, 210, 36, hwnd, (HMENU)(INT_PTR)ID_BTN_ALL, nullptr, nullptr);
        HWND bClr = CreateWindowW(L"BUTTON", L"Очистити",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
            480, 58, 210, 36, hwnd, (HMENU)(INT_PTR)ID_BTN_CLEAR, nullptr, nullptr);

        hEditOut = CreateWindowW(L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_BORDER | WS_VSCROLL |
            ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY,
            15, 108, 675, 320, hwnd, (HMENU)(INT_PTR)ID_EDIT_OUT, nullptr, nullptr);

        SendMessageW(b1, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(b2, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(b3, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(b4, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(bAll, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(bClr, WM_SETFONT, (WPARAM)hFontMain, TRUE);
        SendMessageW(hEditOut, WM_SETFONT, (WPARAM)hFontMono, TRUE);

        setOutput(runTask1() + L"\r\n" + runTask2() + L"\r\n" + runTask3() + L"\r\n" + runTask4());
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == ID_BTN_TASK1) setOutput(runTask1());
        else if (id == ID_BTN_TASK2) setOutput(runTask2());
        else if (id == ID_BTN_TASK3) setOutput(runTask3());
        else if (id == ID_BTN_TASK4) setOutput(runTask4());
        else if (id == ID_BTN_ALL) {
            setOutput(runTask1() + L"\r\n" + runTask2() + L"\r\n" + runTask3() + L"\r\n" + runTask4());
        }
        else if (id == ID_BTN_CLEAR) {
            setOutput(L"");
        }
        return 0;
    }
    case WM_DESTROY:
        if (hFontMain) DeleteObject(hFontMain);
        if (hFontMono) DeleteObject(hFontMono);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int main() {
    FreeConsole();
    HINSTANCE hInst = GetModuleHandleW(nullptr);

    const wchar_t* clsName = L"MK2_OOP_GUI";
    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = clsName;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(clsName, L"Модульний контроль №2 — Частина №3 (ООП та шаблони C++)",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 725, 485,
        nullptr, nullptr, hInst, nullptr);

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}