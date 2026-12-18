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
const double MAX_N = 1000.0;       // максимальне значення 'n'

double a, b, h, n_raw;
int n;
bool data_is_loaded = false;

void clear_input() {
    cin.clear();
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

// Кількість кроків для поточних a, b, h
double count_steps(double a_val, double b_val, double h_val) {
    return floor((b_val - a_val) / h_val + 1e-9) + 1;
}

// [ЛР 5] Перевірка коректності введення потоку (викидає виняток)
void checkValidInput(bool is_valid, const char* msg = "Incorrect input") {
    if (!is_valid) {
        throw msg;
    }
}

// [ЛР 5] Перевірка обмежень для параметрів a, b, h, n (викидає виняток)
void checkValidParams(double a_val, double b_val, double h_val, double n_val) {
    if (!(fabs(a_val) <= MAX_ABS) || !(fabs(b_val) <= MAX_ABS)) {
        throw "Wrong data. 'a' and 'b' must be in range [-1000; 1000]";
    }
    if (a_val > b_val) {
        throw "Wrong range. 'a' cannot be greater than 'b'";
    }
    if (!(h_val > 0)) {
        throw "Wrong data. 'h' must be greater than 0 to avoid infinite loop. Please try again";
    }
    if (count_steps(a_val, b_val, h_val) > MAX_STEPS) {
        throw "Wrong data. Too many results. Max is 1000 steps. Increase 'h' or narrow the range";
    }
    if (!(n_val <= MAX_N)) {
        throw "Wrong data. The number is too large to process. Max 'n' is 1000";
    }
    if (n_val != floor(n_val) || n_val < 2) {
        throw "Wrong data. 'n' must be an integer greater than or equal to 2";
    }
}

// [ЛР 5] Обчислення значення функції y для однієї точки x та n (3 гілки: x < 0, x = 0, x > 0)
double calculate(double x, int n_val) {
    if (n_val < 2) {
        throw "Wrong data. 'n' must be an integer greater than or equal to 2";
    }
    if (x == 0.0) {
        throw "Division by zero";
    }

    if (x < 0) { // Перше рівняння (x < 0)
        double sum_val = 0;
        for (int i = 2; i <= (n_val + 1); ++i) {
            sum_val += (i - x * x);
        }
        return 12 * x - sum_val;
    }
    else { // Друге рівняння (x > 0)
        double sum_val = 0;
        double x_squared = x * x;
        for (int i = 0; i <= n_val; ++i) {
            double mlt = 1;
            for (int j = 1; j <= (n_val - 1); ++j) {
                mlt *= (static_cast<double>(i + j) / x_squared);
                if (mlt == 0.0 || isinf(mlt)) {
                    break;
                }
            }
            sum_val += mlt;
        }
        return sum_val - 5 * x;
    }
}

// Перевірка пункту головного меню (для тестування меню)
int validate_menu_choice(const string& input_str) {
    stringstream ss(input_str);
    int choice;
    if (!(ss >> choice) || !ss.eof()) {
        throw "Invalid menu option. Please try again";
    }
    if (choice < 1 || choice > 3) {
        throw "Wrong option. Please select 1, 2 or 3";
    }
    return choice;
}

bool verify_all_data() {
    try {
        checkValidParams(a, b, h, n_raw);
        return true;
    }
    catch (const char* ex) {
        cout << ex << "\n";
        return false;
    }
}

bool read_and_check(const string& prompt, double& target, const char* error_msg,
    double lo = -MAX_ABS, double hi = MAX_ABS, bool check_range = false) {
    string input_str;
    while (true) {
        cout << prompt;
        if (!(cin >> input_str)) {
            clear_input();
            continue;
        }
        if (input_str == "q" || input_str == "Q") {
            cout << "\nInput cancelled. Returning to Main Menu...\n";
            return false;
        }
        try {
            stringstream ss(input_str);
            double temp_val;
            if (!(ss >> temp_val && ss.eof())) {
                throw error_msg;
            }
            if (!(temp_val >= lo && temp_val <= hi)) {
                throw "Wrong data. Value must be in range. Please try again";
            }
            if (check_range && a > temp_val) {
                throw "Wrong range. 'a' cannot be greater than 'b'. Please try again";
            }
            target = temp_val;
            return true;
        }
        catch (const char* ex) {
            cout << ex << "\n";
        }
    }
}

void input_from_keyboard() {
    cout << "\n---------- Keyboard Input -----------";
    cout << "\n\n'a' and 'b' must be in range [-" << MAX_ABS << "; " << MAX_ABS << "], 'b' must be >= 'a'.";
    cout << "\nStep 'h' must be > 0 and give at most " << MAX_STEPS << " results.";
    cout << "\nArgument limit 'n' must be an integer in range [2; " << MAX_N << "].";
    cout << "\n(Type 'q' at any step to cancel and return to Main Menu)\n";

    cout << "\n|===================================|\n";
    if (!read_and_check("Enter 'a': ", a, "Wrong data. 'a' must be a number. Please try again")) return;

    cout << "|===================================|\n";
    if (!read_and_check("Enter 'b' (must be greater than or equal to 'a'): ", b,
        "Wrong data. 'b' must be a number. Please try again", -MAX_ABS, MAX_ABS, true)) return;

    cout << "|===================================|\n";
    while (true) {
        if (!read_and_check("Enter 'h' (must be positive): ", h, "Wrong data. 'h' must be a number. Please try again",
            -numeric_limits<double>::max(), numeric_limits<double>::max())) return;
        try {
            checkValidParams(a, b, h, 2);
            break;
        }
        catch (const char* ex) {
            cout << ex << "\n";
        }
    }

    cout << "|===================================|\n";
    while (true) {
        if (!read_and_check("Enter 'n' (must be greater than or equal to 2): ", n_raw,
            "Wrong data. 'n' must be a number. Please try again", -numeric_limits<double>::max(), numeric_limits<double>::max())) return;
        try {
            checkValidParams(a, b, h, n_raw);
            n = static_cast<int>(n_raw);
            break;
        }
        catch (const char* ex) {
            cout << ex << "\n";
        }
    }

    cout << "|===================================|\n";
    cout << "\nData entered and verified successfully\n";
    data_is_loaded = true;
}

void input_from_file() {
    string filename;
    cout << "\nEnter input filename (e.g., input.txt): ";
    cin >> filename;
    ifstream infile(filename);
    if (!infile) {
        cout << "\nError: Cannot open file. Make sure this file is in the project folder\n";
        return;
    }
    if (!(infile >> a) || !(infile >> b) || !(infile >> h) || !(infile >> n_raw)) {
        cout << "\nError: Invalid data format inside the file. Make sure it contains 4 pure numbers, each on a separate line\n";
        infile.close();
        return;
    }
    cout << "\nRead from file: a=" << a << ", b=" << b << ", h=" << h << ", n=" << n_raw << endl;
    if (verify_all_data()) {
        cout << "Data loaded from file and verified successfully\n";
        n = static_cast<int>(n_raw);
        data_is_loaded = true;
    }
    else {
        cout << "File data verification failed\n";
    }
    infile.close();
}

void calculate_and_save_result() {
    if (!data_is_loaded) {
        cout << "Error: you must input the data first (Option 1)\n";
        return;
    }
    ofstream outfile("results.txt");
    if (!outfile) {
        cout << "Warning: Cannot create results.txt for saving\n";
    }

    cout << "\n------------- Results ---------------\n";
    if (outfile.is_open()) {
        outfile << "------------- Results ---------------\n\n" << fixed;
    }
    cout << fixed << "\n+----------------------+----------------------+\n";
    cout << "| " << setw(20) << left << "x" << " | " << setw(20) << left << "y" << " |\n";
    cout << "+----------------------+----------------------+\n";

    long long steps = static_cast<long long>(count_steps(a, b, h));
    for (long long step = 0; step < steps; ++step) {
        double x = a + step * h;
        ostringstream xs;
        xs << setprecision(10) << x;

        try {
            double y = calculate(x, n);
            string ys;
            if (isinf(y)) {
                ys = "[Infinity]";
            }
            else {
                ostringstream yss;
                yss << fixed << setprecision(0) << y;
                ys = yss.str();
            }
            if (outfile.is_open()) {
                outfile << "x = " << xs.str() << ", y = " << (isinf(y) ? "[Result is too large (Infinity)]" : ys) << "\n";
            }
            cout << "| " << setw(20) << left << xs.str() << " | " << setw(20) << left << ys << " |\n";
        }
        catch (const char* ex) {
            if (outfile.is_open()) {
                if (string(ex) == "Division by zero") {
                    outfile << "x = " << xs.str() << ", y = Error (division by zero)\n";
                }
                else {
                    outfile << "x = " << xs.str() << ", y = Error (" << ex << ")\n";
                }
            }
            cout << "| " << setw(20) << left << xs.str() << " | " << setw(20) << left << ex << " |\n";
        }
    }
    cout << "+----------------------+----------------------+\n";
    if (outfile.is_open()) {
        cout << "\nResults automatically saved to 'results.txt'\n";
        outfile.close();
    }
    cout << defaultfloat << setprecision(6);
}

#ifndef UNIT_TESTING
int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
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
    cin.get();

    while (true) {
        cout << "\n=====================================\n";
        cout << "             Main Menu               \n";
        cout << "=====================================\n";
        cout << "1. Input data\n";
        cout << "2. Calculate result\n";
        cout << "3. Exit\n";
        cout << "\nSelect option: ";
        string choice_str;
        if (!(cin >> choice_str)) {
            clear_input();
            continue;
        }

        try {
            choice = validate_menu_choice(choice_str);
        }
        catch (const char* ex) {
            cout << ex << "\n";
            continue;
        }

        if (choice == 1) {
            int input_choice;
            cout << "\nChoose input method:\n1. Input from Keyboard\n2. Input from File\n\nSelect: ";
            if (cin >> input_choice) {
                if (input_choice == 1) input_from_keyboard();
                else if (input_choice == 2) input_from_file();
                else cout << "Invalid input choice. Returning to Main Menu...\n";
            }
            else {
                cout << "Invalid input choice. Returning to Main Menu...\n";
                clear_input();
            }
        }
        else if (choice == 2) {
            calculate_and_save_result();
        }
        else if (choice == 3) {
            cout << "\nExiting program. Goodbye!\n";
            break;
        }
    }
    return 0;
}
#endif