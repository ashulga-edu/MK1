#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <cmath>
#include <limits>
#include <io.h>
#include <fcntl.h>
#include <cstdlib>

using namespace std;

void funcInitConsole() {
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
}

void funcClear() {
    system("cls");
}

void funcPause() {
    wcout << L"\nНатисніть Enter щоб продовжити...";
    wstring tmp;
    getline(wcin, tmp);
}

int funcReadInt(const wstring& prompt) {
    int x;
    while (true) {
        wcout << prompt;
        wcin >> x;
        if (wcin) {
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
            return x;
        }
        wcin.clear();
        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        wcout << L"Помилка вводу. Спробуйте ще раз.\n";
    }
}

long long funcReadLongLong(const wstring& prompt) {
    long long x;
    while (true) {
        wcout << prompt;
        wcin >> x;
        if (wcin) {
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
            return x;
        }
        wcin.clear();
        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        wcout << L"Помилка вводу. Спробуйте ще раз.\n";
    }
}

double funcReadDouble(const wstring& prompt) {
    double x;
    while (true) {
        wcout << prompt;
        wcin >> x;
        if (wcin) {
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
            return x;
        }
        wcin.clear();
        wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
        wcout << L"Помилка вводу. Спробуйте ще раз.\n";
    }
}

wstring funcReadLine(const wstring& prompt) {
    wcout << prompt;
    wstring s;
    getline(wcin, s);
    return s;
}

class University {
protected:
    wstring name;
    int students;
public:
    University(const wstring& name = L"", int students = 0) : name(name), students(students) {}
    virtual ~University() {}
    virtual void print(wostream& out) const {
        out << L"Університет\n";
        out << L"Назва: " << name << L"\n";
        out << L"Кількість студентів: " << students << L"\n";
    }
    void print() const { print(wcout); }
};

class Faculty : public University {
protected:
    wstring dean;
    int groups;
public:
    Faculty(const wstring& name, int students, const wstring& dean, int groups)
        : University(name, students), dean(dean), groups(groups) {
    }
    void print(wostream& out) const override {
        out << L"Факультет\n";
        out << L"Назва: " << name << L"\n";
        out << L"Кількість студентів: " << students << L"\n";
        out << L"Декан: " << dean << L"\n";
        out << L"Кількість груп: " << groups << L"\n";
    }
};

class Department : public Faculty {
    wstring head;
    int room;
public:
    Department(const wstring& name, int students, const wstring& dean, int groups, const wstring& head, int room)
        : Faculty(name, students, dean, groups), head(head), room(room) {
    }
    void print(wostream& out) const override {
        out << L"Кафедра\n";
        out << L"Назва: " << name << L"\n";
        out << L"Кількість студентів: " << students << L"\n";
        out << L"Декан: " << dean << L"\n";
        out << L"Кількість груп: " << groups << L"\n";
        out << L"Завідувач: " << head << L"\n";
        out << L"Аудиторія: " << room << L"\n";
    }
};

class RotationFigure {
protected:
    wstring title;
public:
    RotationFigure(const wstring& title = L"") : title(title) {}
    virtual ~RotationFigure() {}
    virtual double volume() const { return 0.0; }
    virtual void print(wostream& out) const {
        out << L"Фігура обертання\n";
        out << L"Назва: " << title << L"\n";
        out << L"Об'єм: " << volume() << L"\n";
    }
    void print() const { print(wcout); }
};

class Cone : public RotationFigure {
    double r;
    double h;
public:
    Cone(double r, double h) : RotationFigure(L"Конус"), r(r), h(h) {}
    double volume() const override {
        const double pi = acos(-1.0);
        return (pi * r * r * h) / 3.0;
    }
    void print(wostream& out) const override {
        out << L"Конус\n";
        out << L"Радіус: " << r << L"\n";
        out << L"Висота: " << h << L"\n";
        out << L"Об'єм: " << volume() << L"\n";
    }
};

template <typename T>
int findInRange(const T* arr, int n, T low, T high, int* outIdx, int outMax) {
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] >= low && arr[i] <= high) {
            if (k < outMax) outIdx[k] = i;
            k++;
        }
    }
    return k;
}

