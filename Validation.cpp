#include "Admin.h"
#include "Validation.h"
#include "Student.h"
#include "Course.h"
#include"Colors.h"
#include <algorithm>
using namespace std;


void Validation::validInt(string& number, int MAX, bool zero) {
    getline(cin, number);
    if (number.empty()) {
        cout << Colors::BrightRed << "You left this field empty. Please fill it in." << Colors::Reset << endl;
        validInt(number, MAX, zero);
    }
    for (int i = 0; i < number.size(); i++) {
        if (number[i] >= '0' && number[i] <= '9') continue;
        else {
            cout << Colors::BrightRed << "Please enter a valid number - no letters or special characters." << Colors::Reset << endl;
            validInt(number, MAX, zero);

        }
    }
    int valid = stoi(number);
    if (valid > MAX || !valid && !zero) {
        if (!zero)
            cout << Colors::BrightRed << "Invalid range! Enter a number from  " << 1 << " to " << MAX << "." << Colors::Reset << endl;
        else
            cout << Colors::BrightRed << "Invalid range! Enter a number from " << 0 << " to " << MAX << "." << Colors::Reset << endl;
        validInt(number, MAX, zero);
    }
}
bool Validation::validEmail(string email) {

    if (email.size() >= 10) {
        reverse(email.begin(), email.end());
        string a;
        for (int i = 0; i <= 9; i++) {
            a.push_back(email[i]);
        }
        reverse(a.begin(), a.end());
        if (a == "@gmail.com") {
            if (email.size() == 10) {
                cout << Colors::BrightRed << "Please enter your full email address, including the part before '@gmail.com'" << Colors::Reset << endl;
                return false;
            }
            return true;
        }
    }
    cout << Colors::BrightRed << "Please enter an email address that ends with @gmail.com" << Colors::Reset << endl;
    return false;
}
void Validation::validFloat(string& number, float MAX) {
    getline(cin, number);
    int dots = 0;
    if (number.empty()) {
        cout << Colors::BrightRed << "You left this field empty. Please fill it in." << Colors::Reset << endl;
        validFloat(number, MAX);
    }
    for (int i = 0; i < number.size(); i++) {
        if (number[i] == '.') dots++;
        if ((number[i] >= '0' && number[i] <= '9') || (number[i] == '.' && (i == 1 || i == 2) && dots <= 1)) continue;
        else {
            cout << Colors::BrightRed << "Invalid input! Please enter a valid number." << Colors::Reset << endl;
            validFloat(number, MAX);
            return;
        }
    }
    float valid = stof(number);
    if (valid > MAX) {
        cout << Colors::BrightRed << "Invalid range! Enter a number from " << 0 << " to " << MAX << "." << Colors::Reset << endl;
        validFloat(number, MAX);
    }

}

int Validation::validID(string& ID, vector<int>CoursesId) {
    getline(cin, ID);
    if (ID.empty()) {
        cout << Colors::BrightRed << "You left this field empty. Please fill it in." << Colors::Reset << endl;
        return 0;
    }
    if (ID[0] == '0') {
        cout << Colors::BrightRed << "Invalid input! Please enter a valid number." << Colors::Reset << endl;
        return 0;
    }
    for (int i = 0; i < ID.size(); i++) {
        if (ID[i] >= '0' && ID[i] <= '9') continue;
        else {
            cout << Colors::BrightRed << "Invalid input! Please enter a valid number." << Colors::Reset << endl;
            return 0;
        }
    }
    int id = stoi(ID);
    bool exist = 0;
    for (auto co : CoursesId) {
        if (co == id)
            exist = 1;
    }


    if (id == Course::ID + 1) return -1;
    else if (!exist) {
        cout << Colors::BrightRed << "Invalid input! Please enter a valid number." << Colors::Reset << endl;
        return 0;
    }
    return id;
}
