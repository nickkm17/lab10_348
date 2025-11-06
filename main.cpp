#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

// Check if a string is a valid double in (+|-)A(.B) format
bool isValidDouble(const string& s) {
    if (s.empty()) return false;

    int i = 0;
    bool hasDigitsBefore = false, hasDigitsAfter = false, hasDot = false;

    // optional sign
    if (s[i] == '+' || s[i] == '-') i++;
    if (i == s.size()) return false;

    for (; i < s.size(); i++) {
        if (isdigit(s[i])) {
            if (hasDot) hasDigitsAfter = true;
            else hasDigitsBefore = true;
        } 
        else if (s[i] == '.') {
            if (hasDot) return false; // only one dot allowed
            hasDot = true;
        } 
        else return false; // invalid character
    }

    // If there's a dot, must have digits on both sides
    if (hasDot && (!hasDigitsBefore || !hasDigitsAfter))
        return false;

    return hasDigitsBefore;
}

// Remove leading zeros (but keep at least one digit)
string stripLeadingZeros(string s) {
    bool neg = false;
    if (s[0] == '+' || s[0] == '-') {
        neg = (s[0] == '-');
        s = s.substr(1);
    }

    int i = 0;
    while (i + 1 < (int)s.size() && s[i] == '0') i++;
    s = s.substr(i);

    if (neg) s = "-" + s;
    return s;
}

// Integer-only addition (handles +/-)
string addIntegers(string a, string b) {
    bool negA = false, negB = false;
    if (a[0] == '-') { negA = true; a = a.substr(1); }
    if (b[0] == '-') { negB = true; b = b.substr(1); }

    // only add absolute values, ignore decimals
    int i = a.find('.');
    if (i != string::npos) a = a.substr(0, i);
    i = b.find('.');
    if (i != string::npos) b = b.substr(0, i);

    // convert to same length
    while (a.size() < b.size()) a = "0" + a;
    while (b.size() < a.size()) b = "0" + b;

    string result = "";
    int carry = 0;

    // perform addition or subtraction based on signs
    if (negA == negB) {
        for (int i = a.size() - 1; i >= 0; i--) {
            int sum = (a[i] - '0') + (b[i] - '0') + carry;
            carry = sum / 10;
            result = char(sum % 10 + '0') + result;
        }
        if (carry) result = "1" + result;
        if (negA) result = "-" + result;
    } else {
        // crude integer subtraction for opposite signs
        int valA = stoi(a);
        int valB = stoi(b);
        int diff = negA ? (valB - valA) : (valA - valB);
        result = to_string(diff);
    }

    return stripLeadingZeros(result);
}

int main() {
    string filename;
    cout << "Enter file name: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin) {
        cout << "Cannot open file.\n";
        return 1;
    }

    string a, b;
    while (fin >> a >> b) {
        cout << "Input: " << a << " , " << b << endl;

        if (!isValidDouble(a) || !isValidDouble(b)) {
            cout << "Invalid number(s)!\n\n";
            continue;
        }

        string sum = addIntegers(a, b);
        cout << "Sum (integer only): " << sum << "\n\n";
    }

    fin.close();
    return 0;
}