template <typename A, typename B>
class MyPair {
    A first;
    B second;
public:
    MyPair(A a = A(), B b = B()) : first(a), second(b) {}
    void print(wostream& out) const { out << L"Пара: (" << first << L", " << second << L")\n"; }
    void print() const { print(wcout); }
};

void funcUniversity(vector<wstring>& logUni) {
    wcout << L"Університет – Факультет – Кафедра\n\n";
    wstring uName = funcReadLine(L"Введіть назву університету: ");
    int uStud = funcReadInt(L"Введіть кількість студентів: ");

    wcout << L"\nДані факультету\n";
    wstring fName = funcReadLine(L"Назва факультету: ");
    int fStud = funcReadInt(L"Кількість студентів: ");
    wstring fDean = funcReadLine(L"Декан: ");
    int fGroups = funcReadInt(L"Кількість груп: ");

    wcout << L"\nДані кафедри\n";
    wstring dName = funcReadLine(L"Назва кафедри: ");
    int dStud = funcReadInt(L"Кількість студентів: ");
    wstring dDean = funcReadLine(L"Декан: ");
    int dGroups = funcReadInt(L"Кількість груп: ");
    wstring dHead = funcReadLine(L"Завідувач: ");
    int dRoom = funcReadInt(L"Аудиторія: ");

    University* arr[3];
    arr[0] = new University(uName, uStud);
    arr[1] = new Faculty(fName, fStud, fDean, fGroups);
    arr[2] = new Department(dName, dStud, dDean, dGroups, dHead, dRoom);

    wcout << L"\nВивід через масив вказівників\n";
    for (int i = 0; i < 3; i++) {
        wcout << L"\nОб'єкт №" << (i + 1) << L"\n";
        arr[i]->print();
    }

    wostringstream oss;
    oss << L"Операція: Університет – Факультет – Кафедра\n";
    for (int i = 0; i < 3; i++) {
        oss << L"\nОб'єкт №" << (i + 1) << L"\n";
        arr[i]->print(oss);
    }
    logUni.push_back(oss.str());

    for (int i = 0; i < 3; i++) delete arr[i];
}

void funcFigures(vector<wstring>& logFig) {
    wcout << L"Фігури обертання – Конус\n";
    wcout << L"Створюються два об'єкти різних типів: базовий і конус\n\n";

    wstring baseTitle = funcReadLine(L"Введіть назву базової фігури: ");
    double r = funcReadDouble(L"Введіть радіус конуса: ");
    double h = funcReadDouble(L"Введіть висоту конуса: ");

    RotationFigure* figs[2];
    figs[0] = new RotationFigure(baseTitle);
    figs[1] = new Cone(r, h);

    wcout << L"\nВивід через масив вказівників\n";
    for (int i = 0; i < 2; i++) {
        wcout << L"\nОб'єкт №" << (i + 1) << L"\n";
        figs[i]->print();
    }

    wostringstream oss;
    oss << L"Операція: Фігури обертання – Конус\n";
    for (int i = 0; i < 2; i++) {
        oss << L"\nОб'єкт №" << (i + 1) << L"\n";
        figs[i]->print(oss);
    }
    logFig.push_back(oss.str());

    for (int i = 0; i < 2; i++) delete figs[i];
}

