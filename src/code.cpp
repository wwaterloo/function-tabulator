#define NOMINMAX
#include <iostream>
#include <cmath>
#include <limits>
#include <fstream> 
#include <Windows.h>
#include <string>    
#include <sstream>   
#include <iomanip>

using namespace std;

const double MAX_ABS = 1000.0;     // |a| і |b| не можуть перевищувати це значення
const double MAX_STEPS = 1000.0;   // максимальна кількість рядків результату (кроків)
const double MAX_N = 1000.0;       // максимальне значення 'n' (від нього залежить час обчислень)

// змінні для зберігання меж (a, b), кроку (h), кількості ітерацій (n) та стану програми
double a, b, h, n_raw;
int n;
bool data_is_loaded = false;

// очищення буфера введення після помилково введених даних
void clear_input() {
    cin.clear();
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

// кількість кроків (рядків результату) для поточних a, b, h; повертає double, щоб уникнути переповнення
double count_steps(double a_val, double b_val, double h_val) {
    return floor((b_val - a_val) / h_val + 1e-9) + 1;
}

// перевірка всіх введених даних на логічні помилки (використовується для вводу з файлу)
bool verify_all_data() {
    if (!(fabs(a) <= MAX_ABS) || !(fabs(b) <= MAX_ABS)) {
        cout << "Wrong data. 'a' and 'b' must be in range [-" << MAX_ABS << "; " << MAX_ABS << "]\n";
        return false;
    }
    if (a > b) {
        cout << "Wrong range. 'a' cannot be greater than 'b'\n";
        return false;
    }
    if (!(h > 0)) {
        cout << "Wrong data. 'h' must be greater than 0 to avoid infinite loop. Please try again\n";
        return false;
    }
    if (count_steps(a, b, h) > MAX_STEPS) {
        cout << "Wrong data. Too many results (" << count_steps(a, b, h) << "). Max is "
            << MAX_STEPS << " steps. Increase 'h' or narrow the range\n";
        return false;
    }
    if (!(n_raw <= MAX_N)) {
        cout << "Wrong data. The number is too large to process. Max 'n' is " << MAX_N << "\n";
        return false;
    }
    if (n_raw != floor(n_raw) || n_raw < 2) {
        cout << "Wrong data. 'n' must be an integer greater than or equal to 2\n";
        return false;
    }
    return true;
}

// зчитування рядку, перевірка на 'q' для виходу, конвертування в число та перевірка діапазону [lo; hi]
bool read_and_check(const string& prompt, double& target, const string& error_msg,
    double lo = -MAX_ABS, double hi = MAX_ABS, bool check_range = false) {
    string input_str;
    while (true) {
        cout << prompt;
        if (!(cin >> input_str)) { // перевірка на успішне зчитування рядка
            clear_input();
            continue;
        }

        if (input_str == "q" || input_str == "Q") { // якщо користувач ввів 'q' — вертаємося до головного меню
            cout << "\nInput cancelled. Returning to Main Menu...\n";
            return false;
        }

        stringstream ss(input_str);
        double temp_val;
        if (ss >> temp_val && ss.eof()) {
            if (!(temp_val >= lo && temp_val <= hi)) { // також відсіює nan/inf
                cout << "Wrong data. Value must be in range [" << lo << "; " << hi << "]. Please try again\n";
                continue;
            }
            if (check_range && a > temp_val) {
                cout << "Wrong range. 'a' cannot be greater than 'b'. Please try again\n";
                continue;
            }
            target = temp_val;
            return true;
        }
        cout << error_msg;
    }
}

// покрокове введення даних користувачем з клавіатури з валідацією
void input_from_keyboard() {
    cout << "\n---------- Keyboard Input -----------";
    cout << "\n\n'a' and 'b' must be in range [-" << MAX_ABS << "; " << MAX_ABS << "], 'b' must be >= 'a'.";
    cout << "\nStep 'h' must be > 0 and give at most " << MAX_STEPS << " results.";
    cout << "\nArgument limit 'n' must be an integer in range [2; " << MAX_N << "].";
    cout << "\n(Type 'q' at any step to cancel and return to Main Menu)\n";

    cout << "\n|===================================|\n";
    if (!read_and_check("Enter 'a': ", a, "Wrong data. 'a' must be a number. Please try again\n")) return;

    cout << "|===================================|\n";
    if (!read_and_check("Enter 'b' (must be greater than or equal to 'a'): ", b,
        "Wrong data. 'b' must be a number. Please try again\n", -MAX_ABS, MAX_ABS, true)) return;

    cout << "|===================================|\n";
    while (true) { // цикл для гарантії введення додатного кроку 'h', який не дає забагато результатів
        if (!read_and_check("Enter 'h' (must be positive): ", h, "Wrong data. 'h' must be a number. Please try again\n",
            -numeric_limits<double>::max(), numeric_limits<double>::max())) return;
        if (h <= 0) {
            cout << "Wrong data. Step 'h' must be positive to avoid infinite loop. Try again\n";
            continue;
        }
        double steps = count_steps(a, b, h);
        if (steps > MAX_STEPS) {
            cout << "Wrong data. This step gives too many results (" << steps << "). Max is "
                << MAX_STEPS << ". Increase 'h' or narrow the range. Try again\n";
            continue;
        }
        break;
    }

    cout << "|===================================|\n";
    while (true) { // перевірка, що 'n' — це ціле число від 2 до MAX_N
        if (!read_and_check("Enter 'n' (must be greater than or equal to 2): ", n_raw,
            "Wrong data. 'n' must be a number. Please try again\n", -numeric_limits<double>::max(), numeric_limits<double>::max())) return;
        if (n_raw > MAX_N) {
            cout << "The number is too large to process. Max 'n' is " << MAX_N << ". Please try again\n";
            continue;
        }
        if (n_raw == floor(n_raw) && n_raw >= 2) {
            n = static_cast<int>(n_raw);
            break;
        }
        cout << "Wrong data. 'n' must be an integer greater than or equal to 2. Please try again\n";
    }

    cout << "|===================================|\n";
    cout << "\nData entered and verified successfully\n";
    data_is_loaded = true; // фіксація, що дані успішно завантажені
}

// зчитування вхідних даних з текстового файлу
void input_from_file() {
    string filename;
    cout << "\nEnter input filename (e.g., input.txt): ";
    cin >> filename;
    ifstream infile(filename); // відкриття файлу для читання
    if (!infile) {
        cout << "\nError: Cannot open file. Make sure this file is in the project folder\n";
        return;
    }
    if (!(infile >> a) || !(infile >> b) || !(infile >> h) || !(infile >> n_raw)) { // зчитування 4-х чисел поспіль
        cout << "\nError: Invalid data format inside the file. Make sure it contains 4 pure numbers, each on a separate line\n";
        infile.close();
        return;
    }
    cout << "\nRead from file: a=" << a << ", b=" << b << ", h=" << h << ", n=" << n_raw << endl;
    if (verify_all_data()) { // перевірка коректності зчитаних з файлу даних
        cout << "Data loaded from file and verified successfully\n";
        n = static_cast<int>(n_raw);
        data_is_loaded = true;
    }
    else {
        cout << "File data verification failed\n";
    }
    infile.close(); // обов'язкове закриття файлу після роботи
}

// обчислення функції на проміжку від a до b з кроком h та запис результатів
void calculate_and_save_result() {
    if (!data_is_loaded) { // перевірка, чи взагалі є дані для обчислень
        cout << "Error: you must input the data first (Option 1)\n";
        return;
    }
    ofstream outfile("results.txt"); // створення/відкриття файлу для запису результатів
    if (!outfile) {
        cout << "Warning: Cannot create results.txt for saving\n";
    }

    cout << "\n------------- Results ---------------\n";
    if (outfile.is_open()) {
        outfile << "------------- Results ---------------\n\n";
    }

    // y виводиться у фіксованому форматі без десяткової частини 
    cout << fixed;
    if (outfile.is_open()) {
        outfile << fixed;
    }

    // виведення шапки таблиці в консоль
    cout << "\n+----------------------+----------------------+\n";
    cout << "| " << setw(20) << left << "x" << " | " << setw(20) << left << "y" << " |\n";
    cout << "+----------------------+----------------------+\n";

    // точний розрахунок кількості кроків (вже гарантовано <= MAX_STEPS)
    long long steps = static_cast<long long>(count_steps(a, b, h));

    for (long long step = 0; step < steps; ++step) {
        // точне обчислення x для поточного кроку
        double x = a + step * h;

        // x виводимо з 10 знаками після коми, щоб дробовий крок h не округлювався
        ostringstream xs;
        xs << setprecision(10) << x;

        if (x == 0) { // захист від ділення на нуль, якщо x = 0 — рядок виводиться і в файл, і в консоль
            if (outfile.is_open()) outfile << "x = " << xs.str() << ", y = Error (division by zero)\n";
            cout << "| " << setw(20) << left << xs.str() << " | " << setw(20) << left << "Division by zero" << " |\n";
            continue;
        }

        double y;
        if (x < 0) { // перша гілка умови (x від'ємний)
            double sum_val = 0;
            for (int i = 2; i <= (n + 1); ++i) {
                sum_val += (i - x * x);
            }
            y = 12 * x - sum_val;
        }
        else { // друга гілка умови (x додатній)
            double sum_val = 0;
            double x_squared = x * x;
            for (int i = 0; i <= n; ++i) {
                double mlt = 1;
                for (int j = 1; j <= (n - 1); ++j) {
                    mlt *= (static_cast<double>(i + j) / x_squared);
                    if (mlt == 0.0 || isinf(mlt)) {
                        break;
                    }
                }
                sum_val += mlt;
            }
            y = sum_val - 5 * x;
        }

        // формуємо текст y один раз, щоб файл і консоль показували однакові результати
        string ys;
        if (isinf(y)) {
            ys = "[Infinity]";
        }
        else {
            ostringstream yss;
            yss << fixed << setprecision(0) << y;
            ys = yss.str();
        }

        // виводимо КОЖЕН результат і у файл, і в консоль (без пропусків)
        if (outfile.is_open()) {
            outfile << "x = " << xs.str() << ", y = " << (isinf(y) ? "[Result is too large (Infinity)]" : ys) << "\n";
        }
        cout << "| " << setw(20) << left << xs.str() << " | " << setw(20) << left << ys << " |\n";
    }

    // закриваємо рамку таблиці в консолі
    cout << "+----------------------+----------------------+\n";

    if (outfile.is_open()) {
        cout << "\nResults automatically saved to 'results.txt'\n";
        outfile.close(); // закриття файлу з результатами
    }

    // скидаємо налаштування консолі до стандартних для іншого виводу програми
    cout << defaultfloat << setprecision(6);
}

int main() {
    SetConsoleCP(65001); // налаштування кодування UTF-8 для введення в консолі
    SetConsoleOutputCP(65001); // налаштування кодування UTF-8 для виведення в консолі (підтримка укр. мови та символів)
    int choice;
    cout << "|====================================|\n";
    cout << "|         FUNCTION TABULATOR         |\n";
    cout << "|====================================|\n\n";
    cout << "Welcome to the enhanced function tabulation application!\n";
    cout << "This software computes an advanced math algorithm with deep nested loops.\n\n";
    cout << "--- IMPORTANT USER INSTRUCTIONS & FILE FORMAT RULES ---\n\n";
    cout << "1. Inputs via keyboard are real-time bulletproof validated (prevents crashes).\n";
    cout << "2. 'a' and 'b' must be in range [-" << MAX_ABS << "; " << MAX_ABS << "], 'b' must be >= 'a'.\n";
    cout << "   Step 'h' must be > 0 and give at most " << MAX_STEPS << " results.\n";
    cout << "   Argument limit 'n' must be an integer in range [2; " << MAX_N << "].\n";
    cout << "3. Avoid inputs that contain x = 0 to bypass division-by-zero errors.\n";
    cout << "4. At any input stage, type 'q' to cancel and return to Main Menu. Type any letter in other cases to return.\n";
    cout << "5. IF USING FILE INPUT:\n";
    cout << "   - File must be located directly inside the project directory.\n";
    cout << "   - It must contain exactly 4 pure numbers each on a new line.\n";
    cout << "   - Ensure no extra letters, commas, or empty trailing rows exist.\n\n";
    cout << "Press Enter to load the application Main Menu...";
    cin.get(); // очікування натискання клавіші Enter від користувача перед стартом
    while (true) { // головний нескінченний цикл програми для роботи з меню
        cout << "\n=====================================\n";
        cout << "             Main Menu               \n";
        cout << "=====================================\n";
        cout << "1. Input data\n";
        cout << "2. Calculate result\n";
        cout << "3. Exit\n";
        cout << "\nSelect option: ";
        if (!(cin >> choice)) { // перевірка, чи користувач ввів саме число для вибору пункту меню
            cout << "Invalid menu option. Please try again\n";
            clear_input(); // очищення буфера у разі введення літери замість цифри
            continue; // повернення на початок циклу меню
        }
        if (choice == 1) { // гілка меню 1 - введення даних
            int input_choice;
            cout << "\nChoose input method:\n1. Input from Keyboard\n2. Input from File\n\nSelect: ";
            if (cin >> input_choice) { // перевірка успішності введення підпункту
                if (input_choice == 1) input_from_keyboard(); // виклик введення з клавіатури
                else if (input_choice == 2) input_from_file(); // виклик читання з файлу
                else {
                    cout << "Invalid input choice. Returning to Main Menu...\n";
                }
            }
            else { // обробка помилки, якщо замість 1 чи 2 ввели літеру та повернення до головного меню
                cout << "Invalid input choice. Returning to Main Menu...\n";
                clear_input(); // очищення некоректного вводу
            }
        }
        else if (choice == 2) { // гілка меню 2 - запуск обчислень та збереження результатів
            calculate_and_save_result();
        }
        else if (choice == 3) { // гілка меню 3 - вихід з програми
            cout << "\nExiting program. Goodbye!\n";
            break; // переривання головного циклу while для завершення роботи
        }
        else { // обробка ситуації, коли ввели число, якого немає в меню (наприклад, 15)
            cout << "Wrong option. Please select 1, 2 or 3\n";
        }
    }
    return 0;
}