void funcRangeSearch(vector<wstring>& logRange) {
    wcout << L"Пошук елементів у діапазоні\n\n";
    wcout << L"Тип масиву:\n";
    wcout << L"1 - цілі числа\n";
    wcout << L"2 - дійсні числа\n";
    wcout << L"3 - символи\n";
    int t = funcReadInt(L"Ваш вибір: ");

    if (t == 1) {
        int n = funcReadInt(L"Розмір масиву: ");
        if (n <= 0) throw runtime_error("bad_size");
        vector<int> arr(n);
        for (int i = 0; i < n; i++) arr[i] = funcReadInt(L"Елемент: ");
        int low = funcReadInt(L"Нижня межа: ");
        int high = funcReadInt(L"Верхня межа: ");
        vector<int> idx(n);
        int cnt = findInRange(arr.data(), n, low, high, idx.data(), n);

        wcout << L"\nЗнайдено: " << cnt << L"\n";
        int printN = (cnt < n) ? cnt : n;
        for (int i = 0; i < printN; i++) {
            int pos = idx[i];
            wcout << L"індекс=" << pos << L" значення=" << arr[pos] << L"\n";
        }

        wostringstream oss;
        oss << L"Операція: Пошук (цілі числа)\n";
        oss << L"Розмір: " << n << L"\n";
        oss << L"Межі: " << low << L" .. " << high << L"\n";
        oss << L"Знайдено: " << cnt << L"\n";
        for (int i = 0; i < printN; i++) {
            int pos = idx[i];
            oss << L"індекс=" << pos << L" значення=" << arr[pos] << L"\n";
        }
        logRange.push_back(oss.str());
        return;
    }

    if (t == 2) {
        int n = funcReadInt(L"Розмір масиву: ");
        if (n <= 0) throw runtime_error("bad_size");
        vector<double> arr(n);
        for (int i = 0; i < n; i++) arr[i] = funcReadDouble(L"Елемент: ");
        double low = funcReadDouble(L"Нижня межа: ");
        double high = funcReadDouble(L"Верхня межа: ");
        vector<int> idx(n);
        int cnt = findInRange(arr.data(), n, low, high, idx.data(), n);

        wcout << L"\nЗнайдено: " << cnt << L"\n";
        int printN = (cnt < n) ? cnt : n;
        for (int i = 0; i < printN; i++) {
            int pos = idx[i];
            wcout << L"індекс=" << pos << L" значення=" << arr[pos] << L"\n";
        }

        wostringstream oss;
        oss << L"Операція: Пошук (дійсні числа)\n";
        oss << L"Розмір: " << n << L"\n";
        oss << L"Межі: " << low << L" .. " << high << L"\n";
        oss << L"Знайдено: " << cnt << L"\n";
        for (int i = 0; i < printN; i++) {
            int pos = idx[i];
            oss << L"індекс=" << pos << L" значення=" << arr[pos] << L"\n";
        }
        logRange.push_back(oss.str());
        return;
    }

    if (t == 3) {
        int n = funcReadInt(L"Розмір масиву: ");
        if (n <= 0) throw runtime_error("bad_size");
        vector<wchar_t> arr(n);
        for (int i = 0; i < n; i++) {
            wstring s = funcReadLine(L"Елемент (1 символ): ");
            arr[i] = s.empty() ? L'?' : s[0];
        }
        wstring sLow = funcReadLine(L"Нижня межа (1 символ): ");
        wstring sHigh = funcReadLine(L"Верхня межа (1 символ): ");
        wchar_t low = sLow.empty() ? L'?' : sLow[0];
        wchar_t high = sHigh.empty() ? L'?' : sHigh[0];

        vector<int> idx(n);
        int cnt = findInRange(arr.data(), n, low, high, idx.data(), n);

        wcout << L"\nЗнайдено: " << cnt << L"\n";
        int printN = (cnt < n) ? cnt : n;
        for (int i = 0; i < printN; i++) {
            int pos = idx[i];
            wcout << L"індекс=" << pos << L" значення=" << arr[pos] << L"\n";
        }

        wostringstream oss;
        oss << L"Операція: Пошук (символи)\n";
        oss << L"Розмір: " << n << L"\n";
        oss << L"Межі: '" << low << L"' .. '" << high << L"'\n";
        oss << L"Знайдено: " << cnt << L"\n";
        for (int i = 0; i < printN; i++) {
            int pos = idx[i];
            oss << L"індекс=" << pos << L" значення=" << arr[pos] << L"\n";
        }
        logRange.push_back(oss.str());
        return;
    }

    wcout << L"Невірний вибір типу.\n";
}

void funcPair(vector<wstring>& logPair) {
    wcout << L"Шаблонний клас Пара\n\n";
    wcout << L"Варіант:\n";
    wcout << L"1 - ціле і дійсне\n";
    wcout << L"2 - велике ціле і ціле\n";
    wcout << L"3 - два дійсні\n";
    int t = funcReadInt(L"Ваш вибір: ");

    wostringstream oss;

    if (t == 1) {
        int a = funcReadInt(L"Перше число: ");
        double b = funcReadDouble(L"Друге число: ");
        MyPair<int, double> p(a, b);
        p.print();
        oss << L"Операція: Пара (ціле і дійсне)\n";
        p.print(oss);
        logPair.push_back(oss.str());
        return;
    }
    if (t == 2) {
        long long a = funcReadLongLong(L"Перше число: ");
        int b = funcReadInt(L"Друге число: ");
        MyPair<long long, int> p(a, b);
        p.print();
        oss << L"Операція: Пара (велике ціле і ціле)\n";
        p.print(oss);
        logPair.push_back(oss.str());
        return;
    }
    if (t == 3) {
        double a = funcReadDouble(L"Перше число: ");
        double b = funcReadDouble(L"Друге число: ");
        MyPair<double, double> p(a, b);
        p.print();
        oss << L"Операція: Пара (два дійсні)\n";
        p.print(oss);
        logPair.push_back(oss.str());
        return;
    }

    wcout << L"Невірний варіант.\n";
}

void funcHelp() {
    wcout << L"Довідка\n\n";
    wcout << L"1) Університет–Факультет–Кафедра: наслідування, вивід через масив вказівників.\n";
    wcout << L"2) Фігури обертання–Конус: базовий клас і конус, вивід через масив вказівників.\n";
    wcout << L"3) Пошук у діапазоні: шаблонна функція шукає елементи між двома межами.\n";
    wcout << L"4) Пара чисел: шаблонний клас зберігає два числа різних типів.\n";
    wcout << L"5) Операції: програма запам'ятовує введені дані і їх можна переглянути окремо.\n";
}

void funcShowList(const vector<wstring>& v, const wstring& title) {
    wcout << title << L"\n\n";
    if (v.empty()) {
        wcout << L"Поки що немає записів.\n";
        return;
    }
    for (size_t i = 0; i < v.size(); i++) {
        wcout << L"Запис №" << (i + 1) << L"\n";
        wcout << v[i] << L"\n";
    }
}

void funcOperationsMenu(const vector<wstring>& logUni, const vector<wstring>& logFig, const vector<wstring>& logRange, const vector<wstring>& logPair) {
    while (true) {
        wcout << L"Вивести виконані операції\n";
        wcout << L"1 - Університет / Факультет / Кафедра\n";
        wcout << L"2 - Фігури обертання / Конус\n";
        wcout << L"3 - Пошук у діапазоні\n";
        wcout << L"4 - Пара\n";
        wcout << L"0 - Назад\n";
        int c = funcReadInt(L"Ваш вибір: ");
        if (c == 0) return;

        funcClear();
        if (c == 1) funcShowList(logUni, L"Операції: Університет");
        else if (c == 2) funcShowList(logFig, L"Операції: Фігури");
        else if (c == 3) funcShowList(logRange, L"Операції: Пошук у діапазоні");
        else if (c == 4) funcShowList(logPair, L"Операції: Пара");
        else wcout << L"Невірний пункт.\n";

        funcPause();
        funcClear();
    }
}

void funcPrintError() {
    wcout << L"Сталася помилка під час виконання.\n";
    wcout << L"Якщо вводили розмір масиву, перевірте щоб він був більший за нуль.\n";
}

int main() {
    funcInitConsole();
    vector<wstring> logUni, logFig, logRange, logPair;

    while (true) {
        try {
            wcout << L"МЕНЮ\n";
            wcout << L"1 - Університет / Факультет / Кафедра\n";
            wcout << L"2 - Фігури обертання / Конус\n";
            wcout << L"3 - Шаблонна функція пошуку в діапазоні\n";
            wcout << L"4 - Шаблонний клас Пара\n";
            wcout << L"5 - Довідка\n";
            wcout << L"6 - Вивести виконані операції\n";
            wcout << L"0 - Вихід\n";
            int choice = funcReadInt(L"Ваш вибір: ");

            if (choice == 0) break;

            funcClear();

            if (choice == 1) funcUniversity(logUni);
            else if (choice == 2) funcFigures(logFig);
            else if (choice == 3) funcRangeSearch(logRange);
            else if (choice == 4) funcPair(logPair);
            else if (choice == 5) funcHelp();
            else if (choice == 6) { funcOperationsMenu(logUni, logFig, logRange, logPair); funcClear(); continue; }
            else wcout << L"Невірний пункт меню.\n";

            funcPause();
            funcClear();
        }
        catch (...) {
            funcPrintError();
            funcPause();
            funcClear();
        }
    }

    funcClear();
    wcout << L"Завершення роботи.\n";
    return 0;
}
